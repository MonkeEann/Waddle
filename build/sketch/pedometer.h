#line 1 "/Users/monke_eann/Documents/Arduino/VibeCodingChallenge/pedometer.h"
#pragma once

#include <Arduino.h>
#include <atomic>

extern std::atomic<uint32_t> stepCount;
extern bool stepReady;
extern unsigned long lastStepTime;

float getMovement();
void trackSteps(unsigned long now);
void resetSteps(unsigned long now);