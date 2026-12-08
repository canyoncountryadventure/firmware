#pragma once
// Per-sensor missed-transmission watchdog, independent of Wi-Fi and RTC.
// No dynamic allocation, timestamps stored in wrapping uint32_t millis.
#include <array>
#include <cstddef>
#include <cstdint>

namespace cca_auto_fallback {
using std::size_t;

enum class Kind : uint8_t { Water = 0, Mx2001 = 1, Temperature = 2, Mx2501 = 3 };

struct Watch {
    uint32_t node;
    Kind kind;
    uint32_t lastAutoMs = 0;
    uint32_t lastAttemptMs = 0;
    bool attempted = false;
};

class Policy {
public:
    static constexpr uint32_t DEFAULT_INTERVAL_MS = 60UL * 60UL * 1000UL;
    // One stream per independent data source. MX2001 READ contains BOTH
    // water level and temperature, so it has a single combined watchdog.
    static constexpr size_t WATCH_COUNT = 18;
    static constexpr uint8_t FALLBACK_RETRIES = 3;
    static constexpr uint32_t REPLY_TIMEOUT_MS = 30000UL;

    // A bit per stream; station ON/OFF affects all streams of the same node.
    // Compact enough for the existing ESP32 Preferences namespace (18 bits; V21 uses a separate 32-bit persisted mask).
    bool enabled = false;
    uint32_t pausedMask = 0x3FFFFU; // actual boot presets applied once in gateway constructor
    // The saved interval is both the expected AUTO interval and rescue cadence.
    std::array<uint16_t, WATCH_COUNT> intervalOverridesMinutes = {};

    std::array<Watch, WATCH_COUNT> watches = {{
        {1949224949UL, Kind::Water},      // Pack Creek SEN0313 stage
        {1949224949UL, Kind::Mx2001},     // Pack Creek HOBO stage + temp
        {1668198402UL, Kind::Water},      // South Cottonwood replacement DYP-A08; old CC01 retired
        {1252758033UL, Kind::Mx2001},    // Mill Creek replacement; preserve slot 3 preferences
        {2004386937UL, Kind::Mx2001},    // Matheson HOBO stage + temp
        {2425602407UL, Kind::Temperature}, // Cottonwood Relay HOBO temperature
        {3044869407UL, Kind::Temperature}, // Hidden Valley HOBO temperature
        {1577197109UL, Kind::Temperature}, // Fishlake Hightop HOBO temperature
        {647393146UL,  Kind::Mx2001},     // Castle Creek at Castleton (CV3) level + water temp
        {2650172798UL, Kind::Temperature}, // Thousand Lake Mountain temperature
        {4241345683UL, Kind::Temperature}, // Mom's Radio temperature
        {1683604927UL, Kind::Mx2001},     // Castle Valley 1; separate from replacement
        {1252758033UL, Kind::Mx2501},    // Mill Creek pH; independent missed-TX rescue
        {1439303287UL, Kind::Water},      // DYP01 / former Castle Valley 2; opt-in only
        {647393146UL,  Kind::Mx2501},    // CV3 pH independently
        {1949224949UL, Kind::Mx2501},    // Pack Creek pH independently
        {1683604927UL, Kind::Mx2501},    // CV1 pH independently
        {1668198402UL, Kind::Mx2001}     // South Cottonwood level + water temperature, appended for NVS compatibility
    }};

    static constexpr uint32_t ALL_MASK = (1U << WATCH_COUNT) - 1U;

    // Does not alter the field node's own automatic reporting interval.
    static constexpr uint32_t thresholdMs(uint32_t /*node*/) {
        return DEFAULT_INTERVAL_MS;
    }

