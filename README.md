# L3GD20_I3G4250D

[![Arduino Library](https://img.shields.io/badge/Arduino-Library-blue.svg)](https://www.arduino.cc/reference/en/libraries/)
[![CMake](https://img.shields.io/badge/CMake-Supported-blue.svg)](https://cmake.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

Header-only Arduino SPI driver for the ST MEMS 3-axis digital gyroscopes
**L3GD20** / **L3GD20H** and their register-compatible successor **I3G4250D**.

These three chips share an identical SPI register map — only the
`WHO_AM_I` id differs (`0xD4`, `0xD5`, `0xD3` respectively). `begin()`
auto-detects whichever one is on the bus, so the same sketch works on
both older boards (shipped with L3GD20) and newer boards (shipped with
I3G4250D, e.g. current-production STM32F411E-Discovery boards).

## Why this library exists

No published Arduino library covers both requirements at once:
- Adafruit's `Adafruit_L3GD20_U` speaks SPI, but its `begin()` chip-id
  check only accepts `0xD4`/`0xD7` and rejects the I3G4250D's `0xD3`.
- Libraries that do know the I3G4250D (e.g. RAKwireless's) are I2C-only.

This library implements the shared register map directly over SPI and
detects all three chip ids.

## Install

For Arduino, you can download the library as zip and call include Library -> zip library. Or you can git clone this project into the Arduino libraries folder e.g. with

```
cd  ~/Documents/Arduino/libraries
git clone https://github.com/pschatzmann/L3GD20_I3G4250D.git
```

This library also ships a `CMakeLists.txt` so it can be used as a CMake
`INTERFACE` library, e.g. with [PlatformIO](https://platformio.org/) or a
plain CMake-based build:

```cmake
add_subdirectory(L3GD20_I3G4250D)
target_link_libraries(your_target PRIVATE L3GD20_I3G4250D)
```

## Usage

```cpp
#include <SPI.h>
#include <L3GD20_I3G4250D.h>

SPIClass gyroSPI(MOSI_PIN, MISO_PIN, SCK_PIN);
L3GD20_I3G4250D gyro(gyroSPI, CS_PIN);

void setup() {
  Serial.begin(115200);
  if (!gyro.begin()) {
    Serial.println("gyroscope not detected");
  } else {
    Serial.println(gyro.chipName());
  }
}

void loop() {
  float x, y, z;
  gyro.readDPS(x, y, z);  // degrees per second
  Serial.print(x); Serial.print(", ");
  Serial.print(y); Serial.print(", ");
  Serial.println(z);
  delay(500);
}
```

## API

- `L3GD20_I3G4250D(SPIClass &spi, uint8_t csPin)`
- `bool begin(Scale scale = SCALE_250DPS, uint32_t spiHz = 5000000)`
- `Chip chip() const` / `const char *chipName() const`
- `void readRaw(int16_t &x, int16_t &y, int16_t &z)`
- `void readDPS(float &x, float &y, float &z)`

`Scale` is one of `SCALE_250DPS`, `SCALE_500DPS`, `SCALE_2000DPS`.

## References

- [L3GD20 datasheet](https://www.st.com/resource/en/datasheet/l3gd20.pdf)
- [I3G4250D datasheet](https://www.st.com/resource/en/datasheet/i3g4250d.pdf)

## Example

See [examples-custom-boards/stm32f411-discovery/imu](https://github.com/pschatzmann/arduino-audio-tools/tree/main/examples/examples-custom-boards/stm32f411-discovery/imu)
in [arduino-audio-tools](https://github.com/pschatzmann/arduino-audio-tools) for a full sketch that combines this
driver with the on-board LSM303AGR accelerometer/magnetometer.
