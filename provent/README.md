# PRO-VENT MISTRAL (RC7 controller, S7 map) – Modbus RTU

Package: [`mistral-s7.yaml`](mistral-s7.yaml) – status **testing (`main`)**

* RJ45 socket **"MODBUS"** on the housing (T568B): brown = **A**, white-brown = **B**,
  orange / blue = GND (older units: green = A, white-green = B).
* Factory: **19200 b/s, EVEN parity**, 1 stop bit, address 1. Change in the RC7 menu:
  Advanced → Installation parameters → Remote access, then power off ~5 s.
* Map: PRO-VENT "Opis rejestrów Modbus S7" (RC7 easy). RC7 premium / home use the
  S6 map (not covered yet).

Entities: fan speed (stop / 1–4), manual / auto, season, fans, bypass and GWC
mode, boost (airing) and its time, filter status, alarms, emergency stop,
12 temperature channels (the meaning of each channel depends on the unit –
check against the controller screen), bypass / GWC / heater state, filter and
airflow alarms. Functions the unit is not equipped with stay "unknown".

## PL – skrót
Rekuperatory PRO-VENT MISTRAL ze sterownikiem RC7 (mapa S7). Gniazdo RJ45 „MODBUS”:
brązowy A, biało-brązowy B. Fabrycznie 19200, parzystość EVEN, adres 1. Status: testowy.
