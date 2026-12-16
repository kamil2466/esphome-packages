# Pylontech LV CAN protocol – battery monitoring (listen only)

Package: [`can-listen.yaml`](can-listen.yaml) – status **testing (`main`)**

Reads the frames a battery sends to a hybrid inverter over CAN using the
Pylontech low-voltage protocol (500 kbit/s, standard 11-bit IDs, ~1 frame/s).
Many BMS use the same protocol (JK, Seplos, Daly, rack batteries in "Pylon" mode).

The ESP **only listens** (`mode: LISTENONLY`): no ACK, no transmit, so it
cannot disturb the battery–inverter link.

| Frame | Data |
|---|---|
| 0x351 | charge voltage limit, charge / discharge current limit, discharge voltage limit |
| 0x355 | SOC, SOH |
| 0x356 | voltage, current, temperature (power = V × A) |
| 0x359 | protection / warning flags, module count |
| 0x35C | charge / discharge allowed, force / full charge request |
| 0x35E | manufacturer name |

## Usage

```yaml
canbus:
  - platform: esp32_can
    id: can_bms
    tx_pin: GPIO40
    rx_pin: GPIO41
    bit_rate: 500KBPS
    mode: LISTENONLY
    can_id: 0

packages:
  battery:
    url: https://github.com/kamil2466/esphome-packages
    ref: main
    files:
      - path: pylontech/can-listen.yaml
        vars:
          canbus_id: can_bms
          id_prefix: bms
          name_prefix: "Battery"
          throttle: 10s
```

Wiring: CAN-H / CAN-L in parallel to the battery–inverter cable (usually RJ45,
check the battery manual for the pinout). Do not add a 120 Ω terminator –
the bus already has two. Sign of current follows the battery: + charge, − discharge.

---

## PL – skrót

Tylko nasłuch magistrali bateria ↔ falownik (500 kbit/s). ESP nic nie nadaje.
Podłączenie równolegle do kabla bateria–falownik, bez dodatkowego terminatora.
W konfiguracji `canbus:` koniecznie `mode: LISTENONLY`. Status: testowy.
