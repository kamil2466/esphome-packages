# Elsner P03/3-Modbus weather station

Status: **testing (`main`)**

| Package | Device |
|---|---|
| [`p03-3-modbus.yaml`](p03-3-modbus.yaml) | P03/3-Modbus (art. 30146) |
| [`p03-3-modbus-gps.yaml`](p03-3-modbus-gps.yaml) | P03/3-Modbus-GPS (art. 30147) |

The usual weather station for shading control: temperature, wind, brightness
of the **east, south and west** facade (0–99 klx each), twilight (0–999 lx)
and a heated rain sensor. The GPS version adds UTC time, sun azimuth and
elevation – ideal for following the sun with blinds.

**Only the Modbus versions.** P03/3-RS485, -RS485-GPS, -CET and "basic"
send an ASCII string, not Modbus.

- Factory (all DIP switches OFF): **address 1, 19200 baud, EVEN parity**.
- Address: binary DIP switch "Address". "Term." switch = 124 Ω terminator.
- Input registers (FC04): 0 temperature ×0.1 °C, 1 sun south, 2 sun west,
  3 sun east [klx], 4 twilight [lx], 5 wind ×0.1 m/s, 6 GPS/RTC, 7 rain,
  8–13 date / time (UTC), 14 azimuth ×0.1°, 15 elevation ×0.1°,
  16 longitude ×0.01°, 17 latitude ×0.01°.
- Some integrations report that the station handles a start address other
  than 0 wrongly. The packages always read one block from register 0.
- The package adds one combined illuminance value and a 10-minute gust maximum.

```yaml
uart:
  id: rs485_weather
  tx_pin: GPIO17
  rx_pin: GPIO18
  baud_rate: 19200
  parity: EVEN
modbus:
  id: modbus_weather
  uart_id: rs485_weather

packages:
  weather: !include
    file: elsner/p03-3-modbus-gps.yaml
    vars:
      modbus_id: modbus_weather
```

---

**PL:** Stacja Elsner P03/3-Modbus: temperatura, wiatr, jasność z trzech stron
(wschód, południe, zachód), zmierzch, deszcz; wersja GPS dodatkowo czas i
położenie słońca. Tylko wersje Modbus – P03/3-RS485 mają protokół tekstowy.
Fabrycznie adres 1, 19200, parzystość EVEN. Status: testowy.
