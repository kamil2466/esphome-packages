# Renke (Shandong Renke) RS485 sensors

Status: **testing (`main`)**

| Package | Device | Registers (FC03) |
|---|---|---|
| [`wind-speed.yaml`](wind-speed.yaml) | RS-FSJT-N01 / RS-FS-N01 anemometer | 0x0000 speed ×0.1 m/s |
| [`wind-direction.yaml`](wind-direction.yaml) | RS-FXJT-N01 / RS-FX-N01 wind vane | 0x0000 step 0–7, 0x0001 angle 0–360° |
| [`illuminance.yaml`](illuminance.yaml) | RS-GZ-N01, 0–200 000 lx | 0x0002–0x0003 lux (U32) |
| [`illuminance-65k.yaml`](illuminance-65k.yaml) | RS-GZ-N01, 0–65 535 lx | 0x0006 lux |
| [`illuminance-th.yaml`](illuminance-th.yaml) | RS-GZWS-N01, lux + T + RH | as above + 0x0000 T ×0.1, 0x0001 RH ×0.1 |

All Renke sensors leave the factory with **address 1, 4800 8N1**, 10–30 V DC.
Before putting several on one bus, give each its own address: write register
**0x07D0 (2000)** with FC06 (e.g. with the panel's Modbus tool). Register 0x07D1
(2001) is the baud rate ID: 0 = 2400, 1 = 4800, 2 = 9600.
Default addresses in the packages: wind speed 1, direction 2, illuminance 3.

The wind speed package adds km/h, Beaufort and a 10-minute gust maximum – use the
gust value to retract awnings and blinds.

```yaml
uart:
  id: rs485_weather
  tx_pin: GPIO17
  rx_pin: GPIO18
  baud_rate: 4800
modbus:
  id: modbus_weather
  uart_id: rs485_weather

packages:
  wind: !include { file: renke/wind-speed.yaml, vars: { modbus_id: modbus_weather } }
  wind_dir: !include { file: renke/wind-direction.yaml, vars: { modbus_id: modbus_weather } }
  lux: !include { file: renke/illuminance.yaml, vars: { modbus_id: modbus_weather } }
```

---

**PL:** Czujniki Renke: wiatr (prędkość i kierunek) oraz światło. Fabrycznie
wszystkie mają adres 1 i 4800 8N1, więc przed podłączeniem razem zmień adresy
(rejestr 2000). Prędkość wiatru ma też porywy z 10 minut – pod zwijanie markiz.
Status: testowy.
