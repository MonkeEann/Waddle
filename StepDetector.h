#pragma once
#include <stdint.h>
#include <math.h>

struct StepDetector {
    uint16_t floor100 = 90, cooldown = 300;
    float raw = 0, filtered = 0, threshold = 0.9f;
    uint8_t state = 0, events = 0; // 0 resting, 1/2 tentative, 3 walking
    uint32_t period = 0;
    enum { REJECT = 4, ACCEPT = 8, BUFFER = 16, DROP_BUFFER = 32 };

    uint8_t sample(uint32_t now, float magnitude) {
        events = 0;
        if (!started || now - previous > 250) {
            if (state && state < 3) events = DROP_BUFFER;
            state = period = 0;
            started = true;
            previous = now;
            baseline = magnitude;
            filtered = valley = peak = envelope = 0;
            rising = false;
        }
        uint32_t dt = now - previous;
        previous = now;
        if (state && now - last > 1200) {
            if (state < 3) events |= DROP_BUFFER;
            state = period = 0;
        }
        raw = magnitude - baseline;
        baseline += dt / (600.f + dt) * raw;
        filtered += dt / (50.f + dt) * (raw - filtered);
        envelope = fmaxf(fabsf(filtered), envelope * 1600.f / (1600.f + dt));
        threshold = fmaxf(floor100 * .01f, fminf(2.4f, envelope * .34f));

        // One positive crest per cycle. Require a dip before rearming.
        if (!rising) {
            valley = fminf(valley, filtered);
            if (filtered < threshold || filtered - valley < threshold) return 0;
            rising = true;
            peak = filtered;
            peakTime = now;
            return 0;
        }
        if (filtered > peak) {
            peak = filtered;
            peakTime = now;
        }
        if (filtered > peak * .45f) return 0;
        rising = false;
        valley = filtered;
        return candidate(peakTime);
    }

private:
    bool started = false, rising = false;
    float baseline = 0, valley = 0, peak = 0, envelope = 0;
    uint32_t previous = 0, last = 0, peakTime = 0;

    uint8_t candidate(uint32_t t) {
        uint32_t gap = t - last;
        if (state && (gap < cooldown || (period && gap < period * 6 / 10))) {
            events |= REJECT;
            return 0;
        }
        if (period && gap > period * 14 / 10) {
            // Retain the last uncredited peak when establishing a new rhythm.
            if (state == 2) {
                events |= REJECT;
                state = 1;
            } else {
                state = 0;
            }
            period = 0;
        }
        last = t;
        if (state == 0) {
            state = 1;
            events |= BUFFER;
            return 0;
        }
        period = period ? (period * 3 + gap) / 4 : gap;
        if (state == 1) {
            state = 2;
            events |= BUFFER;
            return 0;
        }
        uint8_t credit = state == 2 ? 3 : 1;
        state = 3;
        events |= ACCEPT;
        return credit;
    }
};
