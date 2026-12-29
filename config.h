#pragma once
#include "Arduino.h"
#include <math.h>
#include <atomic>

#define SDA_PIN 5
#define SCL_PIN 4


// Timing Config
const unsigned long SAMPLE_INTERVAL  = 20;   // 50 Hz
const unsigned long DISPLAY_INTERVAL = 250;
