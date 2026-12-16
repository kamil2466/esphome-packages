# Thessla Green AirPack4

Heat recovery ventilation units AirPack4 (h, v, f – Energy, Energy+, Energy++,
Enthalpy) with the built-in Modbus RTU port (Air-B / Air++ connector, RS485).

**Status: testing** – register map from the Thessla Green document
*Protokół Modbus RTU AirPack4* (08.2022, firmware 4.8x), not yet verified on a
real unit. Use `ref: main` until a version tag exists.

## Serial line

Factory: **9600 b/s, 8N1, address 10** (range 10–19, set in the unit's service menu).
The unit answers at most 16 registers per request – the package stays under it.

## Usage

```yaml
packages:
  airpack:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: thesslagreen/airpack4.yaml
        vars:
          modbus_id: modbus_rs485
          address: "10"
          id_prefix: airpack
          name_prefix: "AirPack"
          update_interval: 30s
    refresh: 1d
```

## Entities

| Entity | Notes |
|---|---|
| Outside / Supply / Extract temperature | °C |
| Before FPX, Supply after duct heater, Before GWC, Room temperature | diagnostic / disabled by default – only with the matching sensor installed |
| Supply / Exhaust air flow | m³/h, only with constant flow (CF) |
| Supply / Exhaust intensity | % |
| Supply / Exhaust filter wear | % |
| Bypass state | Off / Free heating / Free cooling |
| GWC state | disabled by default |
| Warning (E), Error (S), Stop alarm code (S) | alarms |
| Power | switch – on/off like the panel |
| Mode | Automatic / Manual / Temporary |
| Manual air flow | 10–100 %, used in **Manual** mode |
| Special function | Hood, Fireplace, Airing…, Open windows, Empty house |
| Season, Bypass, GWC | configuration |

## Po polsku

Pakiet do rekuperatorów Thessla Green AirPack4 przez Modbus RTU (port Air-B /
Air++). Fabrycznie 9600 b/s, 8N1, **adres 10**. Odczyt temperatur, przepływów,
filtrów, bypassu i alarmów oraz sterowanie: włącz/wyłącz, tryb (auto, ręczny,
chwilowy), intensywność w trybie ręcznym i funkcje specjalne (okap, kominek,
wietrzenie, pusty dom). **Wersja testowa.**
