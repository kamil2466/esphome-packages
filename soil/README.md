# RS485 soil sensors (moisture, temperature, EC, pH)

Status: **testing (`main`)**

| Package | Probe | Registers (FC03) |
|---|---|---|
| [`soil-3in1.yaml`](soil-3in1.yaml) | moisture + temperature + EC | 0x0000 moisture ×0.1 %, 0x0001 temperature ×0.1 °C, 0x0002 EC µS/cm |
| [`soil-4in1.yaml`](soil-4in1.yaml) | as above + pH | + 0x0003 pH ×0.1 |

The common stainless-needle probe (Renke design, also sold by DFRobot,
ComWinTop and many shops). Factory **address 1**, **4800 or 9600 8N1** –
check the label. Address register **0x07D0** (FC06).

Some probes put temperature at 0x0000 and moisture at 0x0001. If moisture
shows the temperature, set `moisture_reg: "1"` and `temperature_reg: "0"`.

Probes with only moisture (and temperature) or 7-in-1 NPK probes use other
maps – not covered yet.

```yaml
packages:
  lawn: !include
    file: soil/soil-3in1.yaml
    vars:
      modbus_id: modbus_rs485
      address: "7"
      id_prefix: soil_lawn
      name_prefix: "Lawn"
```

---

**PL:** Sondy glebowe po RS485: wilgotność, temperatura, przewodność (EC),
opcjonalnie pH. Adres fabryczny 1, prędkość 4800 albo 9600 (z naklejki).
Jeśli wilgotność pokazuje temperaturę, zamień rejestry zmiennymi. Status: testowy.
