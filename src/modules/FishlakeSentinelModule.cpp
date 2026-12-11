#include "configuration.h"
#if defined(ARCH_NRF52) && defined(RAK_4631) && defined(FISHLAKE_SENTINEL_V1)
#include "FishlakeSentinelModule.h"
#include "MeshService.h"
#include "NodeDB.h"
#include "Channels.h"
#include <Arduino.h>
#include <cctype>
#include <cstdio>
#include <cstring>

namespace {
constexpr uint32_t NORMAL_REPORT_MS = 300000UL;
constexpr uint32_t ALARM_REPORT_MS = 60000UL;
constexpr uint32_t RETRY_MS = 5000UL;
constexpr uint32_t MIN_EVENT_MS = 5000UL;
constexpr uint32_t DM_COOLDOWN_MS = 3000UL;
}
FishlakeSentinelModule::FishlakeSentinelModule()
    : SinglePortModule("fishlake_sentinel", meshtastic_PortNum_TEXT_MESSAGE_APP),
      concurrency::OSThread("fishlake_sentinel")
{
    setIntervalFromNow(5);
}
bool FishlakeSentinelModule::privateChannel(uint8_t channel)
{
    if (channel >= channels.getNumChannels()) return false;
    const auto &ch = channels.getByIndex(channel);
    // Require a private, explicitly provisioned full-length PSK; no public/default/short PSK.
    if (ch.role == meshtastic_Channel_Role_DISABLED || channels.isDefaultChannel(channel)) return false;
    const auto &key = ch.settings.psk;
    if (key.size != 16 && key.size != 32) return false;
    bool nonzero = false;
    for (size_t i = 0; i < key.size; ++i) nonzero |= key.bytes[i] != 0;
    return nonzero;
}
bool FishlakeSentinelModule::sendText(uint32_t dest, uint8_t channel, const char *text)
{
    if (!privateChannel(channel) || !service || !nodeDB || !router || !text) return false;
    const size_t n = strlen(text);
    if (!n) return false;
    auto *p = allocDataPacket();
    if (!p) return false;
    p->to = dest;
    p->channel = channel;
    p->want_ack = !isBroadcast(dest);
    p->decoded.want_response = false;
    const size_t len = n < sizeof(p->decoded.payload.bytes) ? n : sizeof(p->decoded.payload.bytes);
    p->decoded.payload.size = len;
    memcpy(p->decoded.payload.bytes, text, len);
    service->sendToMesh(p, RX_SRC_LOCAL, true);
    ++queued; // local submit only, never a claim of RF delivery
    return true;
}
bool FishlakeSentinelModule::report(uint32_t dest, uint8_t channel, const char *reason)
{
    char msg[160];
    const uint32_t next = sequence + 1;
    snprintf(msg, sizeof(msg), "FLA1 state=%s raw=%u reason=%s seq=%lu up_ms=%lu changes=%lu",
        input.name(), unsigned(input.rawActive ? 0 : 1), reason,
        (unsigned long)next, (unsigned long)millis(), (unsigned long)input.transitions);
    if (!sendText(dest, channel, msg)) return false;
    sequence = next;
    LOG_INFO("Fishlake Sentinel %s", msg);
    return true;
}
int32_t FishlakeSentinelModule::runOnce()
{
    const uint32_t now = millis();
    if (!initialized) {
        pinMode(PIN, INPUT_PULLUP);
        initialized = true;
        lastAttempt = now - RETRY_MS;
        LOG_INFO("Fishlake Sentinel V1: IO1 GPIO17 active-low");
    }
    const bool changed = input.sample(now, digitalRead(PIN) == LOW);
    if (changed) {
        pending = true;
        pendingReason = !everQueued ? "BOOT" : "CHANGE";
    }
    const uint32_t period = input.state == fishlake::AlarmInput::NORMAL ? NORMAL_REPORT_MS : ALARM_REPORT_MS;
    // First report waits for a resolved state; a later sampling interruption can report UNKNOWN.
    const bool due = (!everQueued ? input.state != fishlake::AlarmInput::UNKNOWN :
        (pending && uint32_t(now - lastQueued) >= MIN_EVENT_MS) ||
        uint32_t(now - lastQueued) >= period);
    if (due && uint32_t(now - lastAttempt) >= RETRY_MS) {
        lastAttempt = now;
        if (report(NODENUM_BROADCAST, channels.getPrimaryIndex(), pending ? pendingReason : "HEARTBEAT")) {
            lastQueued = now;
            everQueued = true;
            pending = false;
        }
    }
    return 5;
}
ProcessMessage FishlakeSentinelModule::handleReceived(const meshtastic_MeshPacket &mp)
{
    if (!nodeDB || mp.to != nodeDB->getNodeNum() || !mp.from ||
        mp.from == nodeDB->getNodeNum() || !privateChannel(mp.channel))
        return ProcessMessage::CONTINUE;
    const size_t n = mp.decoded.payload.size;
    if (!n || n >= 80) return ProcessMessage::CONTINUE;
    char buf[80] = {};
    for (size_t i = 0; i < n; ++i) {
        const auto c = mp.decoded.payload.bytes[i];
        if (c == 0) return ProcessMessage::CONTINUE;
        buf[i] = char(std::toupper(static_cast<unsigned char>(c)));
    }
    char *cmd = buf;
    while (*cmd && std::isspace(static_cast<unsigned char>(*cmd))) ++cmd;
    size_t len = strlen(cmd);
    while (len && std::isspace(static_cast<unsigned char>(cmd[len-1]))) cmd[--len] = 0;
    if (*cmd == '/') ++cmd;
    const bool read = !strcmp(cmd,"READ") || !strcmp(cmd,"ALARM READ") ||
        !strcmp(cmd,"TELEMETRY NOW") || !strcmp(cmd,"ALARM STATUS") || !strcmp(cmd,"STATUS");
    const bool diag = !strcmp(cmd,"DIAG") || !strcmp(cmd,"ALARM DIAG");
    const bool version = !strcmp(cmd,"VERSION");
    const bool help = !strcmp(cmd,"HELP");
    const bool ping = !strcmp(cmd,"PING");
    if (!(read || diag || version || help || ping)) return ProcessMessage::CONTINUE;
    const uint32_t now = millis();
    if (replied && uint32_t(now-lastReply) < DM_COOLDOWN_MS) return ProcessMessage::CONTINUE;
    bool ok = false;
    if (read) ok = report(mp.from,mp.channel,"DM");
    else if (diag) {
        char msg[180];
        snprintf(msg,sizeof(msg),"FISHLake Sentinel V1 | GPIO17 active-low | state=%s raw=%u queued=%lu changes=%lu up_ms=%lu",
            input.name(), unsigned(input.rawActive?0:1), (unsigned long)queued,
            (unsigned long)input.transitions,(unsigned long)now);
        ok = sendText(mp.from,mp.channel,msg);
    } else if (version) ok = sendText(mp.from,mp.channel,"Fishlake Sentinel V1 (RAK4631 / RAK19007; alarm only)");
    else if (ping) ok = sendText(mp.from,mp.channel,"Fishlake Sentinel V1 PONG");
    else ok = sendText(mp.from,mp.channel,"DM commands: READ, STATUS, ALARM READ, ALARM STATUS, DIAG, VERSION, PING, HELP, TELEMETRY NOW. Read-only.");
    if (ok) { lastReply=now; replied=true; }
    return ProcessMessage::CONTINUE;
}
#endif
