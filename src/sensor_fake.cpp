// Fake sensor: 50 Hz sine on X, 120 Hz sine on Y, gravity on Z, plus noise.
// Lets the buffer, timing and later the Edge Impulse pipeline be tested with no hardware.
#include <Arduino.h>
#ifndef SENSOR_MPU6050
#include <math.h>
#include "config.h"
#include "sensor.h"

static uint32_t n = 0;

bool sensor_init() {
  randomSeed(42);
  return true;
}

static float noise() {
  return ((float)random(-1000, 1000)) / 1000.0f * 0.05f;  // +/- 0.05 g
}

Sample sensor_read() {
  const float t = (float)n++ / (float)SAMPLE_RATE_HZ;
  Sample s;
  s.x = 0.5f * sinf(2.0f * PI * 50.0f * t) + noise();
  s.y = 0.2f * sinf(2.0f * PI * 120.0f * t) + noise();
  s.z = 1.0f + noise();
  return s;
}
uint32_t sensor_error_count() { return 0; }
#endif  // !SENSOR_MPU6050