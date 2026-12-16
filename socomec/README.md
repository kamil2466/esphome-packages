# SOCOMEC COUNTIS E energy meters – Modbus RTU

Package: [`countis-e.yaml`](countis-e.yaml) – status **testing (`main`)**

For 3-phase COUNTIS E2x / E3x / E4x with Modbus (and other Socomec meters
that use the common "50xxx" Modbus table). Older COUNTIS E03 / E04 use a
different table and are not covered.

* Address, baud rate, parity and stop bits: set / check in the meter menu
  (Socomec has no single default for all models). Match them in your `uart:`.
* RS485 terminals: 6 = "+", 5 = "−"; bridging 4–5 enables the 120 Ω terminator
  (COUNTIS E23/E24 manual).
* CT meters (E4x) already apply their CT ratio.
* Energy registers have kWh resolution.

Entities: voltages L-N / L-L, frequency, currents incl. neutral, active /
reactive / apparent power, power factor, power per phase, energy import /
export, reactive energy.

## PL – skrót
Liczniki Socomec COUNTIS E (trójfazowe, Modbus). Adres i parametry transmisji
sprawdź w menu licznika. Starsze E03/E04 mają inną mapę. Status: testowy.
