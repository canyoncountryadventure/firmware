#pragma once
#include "configuration.h"
#if defined(ARCH_NRF52) && defined(RAK_4631) && defined(FISHLAKE_SENTINEL_V1)
#include "SinglePortModule.h"
#include "concurrency/OSThread.h"
#include "FishlakeAlarmInput.h"

class FishlakeSentinelModule final : public SinglePortModule, public concurrency::OSThread {
public:
    FishlakeSentinelModule();
protected:
    int32_t runOnce() override;
    ProcessMessage handleReceived(const meshtastic_MeshPacket &mp) override;
private:
    static constexpr uint8_t PIN = 17;
    fishlake::AlarmInput input;
    bool initialized = false, pending = true, everQueued = false;
    const char *pendingReason = "BOOT";
    uint32_t lastQueued = 0, lastAttempt = 0, sequence = 0, queued = 0;
    uint32_t lastReply = 0;
    bool replied = false;
    bool privateChannel(uint8_t channel);
    bool sendText(uint32_t dest, uint8_t channel, const char *text);
    bool report(uint32_t dest, uint8_t channel, const char *reason);
};
#endif
