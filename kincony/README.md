# KinCony RS485 energy meters

Status: **testing (`main`)**

| Package | Device |
|---|---|
| [`meter-1p.yaml`](meter-1p.yaml) | KinCony single-phase DIN energy meter (RS485 Modbus RTU) |
| [`meter-3p.yaml`](meter-3p.yaml) | KinCony three-phase energy meter KC868-Meter-7P / 7PV |

Factory setting: address 1, **9600 8E1** (EVEN parity). Use `parity: EVEN`
in your `uart:` or change the meter to NONE with the KinCony config tool.
All values are FP32 in holding registers (power in kW is converted to W).

```yaml
packages:
  meter:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: kincony/meter-3p.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          id_prefix: main_meter
          name_prefix: "Main meter"
```

## PL – skrót

Liczniki energii KinCony (1- i 3-fazowy). Fabrycznie adres 1, 9600, parzystość EVEN.
Status: testowy.
