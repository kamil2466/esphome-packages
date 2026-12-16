# Eastron SDM120M and SDM630

DIN-rail energy meters with RS485, Modbus RTU.

| Meter | File | Phases | Factory serial line |
|---|---|---|---|
| SDM120M (SDM120-Modbus) | [`sdm120m.yaml`](sdm120m.yaml) | 1 | 2400 b/s, 8 data bits, 1 stop bit, address 1 – parity: check the meter menu |
| SDM630 (SDM630-Modbus V2) | [`sdm630.yaml`](sdm630.yaml) | 3 | 9600 b/s, 8N1, address 1 |
| SDM72D-M (V2) | [`sdm72d-m.yaml`](sdm72d-m.yaml) | 3 | 9600 b/s, 8N1, address 1 |
| SDM230-Modbus | use [`sdm120m.yaml`](sdm120m.yaml) – same register map | 1 | check the meter menu (2400 or 9600 b/s) |

**Status: testing** – register maps come from the Eastron protocol documents,
not yet verified on real meters. Use `ref: main` until a version tag exists.

## Wiring

| Meter | Controller RS485 |
|---|---|
| A (+) | A (+) |
| B (−) | B (−) |

If the entities stay "unavailable", swap A and B. Use a 120 Ω terminator at the
end of a long bus.

## One bus, several meters

All devices on one RS485 bus must use the **same baud rate and parity**, and
every meter needs its own address. The SDM120M ships at 2400 b/s and the SDM630
at 9600 b/s – set both to 9600 b/s in the meter setup menu before putting them
on one bus. At 2400 b/s a meter answers only a few requests per second, so keep
`update_interval` at 10 s or more.

## Usage

```yaml
packages:
  sdm630_main:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: eastron/sdm630.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          id_prefix: sdm630_main
          name_prefix: "Main"
          update_interval: 10s
    refresh: 1d

  sdm120_heat_pump:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: eastron/sdm120m.yaml
        vars:
          modbus_id: modbus_rs485
          address: "2"
          id_prefix: sdm120_heat_pump
          name_prefix: "Heat pump"
          update_interval: 10s
    refresh: 1d
```

A full example is in [`examples/esp32-rs485-eastron-sdm.yaml`](../examples/esp32-rs485-eastron-sdm.yaml).

## Entities

Energy sensors use `device_class: energy` and `state_class: total_increasing`,
so they can be used directly in the Home Assistant Energy dashboard.
Reactive values, per-phase power factor, line-to-line voltages and neutral
current are diagnostic entities, disabled by default.

### SDM120M

Voltage, Current, Power, Power factor, Frequency, Import energy, Export energy,
Total energy; diagnostic: Apparent power, Reactive power, Import/Export reactive energy.

### SDM630

L1/L2/L3 voltage, current and power, Average voltage, Total current, Power,
Power factor, Frequency, Import energy, Export energy, Total energy,
L1/L2/L3 import energy; diagnostic: L1/L2/L3 power factor, Apparent power,
Reactive power, Import/Export reactive energy, L1-L2/L2-L3/L3-L1 voltage,
Neutral current.

## Po polsku

Pakiety liczników energii Eastron SDM120M (1 faza) i SDM630 (3 fazy) przez
RS485 Modbus RTU. Mapy rejestrów z dokumentacji producenta – **wersja testowa**,
jeszcze nie sprawdzona na prawdziwych licznikach. Liczniki na jednej magistrali
muszą mieć tę samą prędkość i parzystość (SDM120M fabrycznie 2400 b/s, SDM630
9600 b/s – ustaw oba na 9600 b/s w menu licznika) i różne adresy.
