# ZAMEL LEM-06 / LEM-60 energy meters – Modbus RTU

Status: **testing (`main`)**

| Package | Device | Factory serial |
|---|---|---|
| [`lem-06.yaml`](lem-06.yaml) | LEM-06 – 1-phase, bidirectional, 45 A | 9600 **8E1**, address 1 |
| [`lem-60.yaml`](lem-60.yaml) | LEM-60 – 3-phase, bidirectional, 100 A | 9600 **8N1**, address 1 |

Both use the Eastron register layout (input registers, FP32): LEM-06 = SDM120M
map, LEM-60 = SDM630 map without reactive import/export and per-phase energy,
plus total import / export power. Note the **different factory parity** – on
one bus set both meters to the same parity (register 40019 / meter menu).

```yaml
packages:
  grid_meter:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: zamel/lem-60.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          id_prefix: grid
          name_prefix: "Grid"
          update_interval: 10s
```

## PL – skrót

Liczniki Zamel LEM-06 (1F) i LEM-60 (3F). Mapa rejestrów jak w Eastron SDM120/SDM630.
Uwaga: fabrycznie LEM-06 ma parzystość EVEN, a LEM-60 NONE – na jednej magistrali
trzeba je ujednolicić. Status: testowy.
