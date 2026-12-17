# Hörmann SupraMatic / ProMatic Series 4 (HCP bus)

Package: [`supramatic4.yaml`](supramatic4.yaml) · status: **testing (`main`)**

Garage door motors **SupraMatic E/P Series 4** and **ProMatic Series 4** through
the motor's HCP bus, using ESPHome's built-in `hoermann_hcp` component (ESPHome
emulates the Hörmann UAP1 module). Older motors (Series 2/3) use a different
protocol and connector – not supported.

Entities: door (cover), light, vent and half-open buttons, door state text,
bus connected, motor error, motor version and serial number.

## Important

- **The motor is the Modbus master.** ESPHome answers as a server (address 2).
  The HCP line therefore needs its **own RS485 port** with `modbus:` in
  `role: server` – it cannot share a bus with meters or recuperators.
- UART **57600, EVEN parity, 1 stop bit**, 120 Ω across A/B.
- **Not hot-pluggable:** unplugging the adapter or restarting ESPHome (also OTA)
  can lock the motor until it is power-cycled – keep another way into the garage.
- After connecting, run the **bus scan** on the motor (switch in the motor
  on/off, menu 37 on newer boards). Without it the motor does not power the
  socket.

## Wiring – 6-pin RJ12 socket on the motor

| Pin | Signal |
|---|---|
| 1, 2 | GND |
| 3 | B − |
| 4 | A + |
| 5, 6 | +25 V (can supply the controller through a step-down) |

```yaml
uart:
  id: uart_hcp
  tx_pin: GPIO17
  rx_pin: GPIO18
  baud_rate: 57600
  parity: EVEN
  stop_bits: 1
modbus:
  id: modbus_hcp
  uart_id: uart_hcp
  role: server

packages:
  garage: !include
    file: hoermann/supramatic4.yaml
    vars:
      modbus_id: modbus_hcp
```

Notes from the component: while the door moves, any command acts as stop; the
cover shows vent / half-open / stopped as "open" (use the door state text).

---

**PL:** Napędy bram Hörmann SupraMatic E/P i ProMatic serii 4 przez magistralę
HCP (wbudowany komponent ESPHome). Napęd jest masterem, więc potrzebny jest
osobny port RS485 w trybie server, 57600 8E1 – nie łączyć z licznikami.
Gniazdo RJ12 w napędzie: 1–2 GND, 3 B, 4 A, 5–6 +25 V. Po podłączeniu zrobić
skan magistrali w napędzie. Restart ESP albo odpięcie może zablokować napęd do
wyłączenia zasilania. Status: testowy.
