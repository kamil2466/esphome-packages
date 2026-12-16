# RS485 liquid level / pressure transmitter

Submersible level probes and pressure transmitters with the common
"MODBUS level transmitter" protocol (sold under many brands). Reads the level
in the unit the probe is set to and calculates the tank fill in %.

**Status: testing** – a few brands use a different register map. Check that
*Level* changes when you lift the probe in and out of water.

## Serial line

Most probes: **9600 b/s, 8N1, address 1**. Change the address if another
device on the bus also uses 1.

## Usage

```yaml
packages:
  tank_rain:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: level/rs485-level-transmitter.yaml
        vars:
          modbus_id: modbus_rs485
          address: "2"
          id_prefix: tank_rain
          name_prefix: "Rain tank"
          update_interval: 30s
          unit: "cm"            # unit from the probe label / settings
          full_level: "200"     # level of a full tank, same unit
    refresh: 1d
```

## Entities

| Entity | Notes |
|---|---|
| Level | in `unit`, decimal places read from the probe (register 0x0003) |
| Fill | % of `full_level` |
| Decimal places, Range full scale | diagnostic, disabled by default |

## Po polsku

Pakiet do sond poziomu cieczy i przetworników ciśnienia RS485 ze wspólnym
protokołem „MODBUS level transmitter”. Podajesz jednostkę z tabliczki sondy
(`unit`) i poziom pełnego zbiornika (`full_level`) – pakiet pokazuje poziom
i wypełnienie w %. **Wersja testowa.**
