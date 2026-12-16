# ORNO OR-WE-514, OR-WE-517 and OR-WE-529

DIN-rail energy meters popular in Poland, RS485 Modbus RTU.

| Meter | File | Phases |
|---|---|---|
| OR-WE-514 | [`or-we-514.yaml`](or-we-514.yaml) | 1 |
| OR-WE-517 (MID, multi-tariff) | [`or-we-517.yaml`](or-we-517.yaml) | 3 |
| OR-WE-529 (MID, bidirectional) | [`or-we-529.yaml`](or-we-529.yaml) | 3 |

**Status: testing** – not yet verified on real meters. Use `ref: main`.

## Serial line

Factory (514 / 517): **9600 b/s, 8 data bits, parity EVEN, 1 stop bit, address 1**.
OR-WE-529: **9600 8N1** (EVEN does not work), address 1.

**Address change:** ORNO meters have no menu for the Modbus address – it is
written over Modbus (OR-WE-529: register 0x1003, FC06; OR-WE-514: 0x0110).
Eastron meters use parity NONE – meters with different parity cannot share one
bus, put them on separate RS485 ports or change the parity in one of them.

## Usage

```yaml
uart:
  - id: uart_rs485
    tx_pin: GPIO17
    rx_pin: GPIO18
    baud_rate: 9600
    parity: EVEN
    stop_bits: 1

packages:
  orno_main:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: orno/or-we-517.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          id_prefix: orno_main
          name_prefix: "Main meter"
          update_interval: 10s
    refresh: 1d
```

## Entities

**OR-WE-517:** L1/L2/L3 voltage, current, power, Frequency, Power, Power factor,
Total energy, L1/L2/L3 energy, Import energy, Export energy; diagnostic
(disabled by default): reactive and apparent power, per-phase power factor,
reactive energy.

**OR-WE-514:** Frequency, Voltage, Current, Power, Power factor, Total energy;
diagnostic: reactive and apparent power, reactive energy.

## Po polsku

Pakiety do liczników ORNO OR-WE-514 (1 faza), OR-WE-517 i OR-WE-529 (3 fazy).
OR-WE-529 fabrycznie 8N1. Adres zmienia się tylko po Modbusie (529: rejestr 0x1003).
Fabrycznie **9600 b/s, parzystość EVEN**, 1 bit stopu, adres 1 – inaczej niż
Eastron (NONE). Liczniki z różną parzystością nie mogą być na jednej
magistrali. **Wersja testowa.**
