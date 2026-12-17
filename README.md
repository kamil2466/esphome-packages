# ESPHome packages

Ready-to-use ESPHome packages for Modbus RTU and CAN devices.
Every package is hardware independent: it contains only the device part
(`modbus_controller` + entities). Your own device config keeps the UART,
pins and the `modbus:` / `canbus:` component, so a package works on any ESP32/ESP8266
board or DIN controller running ESPHome that has the right port (RS485 or CAN).

## Available packages

| Device | File | Current version |
|---|---|---|
| HOTCOLD HCEM-08 – CO2, VOC, temperature, humidity | [`hotcold/hcem-08.yaml`](hotcold/) | `hcem-08-v1.0` |
| Zehnder ComfoAir Q – ventilation unit over CAN (ComfoNet) | [`zehnder/comfoair-q.yaml`](zehnder/) | testing (`main`) |
| Eastron SDM630 – 3-phase energy meter | [`eastron/sdm630.yaml`](eastron/) | testing (`main`) |
| Eastron SDM120M – 1-phase energy meter | [`eastron/sdm120m.yaml`](eastron/) | testing (`main`) |
| Eastron SDM72D-M – 3-phase energy meter | [`eastron/sdm72d-m.yaml`](eastron/) | testing (`main`) |
| ZAMEL LEM-06 – 1-phase bidirectional energy meter | [`zamel/lem-06.yaml`](zamel/) | testing (`main`) |
| ZAMEL LEM-60 – 3-phase bidirectional energy meter | [`zamel/lem-60.yaml`](zamel/) | testing (`main`) |
| CHINT DTSU666 – 3-phase energy meter | [`chint/dtsu666.yaml`](chint/) | testing (`main`) |
| CHINT DDSU666 – 1-phase energy meter | [`chint/ddsu666.yaml`](chint/) | testing (`main`) |
| ORNO OR-WE-529 – 3-phase bidirectional energy meter | [`orno/or-we-529.yaml`](orno/) | testing (`main`) |
| F&F LE-03MQ – 3-phase bidirectional energy meter | [`fif/le-03mq.yaml`](fif/) | testing (`main`) |
| F&F LE-01MR v2 – 1-phase bidirectional energy meter | [`fif/le-01mr-v2.yaml`](fif/) | testing (`main`) |
| F&F LE-03M – 3-phase energy meter (energy only) | [`fif/le-03m.yaml`](fif/) | testing (`main`) |
| SOCOMEC COUNTIS E (E2x/E3x/E4x) – 3-phase energy meter | [`socomec/countis-e.yaml`](socomec/) | testing (`main`) |
| SOCOMEC COUNTIS E13 / E14 – 1-phase energy meter | [`socomec/countis-e1x.yaml`](socomec/) | testing (`main`) |
| ORNO OR-WE-517 – 3-phase energy meter | [`orno/or-we-517.yaml`](orno/) | testing (`main`) |
| ORNO OR-WE-514 – 1-phase energy meter | [`orno/or-we-514.yaml`](orno/) | testing (`main`) |
| Thessla Green AirPack4 – heat recovery ventilation unit | [`thesslagreen/airpack4.yaml`](thesslagreen/) | testing (`main`) |
| Komfovent Domekt (C6 / C6M) – heat recovery ventilation unit | [`komfovent/c6.yaml`](komfovent/) | testing (`main`) |
| ALNOR HRU (HRQ-Modbus) – heat recovery ventilation unit | [`alnor/hru.yaml`](alnor/) | testing (`main`) |
| Wanas (TECH ST-340) – heat recovery ventilation unit | [`wanas/st-340.yaml`](wanas/) | testing (`main`) |
| PRO-VENT MISTRAL (RC7, S7 map) – heat recovery ventilation unit | [`provent/mistral-s7.yaml`](provent/) | testing (`main`) |
| BRINK Flair (UWA2-B) – heat recovery ventilation unit | [`brink/flair.yaml`](brink/) | testing (`main`) |
| SOFAR KTLX-G3 / KTLM-G3 – solar inverter (G3 protocol) | [`sofar/g3.yaml`](sofar/) | testing (`main`) |
| Growatt – solar inverter (built-in `growatt_solar`) | [`growatt/inverter.yaml`](growatt/) | testing (`main`) |
| Deye SUN-…K-SG04LP3 – 3-phase hybrid inverter | [`deye/sg04lp3.yaml`](deye/) | testing (`main`) |
| Pylontech LV CAN battery / BMS – listen only | [`pylontech/can-listen.yaml`](pylontech/) | testing (`main`) |
| Felicity Solar LiFePO4 rack battery (LPBF / LPBA / FLA) | [`felicity/lpbf-fla.yaml`](felicity/) | testing (`main`) |
| Viessmann E3 heat pump (Vitocal 250 …) – CAN listen only | [`viessmann/vitocal-e3.yaml`](viessmann/) | testing (`main`) |
| Viessmann Vitocharge VX3 – CAN listen only | [`viessmann/vitocharge-vx3.yaml`](viessmann/) | testing (`main`) |
| Viessmann energy meter E380 CA – CAN listen only | [`viessmann/e380ca.yaml`](viessmann/) | testing (`main`) |
| Midea M-Thermal heat pump (Rotenso, Airwell, Ferroli …) | [`midea/heat-pump.yaml`](midea/) | testing (`main`) |
| LG THERMA V heat pump | [`lg/therma-v.yaml`](lg/) | testing (`main`) |
| Samsung EHS heat pump (MIM-B19N) | [`samsung/ehs-mim-b19n.yaml`](samsung/) | testing (`main`) |
| NIBE F-series heat pump (MODBUS 40) | [`nibe/f-series-modbus40.yaml`](nibe/) | testing (`main`) |
| KinCony single-phase energy meter | [`kincony/meter-1p.yaml`](kincony/) | testing (`main`) |
| KinCony three-phase energy meter (KC868-Meter-7P) | [`kincony/meter-3p.yaml`](kincony/) | testing (`main`) |
| Galletti FM fan coil | [`galletti/fm.yaml`](galletti/) | testing (`main`) |
| Innova AirLeaf fan coil | [`innova/airleaf.yaml`](innova/) | testing (`main`) |
| Ideal Clima Ikaro fan coil | [`idealclima/ikaro.yaml`](idealclima/) | testing (`main`) |
| RS485 liquid level / pressure transmitter | [`level/rs485-level-transmitter.yaml`](level/) | testing (`main`) |
| XY-MD02 – temperature & humidity (DIN rail) | [`xymd02/xy-md02.yaml`](xymd02/) | testing (`main`) |
| Renke RS-FSJT-N01 – wind speed | [`renke/wind-speed.yaml`](renke/) | testing (`main`) |
| Renke RS-FXJT-N01 – wind direction | [`renke/wind-direction.yaml`](renke/) | testing (`main`) |
| Renke RS-GZ-N01 / RS-GZWS-N01 – illuminance (+ T, RH) | [`renke/illuminance.yaml`](renke/) | testing (`main`) |
| Elsner P03/3-Modbus (-GPS) – weather station (wind, 3× sun, rain) | [`elsner/p03-3-modbus.yaml`](elsner/) | testing (`main`) |
| Ampio M-METEO – weather station | [`ampio/m-meteo.yaml`](ampio/) | testing (`main`) |
| Hörmann SupraMatic / ProMatic Series 4 – garage door (HCP bus) | [`hoermann/supramatic4.yaml`](hoermann/) | testing (`main`) |
| NT18B07 – 7-channel NTC temperature module | [`ntc/nt18b07.yaml`](ntc/) | testing (`main`) |
| RS485 soil sensor 3-in-1 / 4-in-1 (moisture, temperature, EC, pH) | [`soil/soil-3in1.yaml`](soil/) | testing (`main`) |

