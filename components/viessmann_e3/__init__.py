"""Viessmann E3 (One Base) – passive CAN listener (collect mode).

Reassembles the unsolicited data-point broadcasts that E3 devices send on
their CAN ID and hands (DID, payload) to sensors. Never transmits.
"""
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID

CODEOWNERS = []
MULTI_CONF = True

CONF_VIESSMANN_E3_ID = "viessmann_e3_id"
CONF_LOG_UNKNOWN = "log_unknown"
CONF_DID = "did"
CONF_OFFSET = "offset"
CONF_VALUE_TYPE = "value_type"
CONF_MULTIPLY = "multiply"
CONF_MASK = "mask"

viessmann_e3_ns = cg.esphome_ns.namespace("viessmann_e3")
ViessmannE3 = viessmann_e3_ns.class_("ViessmannE3", cg.Component)
ValueType = viessmann_e3_ns.enum("ValueType", is_class=True)
VALUE_TYPES = {
    "U8": ValueType.U8,
    "S8": ValueType.S8,
    "U16": ValueType.U16,
    "S16": ValueType.S16,
    "U32": ValueType.U32,
    "S32": ValueType.S32,
    "FLOAT": ValueType.FLOAT32,
}

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(ViessmannE3),
        cv.Optional(CONF_LOG_UNKNOWN, default=False): cv.boolean,
    }
).extend(cv.COMPONENT_SCHEMA)

LISTENER_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_VIESSMANN_E3_ID): cv.use_id(ViessmannE3),
        cv.Required(CONF_DID): cv.int_range(min=1, max=0xFFFF),
        cv.Optional(CONF_OFFSET, default=0): cv.int_range(min=0, max=254),
    }
)


async def register_listener(var, config):
    hub = await cg.get_variable(config[CONF_VIESSMANN_E3_ID])
    cg.add(var.set_did(config[CONF_DID]))
    cg.add(var.set_offset(config[CONF_OFFSET]))
    cg.add(hub.register_listener(var))


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_log_unknown(config[CONF_LOG_UNKNOWN]))
