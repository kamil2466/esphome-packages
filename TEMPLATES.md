# Device templates for the gateway (`*.bramka.json`)

Next to each ESPHome package there can be a JSON template for the RS485 / CAN gateway.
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
| `protocol` | `modbus-rtu` |
| `serial` | factory line settings, e.g. `{ "baud": 9600, "parity": "E", "stop": 1 }` (a hint – the bus settings are global) |
| `defaults` | `{ "address": 1, "poll_s": 30 }` proposed in the panel |
| `entities` | list of values, max 40 |

### Entity

| Field | Meaning |
|---|---|
| `key` | unique within the template, letters/digits/_ |
| `kind` | `sensor`, `binary`, `switch`, `button`, `number`, `select` |
| `name` | text or `{ "en", "pl" }` |
| `read` | `{ "fc": 3, "reg": 0, "type": "u16" }` – `fc` 3 (holding) or 4 (input), `reg` 0-based, `type`: `u16`, `s16`, `u32`, `s32`, `f32`; add `_cdab` for swapped word order (`u32_cdab`) |
| `scale`, `offset` | value = raw × scale + offset |
| `dec` | decimal places shown and sent |
| `unit` | unit, e.g. `°C` |
| `dc`, `sc` | Home Assistant `device_class` and `state_class` |
| `cat` | `diagnostic` or `config` – shown under “Diagnostics and configuration” |
| `hidden` | `true` – not shown in the main view (like `disabled_by_default`) |
| `on` (binary) | `{ "eq": 1 }`, `{ "ne": 1 }` or `{ "bit": 3 }`; without it any non-zero value is “on” |
| `write` (switch) | `{ "fc": 6, "reg": 10, "on": 1, "off": 0 }` or arrays for function 16: `"on": [1234, 11, 1]` |
| `write` (button) | `{ "fc": 16, "reg": 9, "values": [1234, 12, 1] }`, optional `"then": [...]` sent 0.5 s later |
| `write` (number, select) | `{ "fc": 6, "reg": 20 }` – `reg` defaults to the `read` register; number uses `scale`/`offset` back, `min`, `max`, `step` |
| `options` (select) | `{ "0": "Auto", "1": { "en": "Manual", "pl": "Ręczny" } }` |
| `confirm` | question shown before a button is pressed |

Registers next to each other are read in one request (up to 60 registers, gaps up to 8).
Keep the template in sync with the ESPHome package in the same folder.
