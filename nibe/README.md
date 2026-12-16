# NIBE F-series – Modbus via MODBUS 40

Package: [`f-series-modbus40.yaml`](f-series-modbus40.yaml) · status: **testing (`main`)**

NIBE F-series heat pumps (F1145, F1245, F1345, F1155, F1255, F750, F370,
F470, VVM / SMO …) through the NIBE **MODBUS 40** accessory.

**Not for the S-series** (S1155, S1255, S2125, SMO S40 …): they have built-in
Modbus TCP over the network and a different register map.

## Wiring and setup

- MODBUS 40: **A = +, B = −, GND**. 9600 8N1, address 1.
- Activate MODBUS 40 in the pump menu **5.2** (5.2.4 on F1345 / VVM500).
- MODBUS 40 is slow – give it time:

```yaml
uart:
  id: rs485
  tx_pin: GPIO17
  rx_pin: GPIO18
  baud_rate: 9600
modbus:
  id: modbus_rs485
  uart_id: rs485
  send_wait_time: 2100ms

packages:
  heat_pump: !include
    file: nibe/f-series-modbus40.yaml
    vars:
      modbus_id: modbus_rs485
```

MODBUS 40 rules used by the package: full register numbers (40004 …), every
value read on its own with FC03, writes only with FC16.

## Entities

| Register | Entity |
|---|---|
| 40004 / 40008 / 40012 | Outdoor (BT1), supply (BT2), return (BT3) |
| 40013 / 40014 | Hot water top (BT7), charging (BT6) |
| 40033, 40007 | Room (BT50), supply circuit 2 (disabled) |
| 40015 / 40016 / 40018 | Brine in / out, hot gas (ground source, disabled) |
| 43009 | Calculated supply temperature |
| 43005 | Degree minutes |
| 43084 | Electric addition power (kW) |
| 43086 | Priority (off / hot water / heating / pool / cooling) |
| 43427 | Compressor state |
| 45001 | Alarm number |
| 47007 / 47011 | Heat curve, curve offset (write) |
| 47015 / 47019 | Min / max supply temperature (write) |
| 47041 | Hot water mode: Economy / Normal / Luxury (write) |

Not every model has every register (e.g. brine only on ground-source units) –
disable what your model does not answer.

Source: NIBE MODBUS 40 manual and NIBE “Modbus 40” variables list. Written
from scratch.

---

**PL:** Pakiet do pomp NIBE serii F przez akcesorium MODBUS 40 (9600 8N1,
adres 1, aktywacja w menu 5.2). Nie do serii S – te mają Modbus TCP po sieci.
MODBUS 40 odpowiada wolno, dlatego w `modbus:` ustaw `send_wait_time: 2100ms`.
Status: testowy.
