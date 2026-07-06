// Header-only SPI driver for the ST L3GD20 / L3GD20H / I3G4250D 3-axis gyroscope.
// These chips share an identical register map; only the WHO_AM_I id differs,
// so a single driver can auto-detect either part at begin().
#pragma once

#include <Arduino.h>
#include <SPI.h>

class L3GD20_I3G4250D {
 public:
  enum Chip : uint8_t {
    CHIP_UNKNOWN = 0x00,
    CHIP_L3GD20 = 0xD4,
    CHIP_L3GD20_TR = 0xD5,
    CHIP_I3G4250D = 0xD3,
  };

  enum Scale : uint8_t {
    SCALE_250DPS = 0x00,
    SCALE_500DPS = 0x10,
    SCALE_2000DPS = 0x20,
  };

  L3GD20_I3G4250D(SPIClass &spi, uint8_t csPin) : _spi(spi), _cs(csPin) {}

  // Detects the chip (L3GD20/L3GD20H/I3G4250D) and configures it for
  // continuous X/Y/Z measurement at the given full scale range.
  // Returns false if no known chip answers on the bus.
  bool begin(Scale scale = SCALE_250DPS, uint32_t spiHz = 5000000) {
    pinMode(_cs, OUTPUT);
    digitalWrite(_cs, HIGH);
    _spi.begin();
    _settings = SPISettings(spiHz, MSBFIRST, SPI_MODE0);

    _chip = static_cast<Chip>(readReg(kRegWhoAmI));
    if (_chip != CHIP_L3GD20 && _chip != CHIP_L3GD20_TR && _chip != CHIP_I3G4250D) {
      return false;
    }

    writeReg(kRegCtrl1, 0x0F);  // normal mode, X/Y/Z enabled, ODR 95Hz
    writeReg(kRegCtrl4, scale);
    _sensitivityDPS = sensitivityFor(scale);
    return true;
  }

  Chip chip() const { return _chip; }

  const char *chipName() const {
    switch (_chip) {
      case CHIP_I3G4250D: return "I3G4250D";
      case CHIP_L3GD20: return "L3GD20";
      case CHIP_L3GD20_TR: return "L3GD20 (TR)";
      default: return "unknown";
    }
  }

  // Raw 16 bit signed sensor counts.
  void readRaw(int16_t &x, int16_t &y, int16_t &z) {
    uint8_t buf[6];
    _spi.beginTransaction(_settings);
    digitalWrite(_cs, LOW);
    _spi.transfer(0xC0 | kRegOutXL);  // read + auto-increment
    for (uint8_t i = 0; i < 6; i++) buf[i] = _spi.transfer(0x00);
    digitalWrite(_cs, HIGH);
    _spi.endTransaction();
    x = static_cast<int16_t>((buf[1] << 8) | buf[0]);
    y = static_cast<int16_t>((buf[3] << 8) | buf[2]);
    z = static_cast<int16_t>((buf[5] << 8) | buf[4]);
  }

  // Angular rate in degrees per second, scaled by the configured full scale range.
  void readDPS(float &x, float &y, float &z) {
    int16_t rx, ry, rz;
    readRaw(rx, ry, rz);
    x = rx * _sensitivityDPS;
    y = ry * _sensitivityDPS;
    z = rz * _sensitivityDPS;
  }

 private:
  static constexpr uint8_t kRegWhoAmI = 0x0F;
  static constexpr uint8_t kRegCtrl1 = 0x20;
  static constexpr uint8_t kRegCtrl4 = 0x23;
  static constexpr uint8_t kRegOutXL = 0x28;

  static float sensitivityFor(Scale scale) {
    switch (scale) {
      case SCALE_500DPS: return 0.0175f;
      case SCALE_2000DPS: return 0.070f;
      default: return 0.00875f;
    }
  }

  uint8_t readReg(uint8_t reg) {
    _spi.beginTransaction(_settings);
    digitalWrite(_cs, LOW);
    _spi.transfer(0x80 | reg);
    uint8_t value = _spi.transfer(0x00);
    digitalWrite(_cs, HIGH);
    _spi.endTransaction();
    return value;
  }

  void writeReg(uint8_t reg, uint8_t value) {
    _spi.beginTransaction(_settings);
    digitalWrite(_cs, LOW);
    _spi.transfer(reg & 0x7F);
    _spi.transfer(value);
    digitalWrite(_cs, HIGH);
    _spi.endTransaction();
  }

  SPIClass &_spi;
  uint8_t _cs;
  SPISettings _settings;
  Chip _chip = CHIP_UNKNOWN;
  float _sensitivityDPS = 0.00875f;
};
