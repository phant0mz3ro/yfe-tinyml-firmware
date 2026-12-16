#pragma once
// Sensor interface. The rest of the firmware only talks to these two functions,
// so the fake source, the MPU6050 stand-in and the ADXL345 driver are swappable.

struct Sample {
  float x;  // g
  float y;  // g
  float z;  // g
};

bool   sensor_init();
Sample sensor_read();

uint32_t sensor_error_count();  // failed reads since boot (0 for the fake sensor)