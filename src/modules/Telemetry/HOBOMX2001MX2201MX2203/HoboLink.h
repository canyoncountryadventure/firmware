#pragma once
#include <atomic>
#include <cstdint>
#include <cstring>

namespace hobo_v13 {
// One producer (SoftDevice event task), one consumer (HOBO worker). Never retain a stack-owned pointer.
template <typename T, unsigned N> class Inbox
{
    T slots[N]{};
    std::atomic<unsigned> head{0}, tail{0};

  public:
    bool push(const T &value)
    {
        const auto index = head.load();
        if ((index + 1) % N == tail.load())
            return false;
        slots[index] = value;
        head.store((index + 1) % N);
        return true;
    }
    bool pop(T &value)
    {
        const auto index = tail.load();
        if (index == head.load())
            return false;
        value = slots[index];
        tail.store((index + 1) % N);
        return true;
    }
};

enum class Phase : uint8_t { Idle, Settle, Service, Characteristic, Descriptor, Subscribe, Ready, Closing };
struct Event {
    enum Kind : uint8_t { Open, Close, Service, Characteristic, Descriptor, Subscribed, Data, Fault };
    Kind kind = Fault;
    uint16_t handle = 0, first = 0, last = 0;
    uint32_t epoch = 0, stamp = 0;
    uint8_t length = 0, bytes[32]{};
};

struct Link {
    Phase phase = Phase::Idle;
    uint16_t handle = 0xffff, value = 0, cccd = 0, cursor = 0, end = 0;
    uint32_t epoch = 0, since = 0, next = 0;
    bool pending = false;

    void open(const Event &e, uint32_t now)
    {
        *this = Link{};
        handle = e.handle;
        epoch = e.epoch;
        phase = Phase::Settle;
        since = now;
        next = now + 500;
    }
    bool owns(const Event &e) const { return phase != Phase::Idle && e.handle == handle && e.epoch == epoch; }
    bool settingUp() const { return phase >= Phase::Settle && phase <= Phase::Subscribe; }
    bool expired(uint32_t now) const
    {
        return (settingUp() && uint32_t(now - since) >= 15000) ||
               (phase == Phase::Closing && uint32_t(now - since) >= 12000);
    }
    void close(uint32_t now)
    {
        if (phase == Phase::Closing || phase == Phase::Idle)
            return;
        phase = Phase::Closing;
        since = next = now;
        pending = false;
    }
    bool due(uint32_t now) const { return !pending && int32_t(now - next) >= 0; }

    // A page without a match may only advance within this service.
    bool accept(const Event &e)
    {
        if (!owns(e) || !pending || !settingUp())
            return false;
        pending = false;
        if (phase == Phase::Service && e.kind == Event::Service && e.first && e.first < e.last) {
            cursor = e.first + 1;
            end = e.last;
            phase = Phase::Characteristic;
            return true;
        }
        if ((phase == Phase::Characteristic && e.kind == Event::Characteristic) ||
            (phase == Phase::Descriptor && e.kind == Event::Descriptor)) {
            if (!e.first) {
                if (e.last < cursor || e.last >= end)
                    return false;
                cursor = e.last + 1;
            } else if (e.first < cursor || e.first > end) {
                return false;
            } else if (phase == Phase::Characteristic) {
                if (e.first == end)
                    return false;
                value = e.first;
                cursor = value + 1;
                phase = Phase::Descriptor;
            } else {
                cccd = e.first;
                phase = Phase::Subscribe;
            }
            return true;
        }
        if (phase == Phase::Subscribe && e.kind == Event::Subscribed && e.first == cccd) {
            phase = Phase::Ready;
            return true;
        }
        return false;
    }
};

struct TxGuard {
    uint32_t start = 0;
    bool armed = false;
    bool stuck(bool busy, uint32_t started, uint32_t now)
    {
        if (!busy || start != started) {
            armed = busy;
            start = started;
            return false;
        }
        if (!armed) {
            armed = true;
            return false;
        }
        return uint32_t(now - started) >= 60000;
    }
};
} // namespace hobo_v13
