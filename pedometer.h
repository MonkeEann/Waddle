#pragma once

#include <Arduino.h>
#include <atomic>

extern std::atomic<uint32_t> stepCount;
extern unsigned long lastStepTime;

float getMovement();
void trackSteps(unsigned long now);
void resetSteps(unsigned long now);
void loadTuning();
void requestTuning(uint16_t floor100, uint16_t cooldown);
void motionPacket(uint8_t *data);
