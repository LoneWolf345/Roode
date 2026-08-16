import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import text_sensor
from esphome.const import ENTITY_CATEGORY_DIAGNOSTIC
from . import Roode, CONF_ROODE_ID

DEPENDENCIES = ["roode"]

VERSION = "version"
ENTRY_EXIT_EVENT = "entry_exit_event"

TYPES = [VERSION, ENTRY_EXIT_EVENT]

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_ROODE_ID): cv.use_id(Roode),
        cv.Optional(VERSION): text_sensor.text_sensor_schema(
            icon="mdi:git",
            entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
        ),
        cv.Optional(ENTRY_EXIT_EVENT): text_sensor.text_sensor_schema(
            icon="mdi:sign-direction",
            entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
        ),
    }
)


async def setup_conf(config, key, hub):
    if key in config:
        sens = await text_sensor.new_text_sensor(config[key])
        cg.add(getattr(hub, f"set_{key}_text_sensor")(sens))


async def to_code(config):
    hub = await cg.get_variable(config[CONF_ROODE_ID])
    for key in TYPES:
        await setup_conf(config, key, hub)
