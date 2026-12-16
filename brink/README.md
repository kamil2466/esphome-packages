# BRINK Flair – Modbus RTU

Package: [`flair.yaml`](flair.yaml) – status **testing (`main`)**

Brink Flair with the UWA2-B / UWA2-E board (also Wolf CWL Excellent and Ubbink
Ubiflux Vigor, same interface).

* Modbus connector **X15** on the UWA2-B board; terminator jumper X12.
* Factory: **address 20, 19200 b/s, EVEN parity**.
* Ventilation level is set over Modbus control (8000 = 1, 8001 = level).
  Commands 8000–8011 return to defaults after a power loss – the panel on the
  unit works again until Home Assistant sets the level again.

Entities: supply / exhaust / outdoor temperature, supply / exhaust humidity,
pressures, flow setpoints and actual flows, fan rpm, bypass status, frost heater,
filter dirty and hours, ventilation mode; controls: ventilation level, Modbus
control mode, flow rate, bypass mode, standby, filter warning reset.

Written from Brink document "Modbus UWA2-B/UWA2-E" (614882-D).

## PL – skrót
Rekuperatory Brink Flair (płyta UWA2-B). Złącze X15, fabrycznie adres 20, 19200,
parzystość EVEN. Po zaniku zasilania polecenia Modbus wracają do domyślnych.
Status: testowy.
