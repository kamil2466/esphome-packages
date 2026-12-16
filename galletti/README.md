# Galletti FM fan coil – Modbus RTU

Package: [`fm.yaml`](fm.yaml) – status **testing (`main`)**

Galletti "Open Modbus protocol": RTU 9600 8N1, address from the DIP switch,
≥ 80 ms between commands. Power, sleep, louver swing (coils), mode
Cool / Dry / Fan / Heat / Auto, fan High / Medium / Low / Auto, louver
position, setpoint 16–30 °C, room / water (Ti1, Ti2) / wall pad temperatures,
fan motor rpm, valves, condensate pump, electric heater, float switch,
error bits and an error-reset button.

```yaml
packages:
  fancoil_living:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: galletti/fm.yaml
        vars:
          modbus_id: modbus_rs485
          address: "1"
          id_prefix: fc_living
          name_prefix: "Living room fan coil"
```

## PL – skrót
Klimakonwektory Galletti FM. 9600 8N1, adres z DIP-switcha. Status: testowy.
