#include "src/modules/AutoFallbackPolicy.h"
#include "src/modules/MissedTransmissionRescue.h"
#include <cassert>
#include <cstdint>
#include <cstdio>

using namespace cca_auto_fallback;
constexpr uint32_t PACK = 1949224949UL;
constexpr uint32_t MILL = 1222051909UL;
constexpr uint32_t RETIRED_MILL = 1252758033UL;
constexpr uint32_t MIN = 60000UL;

int main() {
    for (const uint16_t minutes : {15, 30, 45, 60, 360, 720, 1440}) {
        Policy p;
        MissedTransmissionRescue rescue;
        p.setOnlyNode(PACK); p.pausedMask |= (1U<<15);
        assert(p.setNodeIntervalMinutes(PACK, minutes));
        const uint32_t interval = uint32_t(minutes) * MIN;
        const uint32_t seen = 17 * MIN + 23000;
        p.armNode(PACK, seen);
        assert(!rescue.observe(seen + interval - 1, p));
        assert(rescue.observe(seen + interval, p));
        assert(rescue.pendingMask() == 3);
        assert(rescue.takeNext(p, seen + interval) == 0);
        p.attemptedAt(0, seen + interval);
        assert(rescue.takeNext(p, seen + interval) == 1);
        p.attemptedAt(1, seen + interval);
        assert(!rescue.observe(seen + interval + 1, p));
        assert(!rescue.observe(seen + 2 * interval - 1, p));
        assert(rescue.observe(seen + 2 * interval, p));
    }

    Policy p;
    MissedTransmissionRescue rescue;
    p.setOnlyNode(PACK); p.pausedMask |= (1U<<15);
    p.armNode(PACK, 0);
    // Delayed dispatch never loses the following cycle to an hour boundary.
    const uint32_t late = 60 * MIN + 20000;
    assert(rescue.observe(late, p));
    assert(rescue.takeNext(p, late) == 0);
    p.attemptedAt(0, late);
    rescue.clearPending();
    assert(!p.due(0, 120 * MIN));
    assert(rescue.observe(late + 60 * MIN, p));
    assert(rescue.takeNext(p, late + 60 * MIN) == 1);
    p.attemptedAt(1, late + 60 * MIN);
    assert(rescue.takeNext(p, late + 60 * MIN) == 0);

    // Recovery of one sensor leaves its companion's deadline intact.
    p.armNode(PACK, 1000);
    assert(rescue.observe(1000 + 60 * MIN, p));
    assert(p.receivedAuto(PACK, Kind::Water, 1000 + 60 * MIN));
    rescue.cancel(PACK, Kind::Water, p);
    assert(rescue.pendingMask() == 2);
    assert(rescue.takeNext(p, 1000 + 60 * MIN) == 1);
    rescue.clearPending();

    // Recovered or disabled streams are rechecked when dispatch is delayed.
    p.armNode(PACK, 5000);
    assert(rescue.observe(5000 + 60 * MIN, p));
    p.receivedAuto(PACK, Kind::Water, 5000 + 60 * MIN);
    p.receivedAuto(PACK, Kind::Mx2001, 5000 + 60 * MIN);
    assert(rescue.takeNext(p, 5000 + 60 * MIN) == -1);
    p.armNode(PACK, 5000);
    rescue.observe(5000 + 60 * MIN, p);
    p.pauseAll();
    assert(rescue.takeNext(p, 5000 + 60 * MIN) == -1);

    // Cold boot and enabling use one saved interval, including short intervals.
    p.setOnlyNode(MILL);
    p.setNodeIntervalMinutes(MILL, 15);
    p.armNode(MILL, 0);
    assert(!p.due(3, 15 * MIN - 1));
    assert(p.due(3, 15 * MIN));
    assert(!p.receivedAuto(MILL, Kind::Temperature, 14 * MIN));
    assert(p.due(3, 15 * MIN));

    // Unsigned deadlines survive millis rollover, including rescue cooldown.
    const uint32_t beforeWrap = UINT32_MAX - 5 * MIN;
    p.armNode(MILL, beforeWrap);
    assert(!p.due(3, uint32_t(beforeWrap + 15 * MIN - 1)));
    const uint32_t afterWrap = beforeWrap + 15 * MIN;
    assert(p.due(3, afterWrap));
    p.attemptedAt(3, afterWrap);
    assert(!p.due(3, afterWrap + 15 * MIN - 1));
    assert(p.due(3, afterWrap + 15 * MIN));
    puts("PASS: saved-interval missed TX, delayed cycles, per-sensor recovery, OFF and rollover");

    Policy separate;
    assert(!separate.isKnownNode(RETIRED_MILL));
    separate.enabled=true;
    assert(separate.setNodeEnabled(MILL,true));
    assert(separate.setNodeEnabled(1683604927UL,true));
    assert(separate.setNodeIntervalMinutes(MILL,30));
    assert(separate.setNodeIntervalMinutes(1683604927UL,60));
    assert(separate.watches[3].node==MILL&&separate.watches[11].node==1683604927UL);
    assert(separate.due(3,30*MIN)&&!separate.due(11,30*MIN));
    assert(separate.due(11,60*MIN));
    // Replacement Mill Creek has two independent 60-minute rescue deadlines.
    separate.setNodeIntervalMinutes(MILL,60);
    separate.armNode(MILL,1000);
    assert(separate.watches[12].node==MILL&&separate.watches[12].kind==Kind::Mx2501);
    assert(separate.due(3,1000+60*MIN)&&separate.due(12,1000+60*MIN));
    assert(separate.receivedAuto(MILL,Kind::Mx2001,1000+60*MIN));
    assert(!separate.due(3,1000+60*MIN)&&separate.due(12,1000+60*MIN));
    assert(separate.receivedAuto(MILL,Kind::Mx2501,1000+60*MIN));
    assert(!separate.due(12,1000+60*MIN));
    assert(separate.watches[13].node==1439303287UL&&separate.watches[13].kind==Kind::Water);
    assert(!separate.isEnabled(13));
}
