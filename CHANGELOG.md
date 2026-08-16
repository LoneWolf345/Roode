# Changelog

## Unreleased

- Restore compatibility with current ESPHome (validated against 2026.6.5):
  migrate to `number_schema()`, `binary_sensor_schema()`, `text_sensor_schema()`
  and drop APIs removed from ESPHome (`NUMBER_SCHEMA`, `BINARY_SENSOR_SCHEMA`),
  update the ESP8266 CI config to the modern `esp8266:` platform syntax
- Vendor the VL53L1X_ULD driver (v1.2.3) into `components/vl53l1x/uld/` and
  route its I2C through ESPHome's own i2c bus instead of Arduino `Wire`, which
  current ESPHome no longer provides on ESP32 (its i2c bus runs on ESP-IDF
  there, Arduino framework included)
- Apply the intended timing-budget reduction in `ranging.h` where it takes
  effect (`Longer` 100ms -> 50ms, `Longest` 200ms -> 100ms); the previous change
  had only edited unused variables
- Remove the unused timing-budget statics from `roode.h`
- Presence binary sensor now defaults to the `occupancy` device class
- Document `resetCounter()` / `recalibration()` template buttons; point
  `external_components` at this fork; fix the stale sensor example keys in the
  README
- CI: pin ESPHome and action versions, run on pull requests

## 1.5.1



## 1.5.0

- Manual ROI configuration fixed
- Sensor initialization fixed
- Fix setup priorities to ensure proper boot up
- Code formatting
- Cleanup

## 1.4.1

- Timing budget test by @Lyr3x in #60
- Restructure configuration by @Lyr3x in #61
- v1.4.0 by @Lyr3x in #55
- Improve roi calibration by @Lyr3x in #64
- Fix presence sensor and wdt crashes by @Lyr3x in #67
- Improve sensor creation, initialization and measurement reads by @Lyr3x in #68
- Use sampling always by @Lyr3x in #71
- Improve error log and fix manual mode by @Lyr3x in #73
- Configure IDE intellisense by @CarsonF in #74
- Fix error handling by @Lyr3x in #75
- Fix manual roi setting by @Lyr3x in #78
