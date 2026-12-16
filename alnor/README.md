# ALNOR HRU (PremAIR, MinistAIR, SlimAIR, FlatAIR)

Heat recovery units ALNOR HRU with the **HRQ-Modbus** communication module
(BRDG-02R13), RS485 Modbus RTU.

**Status: testing** – register map from the ALNOR *HRQ-Modbus* manual
(ver. 1024), not yet verified on a real unit. Use `ref: main`.

## Serial line

Factory: **19200 b/s, 8 data bits, parity EVEN, 1 stop bit**.
Use the pairing address **207** as `address`. The module supports only
functions 03 and 16 – the package writes with function 16.

## First start – pairing

The module has to be paired with the unit once:

1. Power the unit off and on – it stays in pairing mode for 10 minutes.
2. In Home Assistant enable and press **Pair module** (config, disabled by default).
3. Check the diagnostic entities **Pairing status A/B** – they should read 2 and 1.
4. Power-cycle the unit once more.

## Usage

```yaml
packages:
  alnor:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: alnor/hru.yaml
        vars:
          modbus_id: modbus_rs485
          address: "207"
          id_prefix: alnor
          name_prefix: "Alnor"
          update_interval: 30s
    refresh: 1d
```

## Entities

Indoor / Outdoor / Exhaust / Supply temperature, Exhaust and Supply fan %,
Bypass position, Filter dirty, Defrost active, Error code, Preheater,
Current mode code; control: Mode (Off, Minimum, Low, Nominal, High, Auto, Boost).

## Po polsku

Pakiet do rekuperatorów ALNOR HRU z modułem HRQ-Modbus. Fabrycznie
**19200 b/s, EVEN, adres parowania 207**. Przy pierwszym uruchomieniu trzeba
sparować moduł (przycisk „Pair module” w ciągu 10 minut od włączenia
rekuperatora). **Wersja testowa.**
