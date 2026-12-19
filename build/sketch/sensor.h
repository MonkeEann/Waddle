#line 1 "/Users/monke_eann/Documents/Arduino/VibeCodingChallenge/sensor.h"
/*
* File for LIS3DSH Accelerometer and corresponding functions
* Definitions in sensor.cpp
*/
#pragma once

#include <Arduino.h>

// LIS3DSH registers
#define WHO_AM_I  0x0F
#define CTRL_REG4 0x20
#define CTRL_REG5 0x24
#define CTRL_REG6 0x25
#define OUT_X_L   0x28

bool writeRegister(uint8_t reg, uint8_t value);
bool readRegister(uint8_t reg, uint8_t &value);
bool findSensor();
bool initializeSensor();
bool readAcceleration(float &x, float &y, float &z);