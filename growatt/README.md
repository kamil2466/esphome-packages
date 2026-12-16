# Growatt solar inverters

Growatt PV inverters over RS485 Modbus RTU. The package wraps the built-in
ESPHome component `growatt_solar` and only adds consistent names and vars.

**Status: testing** – use `ref: main`.

## Serial line

9600 b/s, 8N1, address 1 (check the inverter menu).

## Usage

```yaml
packages:
  growatt:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: growatt/inverter.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          id_prefix: growatt
          name_prefix: "Growatt"
          update_interval: 30s
          protocol_version: RTU2   # RTU for older inverters, RTU2 for MIC/MIN/MAX
    refresh: 1d
```

## Entities

Power, PV power, Grid frequency, Energy today / total, Voltage / Current / Power
L1 (L2 and L3 disabled by default – enable on 3-phase inverters), PV1 and PV2
voltage / current / power; diagnostic: Status code (0 waiting, 1 normal,
3 fault), Temperature.

## Po polsku

Pakiet do falowników Growatt przez RS485 – korzysta z wbudowanego w ESPHome
komponentu `growatt_solar`. Zmienna `protocol_version`: RTU dla starszych,
RTU2 dla serii MIC, MIN, MAX. **Wersja testowa.**
