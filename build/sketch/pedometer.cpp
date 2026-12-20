#line 1 "/Users/monke_eann/Documents/Arduino/VibeCodingChallenge/pedometer.cpp"
#include "pedometer.h"
#include "sensor.h"
#include "config.h"
#include "bluetooth.h"

#include <math.h>

std::atomic<uint32_t> stepCount{0};
bool stepReady = true;
unsigned long lastStepTime = 0;

static bool baselineInit = false;
static float baseline = 9.80665f;
static float smoothed = 9.80665f;
static float movement = 0;
static unsigned long lastSampleTime = 0;

void trackSteps(unsigned long now){
    if (now - lastSampleTime >= SAMPLE_INTERVAL) {
    lastSampleTime = now;

    float x, y, z;
    if (!readAcceleration(x, y, z)) {
        Serial.println("Accelerometer read error");
        return;
    }

    float magnitude = sqrt(x * x + y * y + z * z);
    if (!baselineInit) {
        baseline = smoothed = magnitude;
        baselineInit = true;
    }

    smoothed = 0.5f * smoothed + 0.5f * magnitude;
    baseline = 0.98f * baseline + 0.02f * smoothed;
    movement = fabs(smoothed - baseline);

    if (movement > THRESHOLD && stepReady && now - lastStepTime >= STEP_COOLDOWN) {
        stepCount++;
        lastStepTime = now;
        stepReady = false;
        Serial.print("STEP! Total: ");
        Serial.println(stepCount);

        sendStepData();
    }
    if (movement < RESET_THRESHOLD) stepReady = true;

    sendMovementData();
    Serial.println(movement);  // uncomment for Serial Plotter tuning
    }
}
void resetSteps(unsigned long now){
    stepCount = 0;
    stepReady = false;
    lastStepTime = now;
}

float getMovement(){
    return movement;
}