# Komfovent Domekt (C6 / C6M controller)

Heat recovery ventilation units Komfovent Domekt R, CF and S with the C6 or
C6M controller, over RS485 Modbus RTU.

**Status: testing** – register map from Komfovent *Description of C6
controller Modbus*, not yet verified on a real unit. Use `ref: main`.

## Serial line

Factory: **19200 b/s, 8 data bits, parity EVEN, 1 stop bit**. Set the Modbus ID
in the C6 web interface. Devices with other settings need a separate RS485 port.

## Usage

```yaml
packages:
  komfovent:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: komfovent/c6.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          id_prefix: komfovent
          name_prefix: "Komfovent"
          update_interval: 30s
    refresh: 1d
```

## Entities

Supply / Extract / Outdoor temperature, Supply / Extract air flow and fan %,
Filter clogging, Power, Heater power, Heat recovery power, Heat exchanger
efficiency, Energy / Heater energy / Recovered energy (Energy dashboard),
Active alarms, Current mode (text); control: On, ECO, Mode
(Away / Normal / Intensive / Boost).

## Po polsku

Pakiet do rekuperatorów Komfovent Domekt ze sterownikiem C6/C6M.
Fabrycznie **19200 b/s, parzystość EVEN**. Odczyt temperatur, przepływów,
filtrów, mocy i energii; sterowanie: włącz/wyłącz, ECO i tryb (Away, Normal,
Intensive, Boost). **Wersja testowa.**
