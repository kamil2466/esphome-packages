# Deye SUN-…K-SG04LP3 (3-phase low-voltage hybrid)

Deye SUN-5K … 12K-SG04LP3 hybrid inverters (also sold as Sunsynk 3-phase LV)
over RS485 Modbus RTU. Read only.

**Status: testing** – not yet verified on a real inverter. Use `ref: main`.
Other Deye families (1-phase SG03LP1, high-voltage SG01HP3) use different
registers and are not covered.

## Serial line

9600 b/s, 8N1, address 1 – use the inverter's **Modbus** port (RS485 pins of
the RJ45 marked Modbus/RS485), not the BMS port.

## Usage

```yaml
packages:
  deye:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: deye/sg04lp3.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          id_prefix: deye
          name_prefix: "Deye"
          update_interval: 30s
    refresh: 1d
```

## Entities

State, PV1/PV2 power, voltage, current, Battery SOC / power (+ discharge,
− charge) / voltage / current, Grid power (+ import, − export), Grid voltage
L1–L3, Load power (per phase disabled by default), energy today and total
for PV, battery charge/discharge, grid import/export and load (Energy
dashboard ready); diagnostic: battery, DC and AC temperature.

## Po polsku

Pakiet do hybrydowych falowników Deye SG04LP3 (3 fazy, bateria niskonapięciowa)
przez RS485 – tylko odczyt. 9600 b/s, 8N1, adres 1, port Modbus (nie BMS).
**Wersja testowa.**
