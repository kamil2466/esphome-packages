# Zehnder ComfoAir Q (Q350 / Q450 / Q600)

Heat recovery ventilation unit, connected over CAN (ComfoNet, 50 kb/s,
extended frames). Reads temperatures, humidity, fan flow/speed, power,
energy, filter days, bypass state; controls fan level, boost, bypass,
away mode, temperature profile and balance mode.

The package is a thin wrapper around
[belsander/esphome-zehnder-comfoair](https://github.com/belsander/esphome-zehnder-comfoair)
(GPL-3.0). The component and its entity files are loaded from that repository,
pinned to a fixed commit, and attached to the CAN bus already defined in your
device config. Files in this folder are licensed under GPL-3.0.

## Wiring

Connect CAN H / CAN L (and GND) of your controller to the ComfoNet connector
of the unit. Keep this CAN bus for the ventilation unit only – do not share it
with other CAN devices.

## Usage

Your device config must already have a `canbus:` component with an `id`
(platform `esp32_can`). The component sets the bit rate to 50 kb/s.

```yaml
packages:
  zehnder:
    url: https://github.com/kamil2466/esphome-packages
    ref: main                 # use a version tag once released
    files:
      - path: zehnder/comfoair-q.yaml
        vars:
          canbus_id: can_bus  # id of your canbus: component
      # optional thermostat entity (switches Warm / Normal / Cool profile)
      # - path: zehnder/comfoair-q-climate.yaml
    refresh: 1d
```

Only one ComfoAir Q per device (fixed ids, as in the upstream package).

## Entity ids used

`comfoair`, `comfoair_fan`, `comfoair_fan_output`, `power`, `energy_ytd`,
`fan_level`, `fan_level_select`, `auto_ventilation`, `away_mode`,
`extract_air_temp` and others from the upstream files – make sure your own
config does not use the same ids.

## Status

Config validated with ESPHome 2026.11. Hardware test in progress.
