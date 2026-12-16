# Felicity Solar LiFePO4 rack batteries – RS485 Modbus RTU

Package: [`lpbf-fla.yaml`](lpbf-fla.yaml) – status **testing (`main`)**

For the **LPBF / LPBA** and **FLA** series (standard Modbus RTU, vendor
"BMS Communication Protocol RS485"). One package per pack.

* RJ45 communication port: pin 6 = A, pin 5 = B, **pin 4 = COMM-GND (connect it)**.
* 9600 8N1, slave address = pack ID from the DIP switches.
* **Only one master on the bus** – use a port that no inverter polls.
* Current sign: **+ charging, − discharging** (the BMS reports it the other way round).

Entities: voltage, current, power, SOC, SOH, temperature, cycles, charge /
discharge limits, highest / lowest cell voltage and spread, cell and MOS
temperatures, 16 cell voltages (disabled by default), charge / discharge
allowed, fault and warning flags, fault list (C01–C14).

**Not supported:** FLB48314 / FLB48100 packs in the "Voltronic" RS485 mode –
their answers use a non-standard header that ESPHome's Modbus cannot parse.

Credits: register corrections from
[sonniboi/felicity-bms-notes](https://github.com/sonniboi/felicity-bms-notes) (MIT).

## PL – skrót
Baterie Felicity LPBF/LPBA/FLA. RJ45: pin 6 A, pin 5 B, pin 4 masa (koniecznie).
9600 8N1, adres = ID pakietu z DIP-switchy. Tylko jeden master na magistrali.
Status: testowy.