    static constexpr bool validIntervalMinutes(uint16_t minutes) {
        return minutes == 15 || minutes == 30 || minutes == 45 || minutes == 60 ||
               minutes == 360 || minutes == 720 || minutes == 1440;
    }
    uint16_t intervalMinutes(size_t index) const {
        if (index >= watches.size()) return 0;
        const uint16_t overrideMinutes = intervalOverridesMinutes[index];
        return validIntervalMinutes(overrideMinutes)
            ? overrideMinutes : static_cast<uint16_t>(thresholdMs(watches[index].node) / 60000UL);
    }
    uint16_t nodeIntervalMinutes(uint32_t node) const {
        for (size_t i = 0; i < watches.size(); ++i)
            if (watches[i].node == node) return intervalMinutes(i);
        return 0;
    }
    bool nodeHasIntervalOverride(uint32_t node) const {
        for (size_t i = 0; i < watches.size(); ++i)
            if (watches[i].node == node) return validIntervalMinutes(intervalOverridesMinutes[i]);
        return false;
    }
    bool setNodeIntervalMinutes(uint32_t node, uint16_t minutes) {
        if (minutes != 0 && !validIntervalMinutes(minutes)) return false;
        bool found = false;
        for (size_t i = 0; i < watches.size(); ++i) {
            if (watches[i].node != node) continue;
            intervalOverridesMinutes[i] = minutes;
            found = true;
        }
        return found;
    }
    void setAllIntervalMinutes(uint16_t minutes) {
        // Used only after validating minutes through the DM parser.
        if (minutes != 0 && !validIntervalMinutes(minutes)) return;
        intervalOverridesMinutes.fill(minutes);
    }
    void sanitizeIntervals() {
        for (auto &minutes : intervalOverridesMinutes)
            if (!validIntervalMinutes(minutes)) minutes = 0;
    }

    bool isKnownNode(uint32_t node) const {
        for (const auto &watch : watches)
            if (watch.node == node) return true;
        return false;
    }
    bool isEnabled(size_t index) const {
        return index < watches.size() && enabled &&
            (pausedMask & static_cast<uint32_t>(1U << index)) == 0;
    }
    bool setNodeEnabled(uint32_t node, bool allow) {
        bool found = false;
        for (size_t i = 0; i < watches.size(); ++i) {
            if (watches[i].node != node) continue;
            found = true;
            const uint32_t bit = static_cast<uint32_t>(1U << i);
            if (allow) pausedMask &= static_cast<uint32_t>(~bit);
            else pausedMask |= bit;
        }
        return found;
    }
    bool nodeSettingsMatch(uint32_t node, bool allow, uint16_t minutes) const {
        bool found = false;
        for (size_t i = 0; i < watches.size(); ++i) {
            if (watches[i].node != node) continue;
            found = true;
            const bool unpaused = (pausedMask & (1U << i)) == 0;
            if (unpaused != allow || intervalOverridesMinutes[i] != minutes || (allow && !enabled)) return false;
        }
        return found;
    }
    bool nodeEnabled(uint32_t node) const {
        for (size_t i = 0; i < watches.size(); ++i)
            if (watches[i].node == node && isEnabled(i)) return true;
        return false;
    }
    void setOnlyNode(uint32_t node) {
        pausedMask = ALL_MASK;
        setNodeEnabled(node, true);
        enabled = true;
    }
    void enableAll() { pausedMask = 0; enabled = true; }
    void pauseAll() { pausedMask = ALL_MASK; enabled = false; }

    // Never use device/battery telemetry to reset the sensor watchdog.
    // A successful reply to our fallback DM does NOT reset this timestamp;
    // only a true automatic packet does.
    // Start a fresh missing-auto deadline when the operator enables a station.
    void armNode(uint32_t node, uint32_t now) {
        for (auto &watch : watches) {
            if (watch.node != node) continue;
            watch.lastAutoMs = now;
            watch.lastAttemptMs = 0;
            watch.attempted = false;
        }
    }

    bool receivedAuto(uint32_t node, Kind kind, uint32_t now) {
        bool matched = false;
        for (auto &watch : watches) {
            if (watch.node == node && watch.kind == kind) {
                watch.lastAutoMs = now;
                matched = true;
            }
        }
        return matched;
    }

    bool due(size_t index, uint32_t now) const {
        if (!isEnabled(index)) return false;
        const auto &watch = watches[index];
        const uint32_t repeatMs = static_cast<uint32_t>(intervalMinutes(index)) * 60000UL;
        if (static_cast<uint32_t>(now - watch.lastAutoMs) < repeatMs) return false;
        return !watch.attempted ||
               static_cast<uint32_t>(now - watch.lastAttemptMs) >= repeatMs;
    }

    void attemptedAt(size_t index, uint32_t now) {
        if (index >= watches.size()) return;
        watches[index].lastAttemptMs = now;
        watches[index].attempted = true;
    }
};

} // namespace cca_auto_fallback
