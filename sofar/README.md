# SOFAR solar inverters (G3 Modbus protocol)

KTLX-G3 (3-phase) and KTLM-G3 (1-phase) PV inverters. The PV and grid part
also works on HYD hybrids, which use the same G3 map.

**Status: testing** – register map from the SOFAR G3 Modbus protocol, not yet
verified on a real inverter. Use `ref: main` until a version tag exists.

Older SOFAR inverters that use the legacy map (KTL-X without -G3 and the
"1…40KTL" family) are **not** supported – they answer different addresses.

## Serial line

Factory: **9600 b/s, 8N1, address 1**. Connect the inverter's RS485 A/B
(COM port, see the inverter manual for the pins) to the controller's A/B.

## Usage

```yaml
packages:
  sofar:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: sofar/g3.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          id_prefix: sofar
          name_prefix: "Inverter"
          update_interval: 30s
    refresh: 1d
```

## Entities

State, Power, Grid frequency, Voltage and Current L1/L2/L3 (L2/L3 stay 0 on
1-phase KTLM), PV1 and PV2 voltage/current/power, PV power, PV energy today
and total (Energy dashboard ready); diagnostic: inverter and heatsink
temperature, reactive power, insulation resistance. Grid import/export
today/total are disabled by default – they only count with an energy meter
connected to the inverter.

## Po polsku

Pakiet do falowników SOFAR z protokołem G3 (KTLX-G3, KTLM-G3, część PV/sieć
w HYD). Fabrycznie 9600 b/s, 8N1, adres 1. Starsze falowniki SOFAR (stara
mapa rejestrów) nie są obsługiwane. **Wersja testowa.**
