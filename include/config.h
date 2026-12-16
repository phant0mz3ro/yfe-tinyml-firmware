#pragma once
// Single source of truth for firmware parameters.
// Keep in sync with the team parameters sheet (WP1 pins, WP3 window, A1 sample rate).

// ---- Sampling / windowing (confirm after A1 meeting) ----
#define SAMPLE_RATE_HZ   1000   // must divide 1000 while using the tick-based scheduler
#define WINDOW_SIZE      512    // samples per axis per window (WP3 / WP5)
#define WINDOW_STRIDE    512    // new window every N samples (512 = no overlap)

static_assert(1000 % SAMPLE_RATE_HZ == 0,
              "Tick-based sampling needs a rate that divides 1000. "
              "Move to a hardware timer or sensor DRDY interrupt for 800/1600 Hz.");

// ---- Serial ----
#define SERIAL_BAUD      115200 // raise (e.g. 921600) when UART forwarding is added

// ---- Pins (placeholders until WP1 locks the pin map) ----
// Classic ESP32 VSPI defaults for the ADXL345 over SPI
#define PIN_SPI_SCK      18
#define PIN_SPI_MISO     19
#define PIN_SPI_MOSI     23
#define PIN_SPI_CS       5
#define PIN_ADXL_INT1    4
// I2C pins for the GY-521 (MPU6050) stand-in, classic ESP32 defaults
#define PIN_I2C_SDA      21
#define PIN_I2C_SCL      22
