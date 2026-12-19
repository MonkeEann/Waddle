#line 1 "/Users/monke_eann/Documents/Arduino/VibeCodingChallenge/sensor.cpp"
#include "sensor.h"
#include "config.h"
#include <Wire.h>

static uint8_t sensorAddress = 0x1E;

bool writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(sensorAddress);
    Wire.write(reg);
    Wire.write(value);
    return Wire.endTransmission() == 0;
}

bool readRegister(uint8_t reg, uint8_t &value) {
    Wire.beginTransmission(sensorAddress);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(sensorAddress, (uint8_t)1) != 1) return false;
    value = Wire.read();
    return true;
}

bool findSensor() {
    const uint8_t addresses[] = {0x1E, 0x1D};
    for (int i = 0; i < 2; i++) {
    sensorAddress = addresses[i];
    uint8_t id = 0;
    if (readRegister(WHO_AM_I, id) && id == 0x3F) {
        Serial.print("LIS3DSH found at 0x");
        Serial.println(sensorAddress, HEX);
        return true;
        }
    }
    return false;
}

bool initializeSensor() {
    if (!writeRegister(CTRL_REG4, 0x67)) return false; // 100 Hz, BDU, XYZ on
    if (!writeRegister(CTRL_REG5, 0x00)) return false; // +/-2g
    if (!writeRegister(CTRL_REG6, 0x10)) return false; // address auto-increment
    delay(100);
    return true;
}

bool readAcceleration(float &x, float &y, float &z) {
    Wire.beginTransmission(sensorAddress);
    Wire.write(OUT_X_L);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(sensorAddress, (uint8_t)6) != 6) return false;

    uint8_t xl = Wire.read(), xh = Wire.read();
    uint8_t yl = Wire.read(), yh = Wire.read();
    uint8_t zl = Wire.read(), zh = Wire.read();

    int16_t rawX = (int16_t)((xh << 8) | xl);
    int16_t rawY = (int16_t)((yh << 8) | yl);
    int16_t rawZ = (int16_t)((zh << 8) | zl);

    // +/-2g: 0.06 mg per digit -> m/s^2 
    const float scale = 0.00006f * 9.80665f;
    x = rawX * scale;
    y = rawY * scale;
    z = rawZ * scale;
    return true;
}