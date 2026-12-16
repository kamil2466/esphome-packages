#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#ifdef USE_SENSOR
#include "esphome/components/sensor/sensor.h"
#endif
#ifdef USE_BINARY_SENSOR
#include "esphome/components/binary_sensor/binary_sensor.h"
#endif
#ifdef USE_TEXT_SENSOR
#include "esphome/components/text_sensor/text_sensor.h"
#endif

namespace esphome {
namespace viessmann_e3 {

enum class ValueType : uint8_t { U8, S8, U16, S16, U32, S32, FLOAT32 };

class E3Listener {
 public:
  void set_did(uint16_t did) { this->did_ = did; }
  void set_offset(uint8_t offset) { this->offset_ = offset; }
  uint16_t get_did() const { return this->did_; }
  virtual void on_data(const uint8_t *data, size_t len) = 0;

 protected:
  uint16_t did_{0};
  uint8_t offset_{0};
};

class ViessmannE3 : public Component {
 public:
  void set_log_unknown(bool v) { this->log_unknown_ = v; }
  void register_listener(E3Listener *l) { this->listeners_.push_back(l); }

  /// Feed one received CAN frame (call from canbus on_frame).
  void feed(uint32_t can_id, const std::vector<uint8_t> &x);

  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

 protected:
  struct Stream {
    uint32_t can_id{0};
    bool uds_ff_open{false};  // an ISO-TP first frame is waiting for its CF1
    bool active{false};       // collecting a multi-frame data point
    uint16_t did{0};
    uint16_t expected{0};
    uint8_t next_seq{0x22};
    std::vector<uint8_t> buf;
  };

  Stream *stream_(uint32_t can_id);
  void dispatch_(uint16_t did, const uint8_t *data, size_t len);

  bool log_unknown_{false};
  std::vector<E3Listener *> listeners_;
  std::vector<Stream> streams_;
  uint32_t frames_{0};
  uint32_t values_{0};
  uint32_t dropped_{0};
};

#ifdef USE_SENSOR
class E3Sensor : public sensor::Sensor, public E3Listener {
 public:
  void set_value_type(ValueType t) { this->type_ = t; }
  void set_multiply(float m) { this->multiply_ = m; }
  void on_data(const uint8_t *data, size_t len) override;

 protected:
  ValueType type_{ValueType::S16};
  float multiply_{1.0f};
};
#endif

#ifdef USE_BINARY_SENSOR
class E3BinarySensor : public binary_sensor::BinarySensor, public E3Listener {
 public:
  void set_mask(uint8_t m) { this->mask_ = m; }
  void on_data(const uint8_t *data, size_t len) override;

 protected:
  uint8_t mask_{0xFF};
};
#endif

#ifdef USE_TEXT_SENSOR
class E3TextSensor : public text_sensor::TextSensor, public E3Listener {
 public:
  void set_length(uint8_t n) { this->length_ = n; }
  void on_data(const uint8_t *data, size_t len) override;

 protected:
  uint8_t length_{32};
};
#endif

}  // namespace viessmann_e3
}  // namespace esphome
