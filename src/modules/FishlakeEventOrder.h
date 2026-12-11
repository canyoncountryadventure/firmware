#pragma once
#include "FishlakeAlarmProtocol.h"

namespace fishlake {
inline bool counterAfter(uint32_t value, uint32_t previous)
{
    const uint32_t delta = value - previous;
    return delta != 0 && delta < 0x80000000UL;
}

inline bool newerEvent(const Alarm &incoming, const Alarm &current)
{
    // BOOT can reset both counters; sequence alone cannot order queued events versus fresh DM reads.
    if (incoming.reason == REASON_BOOT && incoming.seq < current.seq && incoming.up_ms < current.up_ms)
        return true;
    if (incoming.up_ms != current.up_ms)
        return counterAfter(incoming.up_ms, current.up_ms);
    return counterAfter(incoming.seq, current.seq);
}
} // namespace fishlake
