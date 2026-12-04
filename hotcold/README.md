# HOTCOLD HCEM-08

Wall-mounted air quality sensor: CO2, VOC, temperature, humidity, dew point.
RS485, Modbus RTU. Supply 24 V AC/DC.

## Wiring

| HCEM-08 | Controller RS485 |
|---|---|
| RTX+ | A (+) |
| RTX− | B (−) |

If the entities stay "unavailable", swap the two wires – manufacturers name
A/B differently and swapping does no harm. Use a 120 Ω terminator at the end
of a long bus.

## Serial line

Factory defaults: **9600 b/s, 8 data bits, parity EVEN, 1 stop bit, address 1**.
Address is set on the DIP switch (1–127), baud rate on the rotary switch.

All devices on one bus must use the same parity. Most meters and controllers
use NONE – see *Set parity NONE* below.

## Entities

| Entity | Unit | Notes |
|---|---|---|
| CO2 | ppm | |
| VOC | ppb | 0–5000; reads high (up to 5000) for the first minutes after power-up while the sensor warms up |
| Temperature | °C | |
| Humidity | % | |
| Dew point | °C | |
| CO2 / VOC / T and RH sensor problem | – | diagnostic, on when status ≠ 1 |
| CRC errors | – | diagnostic |
| Test register (1000 = OK) | – | diagnostic – shows 1000 when addressing is correct |
| CO2 calibration (400 ppm) | button | config, disabled by default |
| Set parity NONE | button | config, disabled by default |
| CO2 auto calibration | switch | config, disabled by default |

Configuration entities are disabled by default – enable them in Home Assistant
only when needed.

## Register map

Verified on a real HCEM-08 on 2026-12-04. Addresses are 0-based (as sent on
the wire), function 0x03.

| Address | Value | Scale |
|---|---|---|
| 0 | CO2 | ppm |
| 1 | CO2 status | 0 not valid, 1 OK, 2 error |
| 2 | VOC | ppb |
| 3 | VOC status | as above |
| 5 | Temperature | ÷10, signed |
| 6 | Humidity | ÷10 |
| 7 | Dew point | ÷10, signed |
| 8 | T/RH status | as above |
| 9 | Password | 1234 |
| 10 | Command | |
| 11 | Parameter | |
| 21 | CRC error counter | |
| 23 | Test register | always 1000 |

Note: the HOTCOLD duct-version (HCEM-K) documentation numbers registers from 1
and gives humidity in whole percent. The wall unit tested here uses 0-based
addresses and humidity in 0.1 %. If the test register does not show 1000,
your unit may differ – please open an issue.

## Configuration commands

Written as password (1234) + command + parameter to addresses 9–11:

| Command | Function | Parameter |
|---|---|---|
| 3 | Parity | 0 none, 1 even, 2 odd |
| 8 | Software reset | – |
| 11 | CO2 auto calibration | 0 off, 1 on |
| 12 | Manual CO2 calibration | 1 = start |

**Set parity NONE** – sends command 3 (parity none) and a software reset.
After pressing it, change `parity: NONE` in your `uart:` config and install it.
If the sensor stops answering, hold S1 for ~2 s to restore factory settings.

**CO2 calibration** – only after the sensor has run for at least 20 minutes
in fresh outdoor air (~400 ppm).

> Version 1.0: reading values is tested on hardware. The configuration
> buttons follow the manufacturer documentation and have not been tested
> on hardware yet.

## Sources

- HOTCOLD HCEM series documentation (wall and duct versions)
- Measurements on an HCEM-08 unit
