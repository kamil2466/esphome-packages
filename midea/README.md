# Midea M-Thermal heat pump (and rebrands) – Modbus RTU

Package: [`heat-pump.yaml`](heat-pump.yaml) – status **testing (`main`)**

Midea air-to-water heat pumps (M-Thermal Mono / Split / Arctic) and the
same units sold as Rotenso, Airwell, Ferroli, Artel, Kaisai, Pro-Klima, …

## Wiring

Indoor unit / hydro box → back of the **wired controller** (display):
terminals **H1 / H2** (RS485 A / B) and **E** (ground). 9600 8N1, address 1.
The ESP is the master, the wired controller answers. Power everything off
before opening the unit.

## Entities

* Temperatures: water inlet / outlet, T1, outdoor, room Ta, tank T5, discharge
* Compressor frequency + "running", fan speed, pressures, outdoor current / voltage
* Water flow, compressor hours, current fault code
* Energy: electrical consumed, heat produced (kWh)
* Defrost, backup heater IBH1, tank heater TBH, pump, alarm
* **Controls:** power room / zone 1 / zone 2 / hot water (register 0 bits,
  read-modify-write), operating mode Auto / Cool / Heat, water setpoints
  zone 1 / zone 2, room setpoint, hot water setpoint

Write a value only after the first successful read (the package checks this).

```yaml
uart:
  id: rs485
  tx_pin: GPIO17
  rx_pin: GPIO18
  baud_rate: 9600
modbus:
  id: modbus_rs485
  uart_id: rs485
  flow_control_pin: GPIO8

packages:
  heat_pump:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: midea/heat-pump.yaml
        vars:
          modbus_id: modbus_rs485
          name_prefix: "Heat pump"
```

Credits: register map cross-checked with
[Mosibi/Midea-heat-pump-ESPHome](https://github.com/Mosibi/Midea-heat-pump-ESPHome) (Apache-2.0).
This package is written from scratch.

## PL – skrót

Pompy ciepła Midea i ich klony (np. Rotenso). Podłączenie do H1/H2/E z tyłu
sterownika przewodowego. 9600 8N1, adres 1. Odczyt temperatur, sprężarki,
energii i błędów oraz sterowanie: zasilanie stref i CWU, tryb, nastawy.
Status: testowy.
