# NT18B07 – 7-channel NTC temperature module

Package: [`nt18b07.yaml`](nt18b07.yaml) · status: **testing (`main`)**

Cheap RS485 board for up to seven NTC 10k (B3950) probes – boiler room,
buffer tank, hot water, supply / return of every circuit from one module.

- Factory: **address 1, 9600 8N1**.
- Registers 0–6 (FC03): channels 1–7, signed, ×0.1 °C. An open or shorted
  probe is reported as "unknown".
- Register 254: Modbus address – change it with FC06 (panel Modbus tool).
- Name the channels with vars `name_1` … `name_7`.

```yaml
packages:
  boiler_room: !include
    file: ntc/nt18b07.yaml
    vars:
      modbus_id: modbus_rs485
      address: "5"
      name_prefix: "Boiler room"
      name_1: "Supply"
      name_2: "Return"
      name_3: "Buffer top"
      name_4: "Buffer bottom"
      name_5: "Hot water"
```

---

**PL:** Moduł 7 czujników NTC 10k po RS485. Fabrycznie adres 1, 9600 8N1.
Kanały nazywasz zmiennymi `name_1`…`name_7`. Adres zmieniasz rejestrem 254.
Status: testowy.
