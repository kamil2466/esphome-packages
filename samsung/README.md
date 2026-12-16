# Samsung EHS – Modbus via MIM-B19N

Package: [`ehs-mim-b19n.yaml`](ehs-mim-b19n.yaml) · status: **testing (`main`)**

Samsung EHS / HT / HE air-to-water heat pumps through the Samsung Modbus
interface **MIM-B19N** (or MIM-B19NT). The pump itself has no RS485 Modbus –
the module translates Samsung's internal bus (F1/F2) to Modbus RTU.

## Wiring and setup

- MIM-B19N **R1 = A, R2 = B**. Module is powered from the outdoor unit (CN12).
- **9600 8E1.** Add a 120 Ω terminator at the end of the line.
- Address = DIP SW4-1 (128) + SW4-2 (64) + SW5-1 (32) + SW5-2 (16) + rotary SW1
  (0–15). Single module: everything OFF, rotary = 1.
- Indoor unit / hydro box: **SEG5 “Use of central control” = 1**, otherwise
  writes are ignored.
- After power-on the module needs up to ~10 min to find the units.

```yaml
uart:
  id: rs485
  tx_pin: GPIO17
  rx_pin: GPIO18
  baud_rate: 9600
  parity: EVEN
modbus:
  id: modbus_rs485
  uart_id: rs485

packages:
  heat_pump: !include
    file: samsung/ehs-mim-b19n.yaml
    vars:
      modbus_id: modbus_rs485
```

## Entities (all holding registers)

| Reg | Entity |
|---|---|
| 0 / 1 / 63 | Gateway error bits, outdoor error, indoor error |
| 2 | Defrosting (0 / 0xFF = off) |
| 5 | Outdoor air (×0.1 °C, not in the official table) |
| 50 | Communication error (bit 2 ready, bit 3 error) |
| 51 | Unit type code (low byte: 0x73–0x75 EHS, 0x78 HT, 0x6E HE) |
| 52 | Space heating on/off |
| 53 | Operation mode: Auto 0 / Cool 1 / Heat 4 |
| 58 / 59 | Room target / room temperature (×0.1 °C, disabled) |
| 60 | Discharge temperature (disabled) |
| 65 / 66 | Water inlet / outlet (×0.1 °C) |
| 68 | Water outlet target (×0.1 °C) |
| 72 / 73 / 74 / 75 | Hot water on/off, mode, target, tank temperature |
| 78 | Quiet mode |

Not included: flow rate, compressor frequency, power etc. They exist only as
“hidden” NASA values that must first be mapped into the module with the
“add new Modbus registers” procedure from the manual – planned as a separate
add-on after testing on a real unit.

Mode codes (53, 73) are from the manual; verify on your unit.

---

**PL:** Pakiet do pomp Samsung EHS/HT/HE przez moduł Samsunga MIM-B19N.
Transmisja 9600 8E1, adres ustawiany przełącznikami na module. W jednostce
wewnętrznej ustaw SEG5 = 1, inaczej zapis nie działa. Przepływ, moc i
częstotliwość sprężarki wymagają dodatkowego zaprogramowania modułu – zrobimy
to osobno po testach. Status: testowy.
