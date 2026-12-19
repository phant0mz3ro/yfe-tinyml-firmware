// GY-521 (MPU6050) stand-in driver, I2C. Returns acceleration in g.
// Temporary: the project target is the ADXL345 over SPI (same interface).
#ifdef SENSOR_MPU6050
#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "sensor.h"

static const uint8_t MPU_ADDR        = 0x68;  // AD0 pin low
static const uint8_t REG_SMPLRT_DIV  = 0x19;
static const uint8_t REG_CONFIG      = 0x1A;
static const uint8_t REG_ACCEL_CFG   = 0x1C;
static const uint8_t REG_ACCEL_XOUT  = 0x3B;
static const uint8_t REG_PWR_MGMT_1  = 0x6B;
static const uint8_t REG_WHO_AM_I    = 0x75;

static const float LSB_PER_G = 16384.0f;  // +/-2 g range

static uint32_t i2cErrors = 0;
static Sample   lastSample = {0, 0, 0};

static bool writeReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(val);
  return Wire.endTransmission() == 0;
}

static bool readRegs(uint8_t reg, uint8_t* buf, size_t len) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)MPU_ADDR, (int)len) != (int)len) return false;
  for (size_t i = 0; i < len; i++) buf[i] = Wire.read();
  return true;
}

bool sensor_init() {
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  Wire.setClock(400000);
  Wire.setTimeOut(5);  // ms; stop a failed read from blocking for a long time

  uint8_t who = 0;
  if (!readRegs(REG_WHO_AM_I, &who, 1)) {
    Serial.println("MPU6050 not found on I2C. Check wiring (SDA=21, SCL=22, 3.3V, GND).");
    return false;
  }
  Serial.printf("MPU6050 WHO_AM_I = 0x%02X (expected 0x68)\n", who);
  if (who != 0x68) Serial.println("Warning: unexpected ID (clone chips often differ). Continuing.");

  bool ok = true;
  ok &= writeReg(REG_PWR_MGMT_1, 0x00);   // wake up
  delay(100);
  ok &= writeReg(REG_CONFIG, 0x01);       // DLPF 184 Hz, 1 kHz internal rate
  ok &= writeReg(REG_SMPLRT_DIV, 0x00);   // 1 kHz / (1 + 0)
  ok &= writeReg(REG_ACCEL_CFG, 0x00);    // +/-2 g
  if (!ok) Serial.println("MPU6050 register write failed");
  return ok;
}

Sample sensor_read() {
  uint8_t b[6];
  if (!readRegs(REG_ACCEL_XOUT, b, 6)) {
    i2cErrors++;
    return lastSample;  // repeat last value on a failed read
  }
  int16_t rx = (int16_t)((b[0] << 8) | b[1]);
  int16_t ry = (int16_t)((b[2] << 8) | b[3]);
  int16_t rz = (int16_t)((b[4] << 8) | b[5]);
  lastSample = { rx / LSB_PER_G, ry / LSB_PER_G, rz / LSB_PER_G };
  return lastSample;
}

uint32_t sensor_error_count() { return i2cErrors; }
#endif  // SENSOR_MPU6050