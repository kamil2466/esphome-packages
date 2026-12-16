# Ideal Clima Ikaro fan coil – Modbus RTU

Package: [`ikaro.yaml`](ikaro.yaml) – status **testing (`main`)**

* 9600 8N1, **factory address 15** – give every unit its own address first
  (register 28321; LOW–COM jumper on the thermostat terminal block while
  changing, see the service manual).
* Only function 0x10 for writing; only **Cool** and **Heat** can be set.
* The unit turns itself off after 3 min without Modbus traffic and expects
  on/off, mode, fan and the active setpoint to be written regularly – the
  package re-writes them every `keepalive` (default 60 s).

Entities: power, mode, fan speed (set and actual), cooling / heating setpoint,
room temperature. No fault register is available over Modbus.

## PL – skrót
Klimakonwektory Ideal Clima Ikaro. Fabrycznie adres 15 – zmień przed podłączeniem
kilku sztuk. Pakiet co minutę odświeża nastawy, bo bez tego jednostka się wyłącza.
Status: testowy.
