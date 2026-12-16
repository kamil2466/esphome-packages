import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor

from . import (
    CONF_MULTIPLY,
    CONF_VALUE_TYPE,
    LISTENER_SCHEMA,
    VALUE_TYPES,
    register_listener,
    viessmann_e3_ns,
)

DEPENDENCIES = ["viessmann_e3"]

E3Sensor = viessmann_e3_ns.class_("E3Sensor", sensor.Sensor)

CONFIG_SCHEMA = (
    sensor.sensor_schema(E3Sensor)
    .extend(LISTENER_SCHEMA)
    .extend(
        {
            cv.Optional(CONF_VALUE_TYPE, default="S16"): cv.enum(VALUE_TYPES, upper=True),
            cv.Optional(CONF_MULTIPLY, default=1.0): cv.float_,
        }
    )
)


async def to_code(config):
    var = await sensor.new_sensor(config)
    cg.add(var.set_value_type(config[CONF_VALUE_TYPE]))
    cg.add(var.set_multiply(config[CONF_MULTIPLY]))
    await register_listener(var, config)
