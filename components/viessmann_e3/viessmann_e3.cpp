#include "viessmann_e3.h"
#include "esphome/core/log.h"
#include "esphome/core/helpers.h"

#include <cstring>

namespace esphome {
namespace viessmann_e3 {

static const char *const TAG = "viessmann_e3";

ViessmannE3::Stream *ViessmannE3::stream_(uint32_t can_id) {
  for (auto &s : this->streams_)
    if (s.can_id == can_id)
      return &s;
  this->streams_.emplace_back();
  this->streams_.back().can_id = can_id;
  return &this->streams_.back();
}

// Collect mode (reverse-engineered, see open3e / ioBroker.e3oncan docs):
//   start frame:   21 DID_lo DID_hi LEN payload...
//     LEN low nibble 1..F  -> length = nibble, payload from byte 4
//     LEN low nibble 0     -> length = byte 4, payload from byte 5
//       ...and byte 4 == C1 -> length = byte 5, payload from byte 6
//   continuation:  22, 23 ... 2F, 20, 21 ... + 7 payload bytes
// ISO-TP traffic (Service 77) shares the CAN IDs: a 0x1x first frame means
// the following 0x21 is its consecutive frame, not a collect start.
void ViessmannE3::feed(uint32_t can_id, const std::vector<uint8_t> &x) {
  if (x.size() < 8)
    return;
  this->frames_++;
  Stream *s = this->stream_(can_id);
  const uint8_t b0 = x[0];

  if ((b0 & 0xF0) == 0x10) {  // ISO-TP first frame of a UDS transfer
    s->uds_ff_open = true;
    return;
  }

  // Continuation of a data point being collected
  if (s->active && b0 == s->next_seq) {
    for (size_t i = 1; i < 8 && s->buf.size() < s->expected; i++)
      s->buf.push_back(x[i]);
    s->next_seq = (s->next_seq == 0x2F) ? 0x20 : s->next_seq + 1;
    if (s->buf.size() >= s->expected) {
      s->active = false;
      this->dispatch_(s->did, s->buf.data(), s->buf.size());
    }
    return;
  }

  if (b0 == 0x21) {
    if (s->uds_ff_open) {  // CF1 of a UDS transfer – not ours
      s->uds_ff_open = false;
      return;
    }
    if (s->active)
      this->dropped_++;  // previous point was incomplete
    s->active = false;

    uint16_t did = x[1] | (x[2] << 8);
    uint16_t len;
    size_t start;
    if ((x[3] & 0x0F) != 0) {
      len = x[3] & 0x0F;
      start = 4;
    } else if (x[4] != 0xC1) {
      len = x[4];
      start = 5;
    } else {
      len = x[5];
      start = 6;
    }
    if (len == 0)
      return;
    s->did = did;
    s->expected = len;
    s->buf.clear();
    s->buf.reserve(len);
    for (size_t i = start; i < 8 && s->buf.size() < len; i++)
      s->buf.push_back(x[i]);
    if (s->buf.size() >= len) {
      this->dispatch_(did, s->buf.data(), s->buf.size());
    } else {
      s->active = true;
      s->next_seq = 0x22;
    }
    return;
  }

  // Unexpected sequence byte while collecting -> lost frame
  if (s->active && b0 >= 0x20 && b0 <= 0x2F) {
    s->active = false;
    this->dropped_++;
  }
}

void ViessmannE3::dispatch_(uint16_t did, const uint8_t *data, size_t len) {
  this->values_++;
  bool used = false;
  for (auto *l : this->listeners_) {
    if (l->get_did() == did) {
      l->on_data(data, len);
      used = true;
    }
  }
  if (!used && this->log_unknown_) {
    char hex[format_hex_pretty_size(32)];
    format_hex_pretty_to(hex, data, len > 32 ? 32 : len, ' ');
    ESP_LOGD(TAG, "DID %u (len %u): %s%s", did, (unsigned) len, hex, len > 32 ? " ..." : "");
  }
}

void ViessmannE3::dump_config() {
  ESP_LOGCONFIG(TAG, "Viessmann E3 (passive collect)");
  ESP_LOGCONFIG(TAG, "  Listeners: %u", (unsigned) this->listeners_.size());
  ESP_LOGCONFIG(TAG, "  Log unknown DIDs: %s", YESNO(this->log_unknown_));
}

#ifdef USE_SENSOR
void E3Sensor::on_data(const uint8_t *d, size_t len) {
  const size_t o = this->offset_;
  auto need = [&](size_t n) { return o + n <= len; };
  float v;
  switch (this->type_) {
    case ValueType::U8:
      if (!need(1)) return;
      v = d[o];
      break;
    case ValueType::S8:
      if (!need(1)) return;
      v = (int8_t) d[o];
      break;
    case ValueType::U16:
      if (!need(2)) return;
      v = (uint16_t) (d[o] | (d[o + 1] << 8));
      break;
    case ValueType::S16:
      if (!need(2)) return;
      v = (int16_t) (d[o] | (d[o + 1] << 8));
      break;
    case ValueType::U32:
    case ValueType::S32:
    case ValueType::FLOAT32: {
      if (!need(4)) return;
      uint32_t r = (uint32_t) d[o] | ((uint32_t) d[o + 1] << 8) | ((uint32_t) d[o + 2] << 16) |
                   ((uint32_t) d[o + 3] << 24);
      if (this->type_ == ValueType::U32) {
        v = (float) r;
      } else if (this->type_ == ValueType::S32) {
        v = (float) (int32_t) r;
      } else {
        float f;
        std::memcpy(&f, &r, 4);
        v = f;
      }
      break;
    }
    default:
      return;
  }
  this->publish_state(v * this->multiply_);
}
#endif

#ifdef USE_BINARY_SENSOR
void E3BinarySensor::on_data(const uint8_t *d, size_t len) {
  if (this->offset_ >= len)
    return;
  this->publish_state((d[this->offset_] & this->mask_) != 0);
}
#endif

#ifdef USE_TEXT_SENSOR
void E3TextSensor::on_data(const uint8_t *d, size_t len) {
  if (this->offset_ >= len)
    return;
  size_t n = len - this->offset_;
  if (n > this->length_)
    n = this->length_;
  char hex[format_hex_pretty_size(64)];
  format_hex_pretty_to(hex, d + this->offset_, n, ' ');
  if (this->state != hex)
    this->publish_state(hex);
}
#endif

}  // namespace viessmann_e3
}  // namespace esphome
