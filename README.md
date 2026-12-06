# YFE TinyML Vibration Sensor - Firmware (WP2)

ESP32 firmware for the predictive maintenance vibration sensor
(ADXL345 + ESP32-S3 + Edge Impulse).

## Status
- [x] Fake-signal sampling at 1 kHz into a 512-sample ring buffer
- [x] Window-ready detection and timing stats
- [ ] MPU6050 (GY-521) stand-in driver
- [ ] ADXL345 SPI driver
- [ ] UART data-forwarding mode (WP8)
- [ ] Edge Impulse inference
- [ ] ESP32-S3 port

## Build environment
- PlatformIO, Arduino framework, platform `espressif32@6.9.0`
- Prototype board: classic ESP32 dev kit (`esp32dev`). Target: ESP32-S3 (`esp32s3` env).

## Build and flash
```
pio run -e esp32dev -t upload
pio device monitor
```
Expected output: one `window ready` line about every 0.512 s.

## Layout
- `include/config.h` - sample rate, window size, pins (single source of truth)
- `include/sensor.h` - sensor interface (fake, MPU6050 and ADXL345 are swappable)
- `include/ring_buffer.h` - circular buffer
- `src/main.cpp` - sampling and processing tasks
- `src/sensor_fake.cpp` - synthetic signal source
- `docs/` - write-ups and the flow diagram
