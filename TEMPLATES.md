# Device templates for the gateway (`*.bramka.json`)

Next to each ESPHome package there can be a JSON template for the RS485 / CAN / Modbus TCP gateway.
The gateway downloads `index.json` from this repository, shows the list in its web panel
and, after the user picks a device, stores the template in its own flash memory.
After that it works without internet.

## index.json

```json
{
  "schema": 1,
  "templates": [
    { "id": "hotcold-hcem-08", "version": "1.0", "manufacturer": "HOTCOLD", "model": "HCEM-08",
      "description": { "en": "...", "pl": "..." }, "protocol": "modbus-rtu",
      "path": "hotcold/hcem-08.bramka.json" }
  ]
}
```

## Template

| Field | Meaning |
|---|---|
| `schema` | always `1` |
| `id` | unique id, lowercase, e.g. `hotcold-hcem-08` |
| `version` | template version; raise it on every change |
| `manufacturer`, `model` | shown in the panel |
| `description`, `notes` | text or `{ "en": "...", "pl": "..." }` |
| `protocol` | `modbus-rtu` (RS485), `modbus-tcp` (device on the LAN) or `can-raw` (CAN-OPEN bus) |
| `source` | optional: the manufacturer document the register map comes from |
| `serial` | factory line settings, e.g. `{ "baud": 9600, "parity": "E", "stop": 1 }` (a hint – the bus settings are global) |
| `defaults` | `{ "address": 1, "poll_s": 30 }` proposed in the panel; for `modbus-tcp` `address` = unit id and `"port": 502` can be given; for `can-raw` `poll_s` = seconds without frames before the device is shown as not responding |
| `can` | `can-raw` only: `{ "kbps": 500 }` – bus speed the device uses (a hint, the panel warns on mismatch) |
| `poll` | `can-raw` only, optional: request frames sent periodically, e.g. `[{ "id": "0x601", "data": "40 00 10 00", "every_s": 10 }]` |
| `entities` | list of values, max 40 |

### Entity

| Field | Meaning |
|---|---|
| `key` | unique within the template, letters/digits/_ |
| `kind` | `sensor`, `binary`, `switch`, `button`, `number`, `select` |
| `name` | text or `{ "en", "pl" }` |
| `read` | `{ "fc": 3, "reg": 0, "type": "u16" }` – `fc` 1 (coil), 2 (discrete input), 3 (holding) or 4 (input), `reg` 0-based, `type`: `u16`, `s16`, `u32`, `s32`, `f32`; add `_cdab` for swapped word order (`u32_cdab`); for `fc` 1 and 2 the value is 0/1 and `type` is ignored |
| `invalid` | raw value the device uses for a sensor error, e.g. `-9999`; the entity then has no value |
| `scale`, `offset` | value = raw × scale + offset |
| `dec` | decimal places shown and sent |
| `unit` | unit, e.g. `°C` |
| `dc`, `sc` | Home Assistant `device_class` and `state_class` |
| `cat` | `diagnostic` or `config` – shown under “Diagnostics and configuration” |
| `hidden` | `true` – not shown in the main view (like `disabled_by_default`) |
| `on` (binary) | `{ "eq": 1 }`, `{ "ne": 1 }` or `{ "bit": 3 }`; without it any non-zero value is “on” |
| `write` (switch) | `{ "fc": 6, "reg": 10, "on": 1, "off": 0 }` or arrays for function 16: `"on": [1234, 11, 1]`; coil: `{ "fc": 5, "reg": 0 }` (on = 0xFF00, off = 0) |
| `write` (button) | `{ "fc": 16, "reg": 9, "values": [1234, 12, 1] }`, optional `"then": [...]` sent 0.5 s later |
| `write` (number, select) | `{ "fc": 6, "reg": 20 }` – `reg` defaults to the `read` register; number uses `scale`/`offset` back, `min`, `max`, `step` |
| `options` (select) | `{ "0": "Auto", "1": { "en": "Manual", "pl": "Ręczny" } }` |
| `confirm` | question shown before a button is pressed |

Registers next to each other are read in one request (up to 60 registers, gaps up to 8).
`modbus-tcp` templates use the same fields; the device is reached by IP address and port given in the panel.
Keep the template in sync with the ESPHome package in the same folder.

## Protocol `can-raw` (CAN-OPEN bus)

Values are decoded from frames the device sends; the gateway sends only `poll` frames and `write` frames.

| Field | Meaning |
|---|---|
| `read` | `{ "id": "0x355", "ext": false, "byte": 0, "type": "u16le" }` – `id` number or `"0x…"`, `ext` true for 29-bit ids, `byte` = first byte (0–7), `type`: `u8`, `s8`, `u16le`, `u16be`, `s16le`, `s16be`, `u32le`, `u32be`, `s32le`, `s32be`, `f32le`, `f32be`; add `"bit": 0–31` to read one bit (binary) |
| `write` (switch) | `{ "id": "0x400", "on": "01 00", "off": "00 00" }` – frame data as hex |
| `write` (button) | `{ "id": "0x400", "data": "02" }` |
| `write` (number, select) | `{ "id": "0x400", "prefix": "10", "byte": 1, "type": "u16le" }` – value (with `scale`/`offset` back) written at `byte` after the `prefix` bytes |

`scale`, `offset`, `dec`, `on`, `unit`, `dc`, `sc`, `cat`, `hidden`, `options` work as for Modbus.
