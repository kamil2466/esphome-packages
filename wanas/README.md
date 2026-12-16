# Wanas (TECH ST-340 controller)

Wanas heat recovery units (350, 355, 550, 555, Combo) with the TECH ST-340
controller, over RS485 Modbus RTU.

**Status: testing** – register map verified by the community on ST-340
firmware 2.1.27. Use `ref: main`.

## Serial line

Factory: **19200 b/s, 8 data bits, parity EVEN, 1 stop bit, address 1**.
The Wanas internet module (eModul) and Modbus may not work at the same time.

## Usage

```yaml
packages:
  wanas:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: wanas/st-340.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          id_prefix: wanas
          name_prefix: "Wanas"
          update_interval: 15s
    refresh: 1d
```

## Entities

Supply / Exhaust air flow and gear, Outdoor / Exhaust / Supply / Room
temperature (EXTRA disabled by default), Days to filter change, Filter change
needed, GWC / Bypass / Humidifier / Heater / Cooler / Holiday active, Error
code; control: Party (0–720 min, switches fans to gear 3), Holiday (days),
GWC / Bypass / Humidifier enabled.

The controller has no "set gear now" register – the live gear comes from the
active zone of the weekly program. Party mode is the simple way to boost.

## Po polsku

Pakiet do rekuperatorów Wanas ze sterownikiem TECH ST-340. Fabrycznie
**19200 b/s, EVEN, adres 1**. Sterownik nie ma rejestru „ustaw bieg teraz” –
bieg wynika z aktywnej strefy programu tygodniowego. Do szybkiego podbicia
służy funkcja Impreza (bieg 3 na zadany czas). **Wersja testowa.**
