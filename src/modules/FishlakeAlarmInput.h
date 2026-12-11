#pragma once
#include <stdint.h>

namespace fishlake {
// AC detector may pulse near zero crossing; brief inactive gaps must not clear alarm.
// Sample every 5 ms, require activity spanning 400 ms, clear after 2000 ms
// without an active sample. A stalled sampler is not evidence of a clear state.
class AlarmInput {
public:
    static constexpr uint32_t ASSERT_MS = 400, CLEAR_MS = 2000, GAP_MS = 120, MAX_SAMPLE_GAP_MS = 250;
    enum State : uint8_t { UNKNOWN, NORMAL, ALARM };
    State state = UNKNOWN;
    bool rawActive = false;
    uint32_t transitions = 0;
    uint32_t stateSince = 0;
    bool sample(uint32_t now, bool active) {
        const State old = state;
        rawActive = active;
        if (!started || uint32_t(now - lastSample) > MAX_SAMPLE_GAP_MS) {
            started = true; observedSince = now; lastActive = now;
            burst = false; state = UNKNOWN;
        }
        lastSample = now;
        if (active) {
            if (!burst || uint32_t(now - lastActive) > GAP_MS) {
                burst = true; burstSince = now;
            }
            lastActive = now;
            if (uint32_t(now - burstSince) >= ASSERT_MS) state = ALARM;
        } else {
            if (burst && uint32_t(now - lastActive) > GAP_MS) burst = false;
            if (uint32_t(now - lastActive) >= CLEAR_MS &&
                uint32_t(now - observedSince) >= CLEAR_MS) state = NORMAL;
        }
        if (state != old) { ++transitions; stateSince = now; return true; }
        return false;
    }
    bool invalidate(uint32_t now) {
        const bool changed=state!=UNKNOWN;
        state=UNKNOWN;rawActive=false;started=false;burst=false;
        if(changed){++transitions;stateSince=now;}
        return changed;
    }
    const char *name() const {
        return state == ALARM ? "ALARM" : state == NORMAL ? "NORMAL" : "UNKNOWN";
    }
private:
    bool started = false, burst = false;
    uint32_t observedSince = 0, lastSample = 0, lastActive = 0, burstSince = 0;
};
}
