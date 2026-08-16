/**
 * @file  VL53L1X_i2ccoms.cpp
 * @brief ESPHome i2c implementation of the ULD comms layer.
 *
 * Replaces the upstream Arduino Wire implementation so the sensor shares
 * ESPHome's i2c bus on every platform, including ESP32 where ESPHome drives
 * the bus through ESP-IDF and the Wire library is not part of the build.
 */

#include "VL53L1X_i2ccoms.h"
#include "vl53l1_error_codes.h"

#include <cstring>

#include "esphome/components/i2c/i2c_bus.h"

namespace esphome {
namespace vl53l1x {

static i2c::I2CBus *i2c_coms_bus = nullptr;  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)

void set_i2ccoms_bus(i2c::I2CBus *bus) { i2c_coms_bus = bus; }

}  // namespace vl53l1x
}  // namespace esphome

// Matches VL53L1X_MAX_I2C_XFER_SIZE in vl53l1_platform.cpp
static const uint32_t MAX_XFER_SIZE = 64;

int8_t i2c_init() {
  return esphome::vl53l1x::i2c_coms_bus != nullptr ? VL53L1_ERROR_NONE : VL53L1_ERROR_CONTROL_INTERFACE;
}

int8_t i2c_write_multi(uint8_t deviceAddress, uint16_t registerAddress, uint8_t *pdata, uint32_t count) {
  auto *bus = esphome::vl53l1x::i2c_coms_bus;
  if (bus == nullptr || count > MAX_XFER_SIZE) {
    return VL53L1_ERROR_CONTROL_INTERFACE;
  }
  // The device expects the 16-bit register index big-endian, followed by the payload.
  uint8_t buffer[MAX_XFER_SIZE + 2];
  buffer[0] = registerAddress >> 8;
  buffer[1] = registerAddress & 0xFF;
  if (count > 0) {
    memcpy(&buffer[2], pdata, count);
  }
  auto err = bus->write((deviceAddress >> 1) & 0x7F, buffer, count + 2);
  return err == esphome::i2c::ERROR_OK ? VL53L1_ERROR_NONE : VL53L1_ERROR_CONTROL_INTERFACE;
}

int8_t i2c_read_multi(uint8_t deviceAddress, uint16_t registerAddress, uint8_t *pdata, uint32_t count) {
  auto *bus = esphome::vl53l1x::i2c_coms_bus;
  if (bus == nullptr) {
    return VL53L1_ERROR_CONTROL_INTERFACE;
  }
  uint8_t index[2] = {(uint8_t) (registerAddress >> 8), (uint8_t) (registerAddress & 0xFF)};
  auto err = bus->write_readv((deviceAddress >> 1) & 0x7F, index, 2, pdata, count);
  return err == esphome::i2c::ERROR_OK ? VL53L1_ERROR_NONE : VL53L1_ERROR_CONTROL_INTERFACE;
}

int8_t i2c_write_byte(uint8_t deviceAddress, uint16_t registerAddress, uint8_t data) {
  return i2c_write_multi(deviceAddress, registerAddress, &data, 1);
}

int8_t i2c_write_word(uint8_t deviceAddress, uint16_t registerAddress, uint16_t data) {
  uint8_t buff[2];
  buff[1] = data & 0xFF;
  buff[0] = data >> 8;
  return i2c_write_multi(deviceAddress, registerAddress, buff, 2);
}

int8_t i2c_write_Dword(uint8_t deviceAddress, uint16_t registerAddress, uint32_t data) {
  uint8_t buff[4];
  buff[3] = data & 0xFF;
  buff[2] = data >> 8;
  buff[1] = data >> 16;
  buff[0] = data >> 24;
  return i2c_write_multi(deviceAddress, registerAddress, buff, 4);
}

int8_t i2c_read_byte(uint8_t deviceAddress, uint16_t registerAddress, uint8_t *data) {
  return i2c_read_multi(deviceAddress, registerAddress, data, 1);
}

int8_t i2c_read_word(uint8_t deviceAddress, uint16_t registerAddress, uint16_t *data) {
  uint8_t buff[2];
  int8_t r = i2c_read_multi(deviceAddress, registerAddress, buff, 2);

  uint16_t tmp;
  tmp = buff[0];
  tmp <<= 8;
  tmp |= buff[1];
  *data = tmp;

  return r;
}

int8_t i2c_read_Dword(uint8_t deviceAddress, uint16_t registerAddress, uint32_t *data) {
  uint8_t buff[4];
  int8_t r = i2c_read_multi(deviceAddress, registerAddress, buff, 4);

  uint32_t tmp;
  tmp = buff[0];
  tmp <<= 8;
  tmp |= buff[1];
  tmp <<= 8;
  tmp |= buff[2];
  tmp <<= 8;
  tmp |= buff[3];
  *data = tmp;

  return r;
}
