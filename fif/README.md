# F&F energy meters – Modbus RTU

| Package | Device |
|---|---|
| [`le-03mq.yaml`](le-03mq.yaml) | LE-03MQ – 3-phase, bidirectional, 100 A, MID |
| [`le-01mr-v2.yaml`](le-01mr-v2.yaml) | LE-01MR v2 – 1-phase, bidirectional, 100 A, MID |
| [`le-03m.yaml`](le-03m.yaml) | LE-03M – 3-phase, **energy only** |

Status: **testing (`main`)**

* LE-03MQ uses the Eastron SDM630 register layout (input registers, FP32).
* 9600 b/s, address 1. **Parity: check the meter menu** – the manual says NONE
  in the text and ODD in the register table.
* Address: meter menu or holding register 0x0014 (float, FC 0x10, restart).

**LE-01MR v2:** 9600 8N1, address 1, address register 0x1003 (FC06) – no menu entry.

**LE-03M:** only total active energy over Modbus; fixed 9600 8N1; address register 6 (FC06).
Newer LE-03M units may use another map – check with a manual read first.

Other F&F models (LE-03MW, LE-01MW, …) use different
register maps and need their own packages.

## PL – skrót
F&F LE-03MQ ma mapę rejestrów jak Eastron SDM630. LE-01MR v2: adres tylko rejestrem 0x1003. LE-03M podaje po Modbusie wyłącznie energię. 9600, adres 1, parzystość
sprawdź w menu licznika (instrukcja jest niespójna). Status: testowy.
