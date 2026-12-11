#pragma once
#include "configuration.h"
#if defined(ARCH_NRF52) && (defined(SEEED_XIAO_NRF52840_KIT) || defined(RAK_4631)) && defined(FISHLAKE_SENTINEL_V1)
#include "SinglePortModule.h"
#include "concurrency/OSThread.h"
#include "FishlakeAlarmInput.h"
#include "FishlakeAnalogInput.h"
#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
#include "FishlakePumpMonitor.h"
#endif

class FishlakeSentinelModule final : public SinglePortModule, public concurrency::OSThread {
public:
    FishlakeSentinelModule();
protected:
    int32_t runOnce() override;
    ProcessMessage handleReceived(const meshtastic_MeshPacket &mp) override;
private:
#if defined(RAK_4631)
    static constexpr uint8_t PIN = 31; // RAK19007 AIN1 / P0.31
#else
    static constexpr uint8_t PIN = D0;
#endif
    fishlake::AnalogQualifier input;
    fishlake::AnalogAlarm voltage;
    bool initialized = false, everQueued = false, resolvedOnce = false;
#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
    flpump::Monitor pumps;
    bool adcPending = false, adcReady = false;
    uint8_t adcChannel = 0;
    uint32_t adcStarted = 0, adcRetryAt = 0, adcFailures = 0, adcReads = 0;
    uint32_t lastPumpSendAttempt = 0, lastPumpSave = 0;
    void pumpTick(uint32_t now);
    bool sendPump(uint32_t now, bool replay);
    bool pumpCommand(const meshtastic_MeshPacket &mp, const char *cmd, uint32_t now);
#endif
    struct Event { fishlake::AlarmInput::State state; bool rawActive; const char *reason; uint32_t at, changes; };
    static constexpr uint8_t CAPACITY = 16;
    Event events[CAPACITY] = {};
    uint8_t head = 0, count = 0;
    uint32_t dropped = 0;
    void enqueue(uint32_t now, const char *reason);
    bool sendEvent(uint32_t dest, uint8_t channel, const Event &event);
    uint32_t lastQueued = 0, lastAttempt = 0, sequence = 0, queued = 0;
    uint32_t lastReply = 0;
    bool replied = false;
    bool sendText(uint32_t dest, uint8_t channel, const char *text);
    bool report(uint32_t dest, uint8_t channel, const char *reason);
};
#endif
