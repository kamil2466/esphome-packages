# LG THERMA V – Modbus RTU

Package: [`therma-v.yaml`](therma-v.yaml) · status: **testing (`main`)**

Air-to-water heat pump LG THERMA V (split and monobloc) using the **built-in
Modbus RTU** of the indoor unit / monobloc PCB. Not for the external gateway
PMBUSB00A (it uses different addressing).

## Wiring and setup

- Modbus terminals A/B on the indoor unit / monobloc PCB (often marked
  `CN_COM` or BMS – check your installation manual) + GND.
- Enable Modbus: **option switch 1, No. 1 = ON**.
- Set the address: wired remote → installer settings → *Modbus Address*.
- 9600 8N1.

```yaml
uart:
  id: rs485
  tx_pin: GPIO17
  rx_pin: GPIO18
  baud_rate: 9600
modbus:
  id: modbus_rs485
  uart_id: rs485

packages:
  heat_pump: !include
    file: lg/therma-v.yaml
    vars:
      modbus_id: modbus_rs485
      address: "1"
```

## Entities

| Type | Register (0-based) | Entity |
|---|---|---|
| coil | 0 / 1 / 2 | Space heating, Hot water, Silent mode (switch) |
| coil | 3 | Start disinfection (button) |
| holding | 0 | Operation mode: Cool 0 / Auto 3 / Heat 4 |
| holding | 1 | Control method: water outlet / inlet / room air |
| holding | 2 / 5 | Target temperature circuit 1 / 2 (×0.1 °C) |
| holding | 8 | Hot water target (×0.1 °C) |
| holding | 9 | Energy state input (0–8) |
| input | 0 | Error code |
| input | 1 | Outdoor unit cycle (Standby/Cooling/Heating) |
| input | 2–7, 9, 10, 12 | Temperatures (×0.1 °C) |
| input | 8 | Flow rate (×0.1 L/min) |
| discrete | 0–7, 9–12 | Flow, pumps, compressor, defrost, DHW, heaters … |

Not included yet: room temperature written from an external thermostat
(holding 3/6), shift value for auto (weather) mode (holding 4/7), emergency
coils 4/5 – check them on a real unit first.

Source: LG THERMA V installation manual, “Modbus gateway memory map”.
Written from scratch.

---

**PL:** Pakiet do pomp LG THERMA V z wbudowanym Modbusem RTU (nie do bramki
PMBUSB00A). Włącz Modbus przełącznikiem opcji 1, nr 1 = ON, adres ustaw w
ustawieniach instalatora sterownika. 9600 8N1. Status: testowy – sprawdzić
na prawdziwej pompie, szczególnie wartości zadane i stany wejść dyskretnych.
