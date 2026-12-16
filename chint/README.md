# CHINT DTSU666 three-phase energy meter – Modbus RTU

Package: [`dtsu666.yaml`](dtsu666.yaml) – status **testing (`main`)**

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
Licznik Chint DTSU666. Przełącz w menu protokół na Modbus. 9600, bez parzystości,
2 bity stopu. Wersja Huawei (DTSU666-H) ma inną mapę. Status: testowy.
