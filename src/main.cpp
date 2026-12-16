// YFE Embedded - TinyML vibration sensor, WP2 firmware (skeleton)
// Core 1: sampling task at SAMPLE_RATE_HZ -> ring buffer
// Core 0: processing task, wakes each time a new window is ready
#include <Arduino.h>
#include "config.h"
#include "sensor.h"
#include "ring_buffer.h"

static RingBuffer<WINDOW_SIZE> ring;
static portMUX_TYPE ringMux = portMUX_INITIALIZER_UNLOCKED;
static TaskHandle_t processTaskHandle = nullptr;

// Timing stats written by the sampling task, read by the processing task.
static volatile int32_t dtMinUs = INT32_MAX;
static volatile int32_t dtMaxUs = 0;

static void samplingTask(void*) {
  const TickType_t period = pdMS_TO_TICKS(1000 / SAMPLE_RATE_HZ);
  TickType_t lastWake = xTaskGetTickCount();
  int64_t prevUs = 0;
  uint32_t count = 0;

  for (;;) {
    vTaskDelayUntil(&lastWake, period);

    int64_t nowUs = esp_timer_get_time();
    if (prevUs != 0) {
      int32_t dt = (int32_t)(nowUs - prevUs);
      if (dt < dtMinUs) dtMinUs = dt;
      if (dt > dtMaxUs) dtMaxUs = dt;
    }
    prevUs = nowUs;

    Sample s = sensor_read();

    taskENTER_CRITICAL(&ringMux);
    ring.push(s);
    taskEXIT_CRITICAL(&ringMux);

    count++;
    if (count >= WINDOW_SIZE && (count % WINDOW_STRIDE) == 0) {
      xTaskNotifyGive(processTaskHandle);
    }
  }
}

static Sample window[WINDOW_SIZE];

static void processTask(void*) {
  uint32_t seq = 0;
  for (;;) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

    taskENTER_CRITICAL(&ringMux);
    ring.copy_ordered(window);
    taskEXIT_CRITICAL(&ringMux);

    // Placeholder processing: RMS of X. Edge Impulse inference goes here later.
    // Placeholder processing: RMS of X with the DC offset (gravity/tilt) removed.
    float mean = 0;
    for (int i = 0; i < WINDOW_SIZE; i++) mean += window[i].x;
    mean /= WINDOW_SIZE;
    float acc = 0;
    for (int i = 0; i < WINDOW_SIZE; i++) {
      float d = window[i].x - mean;
      acc += d * d;
    }
    float rms = sqrtf(acc / WINDOW_SIZE);

    Serial.printf("window ready #%lu  rmsX=%.4f g (DC removed)  dt[min,max]=[%ld,%ld] us  i2cErr=%lu\n",
                  (unsigned long)seq++, rms, (long)dtMinUs, (long)dtMaxUs,
                  (unsigned long)sensor_error_count());
    dtMinUs = INT32_MAX;
    dtMaxUs = 0;
  }
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(500);
  Serial.println("YFE WP2 firmware starting");

  if (!sensor_init()) {
    Serial.println("sensor_init failed");
    while (true) delay(1000);
  }

  xTaskCreatePinnedToCore(processTask, "process", 4096, nullptr, 1,
                          &processTaskHandle, 0);
  xTaskCreatePinnedToCore(samplingTask, "sampling", 4096, nullptr,
                          configMAX_PRIORITIES - 2, nullptr, 1);
}

void loop() {
  vTaskDelete(nullptr);  // all work happens in the tasks
}
