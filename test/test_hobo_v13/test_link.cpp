#include "src/modules/Telemetry/HOBOMX2001MX2201MX2203/HoboLink.h"
#include "src/modules/Telemetry/HOBOMX2001MX2201MX2203/HoboDualSchedule.h"
#include <cassert>
#include <cstdio>

using namespace hobo_v13;

static Event event(Event::Kind kind, uint32_t epoch, uint16_t first = 0, uint16_t last = 0)
{
    Event e;
    e.kind = kind;
    e.handle = 0;
    e.epoch = epoch;
    e.first = first;
    e.last = last;
    return e;
}

int main()
{
    Link link;
    Inbox<Event, 4> q;
    Event data;
    for (unsigned round = 0; round < 10000; ++round) {
        assert(q.push(event(Event::Open, round + 1)));
        assert(q.push(event(Event::Service, round + 1, 1, 20)));
        assert(q.push(event(Event::Characteristic, round + 1, 6)));
        assert(!q.push(event(Event::Close, round + 1)));
        assert(q.pop(data));
        link.open(data, 0xffffff00);
        assert(!link.due(0x10) && link.due(0x100));
        assert(!link.owns(event(Event::Close, round)));
        link.phase = Phase::Service;
        link.pending = true;
        assert(q.pop(data) && link.accept(data));
        link.pending = true;
        assert(link.accept(event(Event::Characteristic, round + 1, 0, 4)));
        link.pending = true;
        assert(q.pop(data) && link.accept(data));
        assert(!q.pop(data));
        link.pending = true;
        assert(link.accept(event(Event::Descriptor, round + 1, 7)));
        link.pending = true;
        assert(!link.accept(event(Event::Subscribed, round, 7)) && link.pending);
        assert(link.accept(event(Event::Subscribed, round + 1, 7)));
        assert(link.phase == Phase::Ready && !link.expired(90000));
        link.close(100);
        link.close(6000);
        assert(!link.expired(12099) && link.expired(12100));
    }
    link.open(event(Event::Open, 1), 0xfffffff0);
    assert(!link.expired(14983) && link.expired(14984));
    link.phase = Phase::Service;
    link.pending = true;
    assert(link.accept(event(Event::Service, 1, 2, 15)));
    link.pending = true;
    assert(!link.accept(event(Event::Characteristic, 1, 0, 2)));
    TxGuard guard;
    assert(!guard.stuck(true, 0xfffffff0, 0));
    assert(!guard.stuck(true, 0xfffffff0, 59983));
    assert(guard.stuck(true, 0xfffffff0, 59984));
    assert(!guard.stuck(false, 0xfffffff0, 60100));
    assert(!guard.stuck(true, 60200, 60201));
    hobo_dual::Slot slots[2];
    for (uint32_t seconds = 0; seconds <= 72 * 3600; seconds += 30) {
        for (unsigned i = 0; i < 2; ++i) {
            auto &s = slots[i];
            const auto pointer = seconds / 3600 + i;
            const uint32_t now = 0xffff0000u + seconds * 1000 + i * 5000;
            assert(hobo_dual::due(s, now));
            s.observe(pointer, 3600, now);
            if (pointer != s.pointer && seconds != 3600)
                s.sent(pointer, now);
            if (seconds == 3600)
                assert(s.pointer == i);
        }
    }
    assert(slots[0].count == 72 && slots[1].count == 72);
    puts("PASS: 10000 handovers, stale handles, full queue, missed callbacks, TX watchdog and 72 simulated hourly records per slot");
}
