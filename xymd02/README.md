# XY-MD02 – temperature & humidity (RS485 Modbus)

Package: [`xy-md02.yaml`](xy-md02.yaml) · status: **testing (`main`)**

Cheap DIN-rail temperature / humidity transmitter (SHT20 or SHT40 inside), sold
under many names (XY-MD02, RBS-155 …). Good for switchboards, boiler rooms,
garages.

- Supply 5–30 V DC, RS485 A/B.
- Factory: **address 1, 9600 8N1**.
- Input registers (FC04): 0x0001 temperature (signed, ×0.1 °C),
  0x0002 humidity (×0.1 %RH). The package adds dew point.
- Settings block (holding, FC03): 0x0101 address, 0x0102 baud rate,
  0x0103 / 0x0104 temperature / humidity correction.
- Change the address: write register 0x0101 (FC06 or FC16), then power-cycle.
  The panel's Modbus tool can do it.

```yaml
packages:
  room_th: !include
    file: xymd02/xy-md02.yaml
    vars:
      modbus_id: modbus_rs485
      address: "1"
```

---

**PL:** Tani czujnik temperatury i wilgotności na szynę DIN. Fabrycznie adres 1,
9600 8N1. Adres zmieniasz zapisem rejestru 0x0101 i wyłączeniem zasilania.
Pakiet liczy też punkt rosy. Status: testowy.
