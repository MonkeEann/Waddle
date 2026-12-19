#line 1 "/Users/monke_eann/Documents/Arduino/VibeCodingChallenge/config.h"
#pragma once
#include "Arduino.h"
#include <math.h>
#include <atomic>

#define SDA_PIN 5
#define SCL_PIN 4

// Step Detection Config
const float THRESHOLD       = 1.5f;  // m/s^2 above baseline
const float RESET_THRESHOLD = 0.7f;

// Timing Config
const unsigned long STEP_COOLDOWN    = 300;
const unsigned long SAMPLE_INTERVAL  = 20;   // 50 Hz
const unsigned long DISPLAY_INTERVAL = 250;
