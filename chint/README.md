# CHINT energy meters – Modbus RTU

| Package | Device |
|---|---|
| [`dtsu666.yaml`](dtsu666.yaml) | DTSU666 – 3-phase |
| [`ddsu666.yaml`](ddsu666.yaml) | DDSU666 – 1-phase |

Status: **testing (`main`)**

## DDSU666

* Must run **Modbus-RTU** (may ship with DL/T 645): protocol register 0x0005 = 2.
* 9600 b/s, 8 data bits, 2 stop bits. Address = register 0x0006 (often no menu
  entry – factory address on the label).

## DTSU666

* The meter may come set to the **DL/T 645** protocol – switch it to
  **Modbus-RTU** in its menu.
* Modbus line: **9600, no parity, 2 stop bits** ("n.2"). In ESPHome:
  `uart: { baud_rate: 9600, parity: NONE, stop_bits: 2 }`. All devices on one
  bus need the same settings, so a DTSU666 often gets its own RS485 port.
* Direct meters (100 A): `ct_ratio: "1"`. Meters with CTs: set `ct_ratio` to the
  CT ratio programmed in the meter (IrAt).
* **Not for** Huawei's DTSU666-H or other OEM versions with their own map.

Entities: voltages (L-N and L-L), currents, active power total and per phase,
reactive power, power factor, frequency, energy import / export.

```yaml
packages:
  grid_meter:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: chint/dtsu666.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          name_prefix: "Grid"
          ct_ratio: "1"
```

## PL – skrót
Liczniki Chint DTSU666 (3F) i DDSU666 (1F). DDSU666: adres zmienia się tylko rejestrem 0x0006. DTSU666: Przełącz w menu protokół na Modbus. 9600, bez parzystości,
2 bity stopu. Wersja Huawei (DTSU666-H) ma inną mapę. Status: testowy.
