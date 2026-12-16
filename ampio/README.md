# Ampio M-METEO weather station

Package: [`m-meteo.yaml`](m-meteo.yaml) · status: **testing (`main`)**

Polish weather station (Ampio PO-049): wind, pressure, temperature, humidity,
illuminance, rain input (contact to GND, sensor not included) and a 1-Wire
input for an external DS18B20 – mount that one in the shade, the built-in
sensor reads too high in the sun.

- Factory: **address 2, 9600 8N1**. Supply 12–16 V DC.
- Input registers (FC04) 1000–1009. The package adds wind in m/s, a 10-minute
  gust maximum (for awnings) and one illuminance value from 1007 / 1008.
- Temperatures use a +1000 offset; the package converts (raw − 1000) / 10 –
  check against a thermometer on the first install.

```yaml
packages:
  weather: !include
    file: ampio/m-meteo.yaml
    vars:
      modbus_id: modbus_rs485
```

---

**PL:** Stacja pogodowa Ampio M-METEO. Fabrycznie adres 2, 9600 8N1.
Wiatr, ciśnienie, temperatura, wilgotność, jasność, wejście deszczu i DS18B20.
Pakiet liczy porywy z 10 minut pod markizy. Przelicznik temperatury sprawdź
na pierwszym montażu. Status: testowy.
