#pragma once
// Fishlake RAK4631 pump signal processing. No Arduino dependencies: host-testable.
// ADC expects an ADS1115 single-ended 16-bit code from SEN0211 conditioned DC output.
// "Startup peak" is the largest *observed conditioned value*, NOT true motor inrush.
#include "FishlakePumpProtocol.h"
#include <stdint.h>
#include <stddef.h>

namespace flpump {
struct Calibration {
    uint32_t zero = 0;              // ADC counts measured with motor OFF
    uint32_t milli_per_count_x1000 = 0; // (mA / ADC count) * 1000; zero = NOT CALIBRATED
    uint32_t on_ma = 1500;
    uint32_t off_ma = 650;
    uint32_t fault_ma = 0;          // optional overcurrent indication, zero disables
    bool valid() const {
        return zero <= 32000 && milli_per_count_x1000 <= 5000000UL &&
               off_ma >= 50 && on_ma > off_ma && on_ma <= 1000000UL &&
               (fault_ma == 0 || (fault_ma > on_ma && fault_ma <= 1000000UL));
    }
};

class Channel {
public:
    Calibration calibration;
    uint8_t running = 0;           // 0 unknown, 1 off, 2 on
    uint8_t fault = 0;             // 0 unknown, 1 none, 2 over-current
    uint8_t quality = 2;           // bit 0 clipping; bit 1 uncalibrated
    uint32_t lastRaw = NA, current = NA, lastSeen = 0, gaps = 0;
    // Last confirmed ON/OFF evidence. Never treat an ADC outage as an OFF edge.
    uint8_t lastConfirmed = 0;
    uint64_t totalRuntimeMs = 0;
    uint32_t totalStarts = 0;
    bool haveSample = false;
    uint32_t starts = 0, cycles = 0, lastCycle = NA, cycleMax = 0, startupPeak = NA, startupDuration = NA;
    uint64_t sumRun = 0, sumCycles = 0;
    uint32_t runCount = 0, runMin = NA, runMax = 0, runSampleMs = 0;

    void configure(const Calibration &c) {
        calibration = c; running = 0; lastConfirmed = 0; fault = 0; quality = 2;
        candidate = 0; cycleStart = 0; startupSince = NA;
        haveSample = false; current = NA;
    }
    void sample(uint32_t now, int16_t code) {
        if (code < 0) { invalidate(); return; }
        const uint32_t raw = uint16_t(code);
        const uint32_t elapsed = haveSample ? uint32_t(now - lastSeen) : 0;
        if (haveSample && elapsed > 100) {
            ++gaps; candidate = 0; cycleStart = 0; startupSince = NA;
            // A missed sample proves neither that the motor stopped nor that it restarted.
            // Publish UNKNOWN for long gaps, but retain lastConfirmed across outages.
            if (elapsed > 500) running = 0;
        }
        haveSample = true; lastSeen = now; lastRaw = raw;
        if (raw >= 22400) quality |= 1; // possible SEN0211 output limit near 2.8 V @ ADS +/-4.096 V
        if (!calibration.milli_per_count_x1000) {
            current = NA; running = fault = 0; quality |= 2; candidate = 0; return;
        }
        quality &= uint8_t(~2u);
        uint32_t diff = raw >= calibration.zero ? raw - calibration.zero : calibration.zero - raw;
        uint64_t computed = (uint64_t(diff) * calibration.milli_per_count_x1000 + 500) / 1000;
        if (computed > 1000000UL) { computed = 1000000UL; quality |= 1; }
        current = uint32_t(computed);
        fault = calibration.fault_ma && current >= calibration.fault_ma ? 2 : 1;
        if (running == 2 && elapsed && elapsed <= 100) {
            totalRuntimeMs += elapsed;
            runSampleMs += elapsed;
        }
        // Hysteretic, evidence-based transitions. A scheduler stall is never an OFF observation.
        uint8_t target = 0;
        if (current >= calibration.on_ma) target = 2;
        else if (current <= calibration.off_ma) target = 1;
        if (target != 0 && target != running) {
            if (candidate != target) { candidate = target; candidateSince = now; }
            const uint32_t hold = target == 2 ? 200UL : 500UL;
            if (uint32_t(now - candidateSince) >= hold) {
                const uint8_t previous = lastConfirmed;
                running = lastConfirmed = target; candidate = 0;
                if (target == 2) {
                    // Initial ON after boot or recovery from UNKNOWN is not a proven start.
                    // Only a measured, confirmed OFF followed by ON is a motor start.
                    if (previous == 1) {
                        ++starts; ++totalStarts; cycleStart = now;
                        startupSince = now; startupLocalPeak = current;
                    } else {
                        cycleStart = 0; startupSince = NA;
                    }
                } else if (previous == 2 && cycleStart) {
                    const uint32_t duration = now - cycleStart;
                    if (duration && duration <= 86400000UL) {
                        ++cycles; lastCycle = duration;
                        sumCycles += duration;
                        if (duration > cycleMax) cycleMax = duration;
                    }
                    cycleStart = 0;
                }
            }
        } else candidate = 0;
        if (running == 2) {
            sumRun += current; ++runCount;
            if (current < runMin) runMin = current;
            if (current > runMax) runMax = current;
            if (startupSince != NA) {
                const uint32_t since = now - startupSince;
                if (since <= 1500UL && current > startupLocalPeak) startupLocalPeak = current;
                if (since >= 1500UL) {
                    if (startupPeak == NA || startupLocalPeak > startupPeak) startupPeak = startupLocalPeak;
                    startupDuration = 1500UL; startupSince = NA;
                }
            }
        }
    }
    void invalidate() {
        running = fault = 0; candidate = 0; cycleStart = 0; startupSince = NA;
        current = NA; ++gaps; // lastConfirmed remains unchanged: no false OFF edge
    }
    void stale(uint32_t now) {
        if (!haveSample || uint32_t(now - lastSeen) > 500) {
            running = fault = 0; current = NA; candidate = 0;
            cycleStart = 0; startupSince = NA; // do not count unobserved time
        }
    }
    Pump summary(uint32_t now) {
        stale(now);
        Pump p{};
        p.running = running; p.fault = fault;
        p.quality = quality | (calibration.milli_per_count_x1000 ? 0 : 2);
        p.v[CURRENT] = current;
        p.v[RUNTIME] = totalRuntimeMs / 1000 > UINT32_MAX ? UINT32_MAX : uint32_t(totalRuntimeMs / 1000);
        p.v[STARTS] = starts;
        p.v[STARTUP_PEAK] = startupPeak;
        p.v[STARTUP_DURATION] = startupDuration;
        p.v[RUN_AVG] = runCount ? uint32_t(sumRun / runCount) : NA;
        p.v[RUN_MIN] = runCount ? runMin : NA;
        p.v[RUN_MAX] = runCount ? runMax : NA;
        p.v[LAST_CYCLE] = lastCycle;
        p.v[CYCLES] = cycles;
        p.v[CYCLE_AVG] = cycles ? uint32_t(sumCycles / cycles) : NA;
        p.v[CYCLE_MAX] = cycles ? cycleMax : NA;
        p.v[RUN_SAMPLE] = runSampleMs;
        // Report fields in the FLP2 contract are bounded; preserve explicit quality on overflow.
        if (p.v[RUN_SAMPLE] > MAX_INTERVAL_MS) p.v[RUN_SAMPLE] = MAX_INTERVAL_MS;
        return p;
    }
    void resetInterval() {
        starts = cycles = 0; lastCycle = startupPeak = startupDuration = NA;
        cycleMax = runCount = runMax = runSampleMs = 0; sumRun = sumCycles = 0; runMin = NA;
        quality = calibration.milli_per_count_x1000 ? 0 : 2;
    }
private:
    uint8_t candidate = 0;
    uint32_t candidateSince = 0, cycleStart = 0, startupSince = NA, startupLocalPeak = 0;
};

class Monitor {
public:
    Channel channels[2];
    uint32_t boot = 0, sequence = 0, since = 0, intervalMs = 900000UL;
    Report lastCompleted{};
    bool hasCompleted = false;
    static constexpr uint8_t BUFFER = 8;
    Report pending[BUFFER]{};
    uint8_t head = 0, count = 0;
    uint32_t discarded = 0;

