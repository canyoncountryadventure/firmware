#pragma once
#include <cstdint>

// Unsigned elapsed-time arithmetic is safe across millis() rollover.
// Attempts are throttled independently from successful delivery.
struct CcaV14HealthPolicy {
    static constexpr uint32_t HEARTBEAT_MS = 900000UL;
    static constexpr uint32_t FULL_MS = 3600000UL;
    static constexpr uint32_t RETRY_MS = 60000UL;
    uint32_t lastAttempt = 0, lastSuccess = 0, lastFull = 0, acknowledgedFailure = 0;
    bool attempted = false, succeeded = false, fullSent = false, retry = false;
    bool fullDue(uint32_t now, uint32_t failure, bool verbose, bool requested) const {
        return !fullSent || verbose || requested || failure != acknowledgedFailure ||
               uint32_t(now - lastFull) >= FULL_MS;
    }
    bool due(uint32_t now, uint32_t failure, bool requested, bool verbose = false) const {
        if (!attempted) return true;
        if (uint32_t(now - lastAttempt) < RETRY_MS) return false;
        return retry || !succeeded || requested || failure != acknowledgedFailure ||
               uint32_t(now - lastSuccess) >= (verbose ? 300000UL : HEARTBEAT_MS);
    }
    void begin(uint32_t now) { attempted = true; lastAttempt = now; }
    void finish(uint32_t now, bool ok, bool full, uint32_t failure) {
        retry = !ok;
        if (!ok) return;
        succeeded = true; lastSuccess = now;
        if (full) { fullSent = true; lastFull = now; acknowledgedFailure = failure; }
    }
};
