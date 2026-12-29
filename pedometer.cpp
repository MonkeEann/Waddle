#include "pedometer.h"
#include "sensor.h"
#include "config.h"
#include "bluetooth.h"
#include "StepDetector.h"
#include <Preferences.h>
#include <string.h>

std::atomic<uint32_t> stepCount{0};
unsigned long lastStepTime = 0;
static StepDetector detector;
static std::atomic<uint32_t> tuning{0};
static Preferences settings;
static bool storage = false;
static uint8_t saveStatus = 0;

void requestTuning(uint16_t floor100, uint16_t cooldown) {
    if (floor100 >= 40 && floor100 <= 250 && cooldown >= 250 && cooldown <= 600)
        tuning = (uint32_t(cooldown) << 16) | floor100;
}

void loadTuning() {
    storage = settings.begin("waddle", false);
    if (!storage) { saveStatus = 128; return; }
    uint32_t saved = settings.getUInt("tuningV2", 0);
    requestTuning(saved & 65535, saved >> 16);
}

static void clearRhythm() {
    uint16_t floor100 = detector.floor100, cooldown = detector.cooldown;
    detector = StepDetector();
    detector.floor100 = floor100;
    detector.cooldown = cooldown;
}

void trackSteps(unsigned long now) {
    static unsigned long sampled = 0;
    if (now - sampled < SAMPLE_INTERVAL) return;
    sampled = now;
    uint32_t value = tuning.exchange(0);
    if (value) {
        clearRhythm();
        detector.floor100 = value & 65535;
        detector.cooldown = value >> 16;
        saveStatus = storage && settings.putUInt("tuningV2", value) == 4 ? 0 : 128;
    }
    float x, y, z;
    if (!readAcceleration(x, y, z)) return;
    uint8_t steps = detector.sample(now, sqrtf(x*x + y*y + z*z));
    if (steps) {
        stepCount += steps;
        lastStepTime = now;
        sendStepData();
    }
    if (deviceConnected) sendMovementData();
}

void resetSteps(unsigned long now) {
    stepCount = 0;
    lastStepTime = now;
    clearRhythm();
}

float getMovement() { return fabsf(detector.filtered); }

// Little endian, 20 bytes to fit the default BLE notification payload.
void motionPacket(uint8_t *data) {
    float signals[] = {getMovement(), detector.raw, detector.filtered};
    uint16_t params[] = {uint16_t(detector.threshold * 100 + .5f),
                        detector.floor100, detector.cooldown};
    memcpy(data, signals, 12);
    memcpy(data + 12, params, 6);
    data[18] = detector.state == 3 ? 60000 / detector.period : 0;
    data[19] = detector.state | detector.events | saveStatus;
}
