import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import text_sensor

from . import LISTENER_SCHEMA, register_listener, viessmann_e3_ns

DEPENDENCIES = ["viessmann_e3"]

CONF_LENGTH = "length"

# Publishes the payload of a DID as hex (for discovering new data points).
E3TextSensor = viessmann_e3_ns.class_("E3TextSensor", text_sensor.TextSensor)

CONFIG_SCHEMA = (
    text_sensor.text_sensor_schema(E3TextSensor)
    .extend(LISTENER_SCHEMA)
    .extend({cv.Optional(CONF_LENGTH, default=32): cv.int_range(min=1, max=64)})
)


async def to_code(config):
    var = await text_sensor.new_text_sensor(config)
    cg.add(var.set_length(config[CONF_LENGTH]))
    await register_listener(var, config)