    void begin(uint32_t now, uint32_t bootId) {
        since = now; boot = bootId ? bootId : 1;
        sequence = 0; head = count = 0; hasCompleted = false; discarded = 0;
        for (auto &c : channels) c.resetInterval();
    }
    bool setIntervalMinutes(uint32_t minutes) {
        if (minutes != 5 && minutes != 10 && minutes != 15 && minutes != 30 && minutes != 60) return false;
        intervalMs = minutes * 60000UL; return true;
    }
    void sample(unsigned index, uint32_t now, int16_t code) {
        if (index < 2) channels[index].sample(now, code);
    }
    void noSample(unsigned index) { if (index < 2) channels[index].invalidate(); }
    bool closeDue(uint32_t now) {
        if (!boot || uint32_t(now - since) < intervalMs) return false;
        return closeInterval(now);
    }
    // Explicit operator request: close a NEW interval (not a replay), bounded to
    // at least five seconds of observations to prevent empty/spam records.
    bool closeNow(uint32_t now) {
        if (!boot || uint32_t(now - since) < 5000UL) return false;
        return closeInterval(now);
    }
    bool closeInterval(uint32_t now) {
        // Reject truly overlong intervals; allow bounded scheduler jitter at the hourly boundary.
        const uint32_t span = now - since;
        if (span > MAX_INTERVAL_MS) { since = now; for (auto &c : channels) c.resetInterval(); return false; }
        Report r{}; r.boot = boot; r.seq = ++sequence; r.start = since; r.end = now; r.age = 0; r.reason = 0;
        for (unsigned i = 0; i < 2; ++i) {
            r.pumps[i] = channels[i].summary(now);
            channels[i].resetInterval();
            // Source data must never be coerced to fabricated amperage.
        }
        since = now;
        if (!valid(r)) return false;
        lastCompleted = r; hasCompleted = true;
        if (count == BUFFER) { head = uint8_t((head + 1) % BUFFER); --count; ++discarded; }
        pending[(head + count) % BUFFER] = r; ++count;
        return true;
    }
    bool next(uint32_t now, Report &out) const {
        if (!count) return false;
        out = pending[head]; out.age = uint32_t(now - out.end); out.reason = 0;
        return true;
    }
    void sent() { if (count) { head = uint8_t((head + 1) % BUFFER); --count; } }
    bool replay(uint32_t now, Report &out) const {
        if (!hasCompleted) return false;
        out = lastCompleted; out.age = uint32_t(now - out.end); out.reason = 1;
        return true;
    }
};
} // namespace flpump
