# Innova AirLeaf fan coil – Modbus RTU

Package: [`airleaf.yaml`](airleaf.yaml) – status **testing (`main`)**

* Terminal **"+ A B −"** on the control board. **Fit the RTU jumper** (unit
  off) – without it the board speaks Modbus ASCII 7E1.
* RTU 9600 8N1, address 1. Innova uses B = D+: fancoil **B → transceiver A**,
  fancoil **A → transceiver B**.
* The board sometimes refuses multi-register reads, so each register is read
  separately.

Entities: room and water temperature, fan rpm, setpoint (writable),
fan mode Off / Auto / Min / Night / Max, operating mode (heating / cooling),
heating demand, water not suitable, valve, boiler and chiller contacts, alarm flags.

Credits: register findings from
[oxfordpelican/innova-fancoil](https://github.com/oxfordpelican/innova-fancoil) (MIT).

## PL – skrót
Klimakonwektory Innova AirLeaf. Załóż zworkę RTU, zamień A/B. Status: testowy.
