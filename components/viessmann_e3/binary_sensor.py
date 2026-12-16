import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import binary_sensor

from . import CONF_MASK, LISTENER_SCHEMA, register_listener, viessmann_e3_ns

DEPENDENCIES = ["viessmann_e3"]

E3BinarySensor = viessmann_e3_ns.class_("E3BinarySensor", binary_sensor.BinarySensor)

CONFIG_SCHEMA = (
    binary_sensor.binary_sensor_schema(E3BinarySensor)
    .extend(LISTENER_SCHEMA)
    .extend({cv.Optional(CONF_MASK, default=0xFF): cv.int_range(min=1, max=0xFF)})
)


async def to_code(config):
    var = await binary_sensor.new_binary_sensor(config)
    cg.add(var.set_mask(config[CONF_MASK]))
    await register_listener(var, config)
