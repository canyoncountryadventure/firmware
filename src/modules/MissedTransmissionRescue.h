#pragma once
#include "AutoFallbackPolicy.h"
#include <cstddef>
#include <cstdint>

namespace cca_auto_fallback {
class MissedTransmissionRescue {
public:
    bool observe(uint32_t now, const Policy &policy) {
        bool added = false;
        for (std::size_t i = 0; i < policy.watches.size(); ++i) {
            const uint16_t bit = static_cast<uint16_t>(1U << i);
            if (!policy.due(i, now)) {
                pending &= static_cast<uint16_t>(~bit);
            } else if (!(pending & bit)) {
                pending |= bit;
                added = true;
            }
        }
        return added;
    }

    int takeNext(const Policy &policy, uint32_t now) {
        for (std::size_t offset = 0; offset < policy.watches.size(); ++offset) {
            const std::size_t i = (next + offset) % policy.watches.size();
            const uint16_t bit = static_cast<uint16_t>(1U << i);
            if (!(pending & bit)) continue;
            pending &= static_cast<uint16_t>(~bit);
            if (!policy.due(i, now)) continue;
            next = (i + 1) % policy.watches.size();
            return static_cast<int>(i);
        }
        return -1;
    }

    void cancel(uint32_t node, Kind kind, const Policy &policy) {
        for (std::size_t i = 0; i < policy.watches.size(); ++i) {
            if (policy.watches[i].node == node && policy.watches[i].kind == kind)
                pending &= static_cast<uint16_t>(~(1U << i));
        }
    }

    void cancelNode(uint32_t node, const Policy &policy) {
        for (std::size_t i = 0; i < policy.watches.size(); ++i) {
            if (policy.watches[i].node == node)
                pending &= static_cast<uint16_t>(~(1U << i));
        }
    }

    void clearPending() { pending = 0; }
    uint16_t pendingMask() const { return pending; }

private:
    std::size_t next = 0;
    uint16_t pending = 0;
};
} // namespace cca_auto_fallback
