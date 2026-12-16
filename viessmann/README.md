# Viessmann E3 (One Base) – CAN, passive listen only

Status: **testing (`main`)**

| Package | Device | Default CAN ID |
|---|---|---|
| [`vitocal-e3.yaml`](vitocal-e3.yaml) | Vitocal 250-A / 252-A / 150-A … heat pumps (E3) | `0x693` |
| [`vitocharge-vx3.yaml`](vitocharge-vx3.yaml) | Vitocharge VX3 hybrid inverter / storage | `0x451` |
| [`e380ca.yaml`](e380ca.yaml) | Energy meter E380 CA | `0x250…0x258` (address 97) |

E3 devices broadcast data points by themselves when a value changes
("collect" mode). The ESP only listens – `mode: LISTENONLY`, no ACK, no
transmit – so it cannot disturb the system. Reading on demand and writing
setpoints (UDS) is **not** implemented yet.

The heat pump / VX3 packages use the external component
[`components/viessmann_e3`](../components/viessmann_e3) from this repository.
It reassembles the multi-frame broadcasts and gives each data point (DID) to
the entities. The meter package needs no component.

## Wiring

External CAN bus of the E3 device, **250 kbit/s**. CAN-H / CAN-L in parallel
to the existing bus (e.g. at the energy meter or the device's CAN terminal).
The bus is already terminated – do not add 120 Ω.

```yaml
canbus:
  - platform: esp32_can
    id: can_e3
    tx_pin: GPIO40
    rx_pin: GPIO41
    bit_rate: 250KBPS
    mode: LISTENONLY
    can_id: 0

packages:
  heat_pump:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: viessmann/vitocal-e3.yaml
        vars:
          canbus_id: can_e3
          name_prefix: "Heat pump"
          log_unknown: "true"     # print unused DIDs to the log
      - path: viessmann/e380ca.yaml
        vars:
          canbus_id: can_e3
```

## Adding data points

With `log_unknown: "true"` the log shows every broadcast DID that no entity
uses, e.g. `DID 2569 (len 4): 12 00 00 00`. Look the DID up in the open3e
list and add an entity:

```yaml
sensor:
  - platform: viessmann_e3
    viessmann_e3_id: vitocal_e3   # ${id_prefix}_e3
    did: 2569
    offset: 0                     # byte position inside the data point
    value_type: S16               # U8 S8 U16 S16 U32 S32 FLOAT (little endian)
    multiply: 0.1
    name: "Some value"
text_sensor:                       # raw hex of a data point
  - platform: viessmann_e3
    viessmann_e3_id: vitocal_e3
    did: 2569
    name: "DID 2569 raw"
binary_sensor:                     # (byte & mask) != 0
  - platform: viessmann_e3
    viessmann_e3_id: vitocal_e3
    did: 2351
    mask: 0x01
    name: "Compressor running"
```

Not every DID in the packages is broadcast by every model – entities that
never receive data stay "unknown".

## Credits

Data point numbers and layouts: [open3e](https://github.com/open3e/open3e)
(Apache-2.0). Broadcast and meter frame format:
[ioBroker.e3oncan](https://github.com/MyHomeMyData/ioBroker.e3oncan).
The component code is written from scratch.

---

## PL – skrót

Tylko nasłuch magistrali CAN Viessmanna E3 (250 kbit/s, `LISTENONLY`).
Pompa ciepła, Vitocharge VX3 i licznik E380 CA. ESP nic nie nadaje.
Nowe parametry: włącz `log_unknown`, odczytaj numer DID z logu i dodaj encję.
Odczyt na żądanie i zapis nastaw – w kolejnym etapie. Status: testowy.