## Gateway templates

JSON templates for the RS485 / CAN gateway live next to the ESPHome packages
(`*.bramka.json`) and are listed in [`index.json`](index.json).
The gateway's web panel downloads the list from this repository.
Format: [`TEMPLATES.md`](TEMPLATES.md).

| Device | Template | Version |
|---|---|---|
| HOTCOLD HCEM-08 | [`hotcold/hcem-08.bramka.json`](hotcold/hcem-08.bramka.json) | 1.0 |

## How to use

Add to your device config (you already have `uart:` and `modbus:` there):

```yaml
packages:
  hcem_living_room:
    url: https://github.com/kamil2466/esphome-packages
    ref: hcem-08-v1.0          # always pin a version tag
    files:
      - path: hotcold/hcem-08.yaml
        vars:
          modbus_id: modbus_rs485       # id of your modbus: component
          address: "1"                  # Modbus address of the sensor
          id_prefix: hcem_living_room   # unique per sensor
          name_prefix: "Living room"
          update_interval: 30s
    refresh: 1d
```

More sensors on the same bus: add the package again under another key,
with a different `address`, `id_prefix` and `name_prefix`.
A full example config is in [`examples/`](examples/).

### Versions

Each package has its own tags: `<package>-vX.Y` (e.g. `hcem-08-v1.0`).
Pin the tag in `ref:` – changes in the repository never update your device
until you change the tag yourself.

## License

MIT – see [LICENSE](LICENSE). Exception: the `zehnder/` folder is GPL-3.0
(based on belsander/esphome-zehnder-comfoair) – see [zehnder/LICENSE](zehnder/LICENSE).

---

## Po polsku

Gotowe pakiety ESPHome do urządzeń Modbus RTU i CAN. Pakiet zawiera
tylko część urządzenia – UART, piny i `modbus:` zostają w Twoim configu,
więc pakiet działa na każdym sterowniku z ESPHome i portem RS485.
Dołączasz go w sekcji `packages:` jak w przykładzie wyżej, podając
`modbus_id` swojej magistrali, adres czujnika i własne prefiksy nazw.

Licencja: MIT (folder `zehnder/` – GPL-3.0).
