# Vendored VL53L1X ULD driver

The `VL53L1X_*`, `vl53l1_*` files in this directory are the
[rneurink/VL53L1X_ULD](https://github.com/rneurink/VL53L1X_ULD) Arduino
library, version 1.2.3, which wraps STMicroelectronics' VL53L1X Ultra Lite
Driver (ST core files are dual-licensed BSD 3-clause; see the file headers
and `ULD_LICENSE` for the library license).

It is vendored here instead of pulled in as a PlatformIO library because the
upstream library performs its I2C through the Arduino `Wire` object, which
current ESPHome no longer provides on ESP32 (the i2c bus is driven through
ESP-IDF there, on the Arduino framework too). The files live flat in the
component directory because ESPHome only copies a component's top-level
source files into the build.

Local modifications, kept as small as possible:

- `VL53L1X_i2ccoms.cpp` is replaced with an implementation on top of
  ESPHome's `i2c::I2CBus`, installed via
  `esphome::vl53l1x::set_i2ccoms_bus()`. Byte order and transaction shapes
  match the upstream Wire implementation.
- `VL53L1X_i2ccoms.h` and `vl53l1_platform.h` no longer include
  `Arduino.h`/`Wire.h`; the comms header declares the bus setter.
- `VL53L1X_ULD.cpp` takes `millis()`/`delay()` from ESPHome's HAL instead of
  Arduino.
- Include paths are adjusted for the flat layout (upstream keeps these files
  in `core/` and `platform/` subdirectories).

Everything else (`VL53L1X_api.*`, `VL53L1X_calibration.*`,
`vl53l1_error_codes.h`, `vl53l1_types.h`, `vl53l1_platform.cpp`,
`VL53L1X_ULD.h`) is unmodified upstream source.
