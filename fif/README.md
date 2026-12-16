# F&F energy meters – Modbus RTU

| Package | Device |
|---|---|
| [`le-03mq.yaml`](le-03mq.yaml) | LE-03MQ – 3-phase, bidirectional, 100 A, MID |

Status: **testing (`main`)**

* LE-03MQ uses the Eastron SDM630 register layout (input registers, FP32).
* 9600 b/s, address 1. **Parity: check the meter menu** – the manual says NONE
  in the text and ODD in the register table.
* Address: meter menu or holding register 0x0014 (float, FC 0x10, restart).

Other F&F models (LE-01MR v2, LE-03M, LE-03MW, LE-01MW, …) use different
register maps and need their own packages.

## PL – skrót
F&F LE-03MQ ma mapę rejestrów jak Eastron SDM630. 9600, adres 1, parzystość
sprawdź w menu licznika (instrukcja jest niespójna). Status: testowy.
