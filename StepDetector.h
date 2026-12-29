#pragma once
#include <stdint.h>
#include <math.h>

struct StepDetector {
    uint16_t floor100 = 75, cooldown = 300;
    float raw = 0, filtered = 0, threshold = 0.75f;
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
        // Keep the cadence across a short turn only after three confirmed peaks.
        const uint32_t timeout = state == 3 ? 2000 : 1200;
        if (state && now - last > timeout) {
            if (state < 3) events |= DROP_BUFFER;
            state = period = 0;
        }
        raw = magnitude - baseline;
        baseline += dt / (600.f + dt) * raw;
        filtered += dt / (50.f + dt) * (raw - filtered);
        envelope = fmaxf(fabsf(filtered), envelope * 1600.f / (1600.f + dt));
        threshold = fmaxf(floor100 * .01f, fminf(2.4f, envelope * (state == 3 ? .28f : .34f)));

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
        const bool walking = state == 3;
        const uint32_t early = period * (walking ? 48 : 60) / 100;
        if (state && (gap < cooldown || gap < early)) {
            events |= REJECT;
            return 0;
        }
        if (walking) {
            // Ignore long pauses for cadence. Credit only the observed crest.
            if (gap <= period * 17 / 10 && gap <= 1200)
                period = (period * 3 + gap) / 4;
            last = t;
            events |= ACCEPT;
            return 1;
        }
        if (state == 2 && gap > period * 14 / 10) {
            // Keep the newer tentative peak and restart the pair.
            events |= REJECT;
            state = 1;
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
        state = 3;
        events |= ACCEPT;
        return 3;
    }
};
