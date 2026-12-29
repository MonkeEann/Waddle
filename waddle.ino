#include <Arduino.h>
#include <Wire.h>

#include "config.h"
#include "sensor.h"
#include "display.h"
#include "bluetooth.h"
#include "pedometer.h"

void setup() {
  Serial.begin(115200);
  delay(500);
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(400000);

  if (!initDisplay()) {
    Serial.println("OLED initialization failed");
    while (true) delay(1000);
  }
  if (!findSensor()) {
    showError("SENSOR NOT FOUND");
    while (true) delay(1000);
  } 
  if (!initializeSensor()) {
    showError("SENSOR INIT ERROR");
    while (true) delay(1000);
  }
  Serial.println("Sensor ready");
  updateDisplay();

  loadTuning();
  setupBLE();
}

void loop() {
  unsigned long now = millis();

  if (resetRequested.exchange(false)) {
  
    resetSteps(now);
    sendStepData();
    updateDisplay();

    Serial.println("Steps Reset!");
  }

  trackSteps(now);

  if (now - lastDisplayTime >= DISPLAY_INTERVAL) {
    lastDisplayTime = now;
    updateDisplay();
  }
}