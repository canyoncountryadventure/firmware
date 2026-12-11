#include "configuration.h"
#if defined(ARCH_NRF52) && defined(SEEED_XIAO_NRF52840_KIT) && defined(FISHLAKE_SENTINEL_V1)
#include "FishlakeSentinelModule.h"
#include "FishlakeAlarmProtocol.h"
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
constexpr uint32_t MIN_EVENT_MS = 1000UL;
constexpr uint32_t DM_COOLDOWN_MS = 3000UL;
}
FishlakeSentinelModule::FishlakeSentinelModule()
    : SinglePortModule("fishlake_sentinel", meshtastic_PortNum_TEXT_MESSAGE_APP),
      concurrency::OSThread("fishlake_sentinel")
{
    setIntervalFromNow(5);
}
bool FishlakeSentinelModule::sendText(uint32_t dest, uint8_t channel, const char *text)
{
    if (channel > 1 || channel >= channels.getNumChannels() || !dest || isBroadcast(dest) || !service || !nodeDB || !router || !text ||
        config.lora.region == meshtastic_Config_LoRaConfig_RegionCode_UNSET || !config.lora.tx_enabled) return false;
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
void FishlakeSentinelModule::enqueue(uint32_t now, const char *reason)
{
    if (count == CAPACITY) {
        // Preserve the most recent state; explicitly expose overflow rather than imply completeness.
        head = (head + 1) % CAPACITY; --count; ++dropped;
    }
    events[(head + count) % CAPACITY] = {input.state, input.rawActive, reason, now, input.transitions};
    ++count;
}
bool FishlakeSentinelModule::sendEvent(uint32_t dest, uint8_t channel, const Event &event)
{
    char msg[180];
    const char *state = event.state == fishlake::AlarmInput::ALARM ? "ALARM" :
                        event.state == fishlake::AlarmInput::NORMAL ? "NORMAL" : "UNKNOWN";
    const uint32_t next = sequence + 1;
    snprintf(msg, sizeof(msg), "FLA1 state=%s raw=%u reason=%s seq=%lu up_ms=%lu changes=%lu lost=%lu",
        state, unsigned(event.rawActive ? 0 : 1), event.reason,
        (unsigned long)next, (unsigned long)event.at, (unsigned long)event.changes, (unsigned long)dropped);
    if (!strcmp(event.reason,"DM")) {
        if (!sendText(dest,channel,msg)) return false;
    } else {
        // Like the watershed DS1/MX2 packets: direct PRIVATE_APP, not chat.
        // Explicit PKI prevents falling back to the public channel key.
        if(dest!=fishlake::HUB||channel!=0||!service||!nodeDB||!router||
           !config.lora.tx_enabled||config.lora.region==meshtastic_Config_LoRaConfig_RegionCode_UNSET||
           config.security.private_key.size!=32) return false;
        const auto *peer=nodeDB->getMeshNode(dest);
        if(!peer||peer->user.public_key.size!=32)return false;
        fishlake::Alarm a{
            event.state==fishlake::AlarmInput::ALARM?fishlake::STATE_ALARM:
            event.state==fishlake::AlarmInput::NORMAL?fishlake::STATE_NORMAL:fishlake::STATE_UNKNOWN,
            !strcmp(event.reason,"BOOT")?fishlake::REASON_BOOT:
            !strcmp(event.reason,"CHANGE")?fishlake::REASON_CHANGE:fishlake::REASON_HEARTBEAT,
            unsigned(event.rawActive?0:1),next,event.at,event.changes,dropped};
        uint8_t wire[fishlake::WIRE_BYTES]={};
        if(!fishlake::encodeWire(a,wire,sizeof(wire)))return false;
        auto *p=allocDataPacket();
        if(!p)return false;
        p->to=dest;p->channel=0;p->pki_encrypted=true;p->want_ack=true;
        p->decoded.portnum=meshtastic_PortNum_PRIVATE_APP;p->decoded.want_response=false;
        p->priority=meshtastic_MeshPacket_Priority_RELIABLE;
        p->decoded.payload.size=sizeof(wire);
        memcpy(p->decoded.payload.bytes,wire,sizeof(wire));
        service->sendToMesh(p,RX_SRC_LOCAL,true);
        ++queued;
    }
    sequence = next;
    LOG_INFO("Fishlake Sentinel %s", msg);
    return true;
}
bool FishlakeSentinelModule::report(uint32_t dest, uint8_t channel, const char *reason)
{
    return sendEvent(dest, channel, {input.state, input.rawActive, reason, millis(), input.transitions});
}
int32_t FishlakeSentinelModule::runOnce()
{
    const uint32_t now = millis();
    if (!initialized) {
        pinMode(PIN, INPUT_PULLUP);
        initialized = true;
        lastAttempt = now - RETRY_MS;
        LOG_INFO("Fishlake Sentinel V1: D0 active-low");
    }
    const bool changed = input.sample(now, digitalRead(PIN) == LOW);
    if (changed && (resolvedOnce || input.state != fishlake::AlarmInput::UNKNOWN)) {
        enqueue(now, resolvedOnce ? "CHANGE" : "BOOT");
        resolvedOnce = true;
    }
    const uint32_t period = input.state == fishlake::AlarmInput::NORMAL ? NORMAL_REPORT_MS : ALARM_REPORT_MS;
    const bool due = count || (everQueued && uint32_t(now - lastQueued) >= period);
    // Preserve confirmed edges during short RF/configuration delays; do not overwrite a brief alarm with CLEAR.
    const uint32_t gap = count ? MIN_EVENT_MS : RETRY_MS;
    if (due && uint32_t(now - lastAttempt) >= gap) {
        lastAttempt = now;
        const uint8_t channel = 0;
        const bool sent = count ? sendEvent(fishlake::HUB, channel, events[head]) :
                                  report(fishlake::HUB, channel, "HEARTBEAT");
        if (sent) {
            if (count) { head = (head + 1) % CAPACITY; --count; }
            lastQueued = now;
            everQueued = true;
        }
    }
    return 5;
}
ProcessMessage FishlakeSentinelModule::handleReceived(const meshtastic_MeshPacket &mp)
{
    if (!nodeDB || !fishlake::dmRoute(mp.from,mp.to,nodeDB->getNodeNum(),mp.channel,mp.pki_encrypted))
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
        snprintf(msg,sizeof(msg),"Fishlake Sentinel V1 | D0 active-low | state=%s raw=%u queued=%lu changes=%lu up_ms=%lu",
            input.name(), unsigned(input.rawActive?0:1), (unsigned long)queued,
            (unsigned long)input.transitions,(unsigned long)now);
        ok = sendText(mp.from,mp.channel,msg);
    } else if (version) ok = sendText(mp.from,mp.channel,"Fishlake Sentinel V1 (Seeed XIAO; directed telemetry)");
    else if (ping) ok = sendText(mp.from,mp.channel,"Fishlake Sentinel V1 PONG");
    else ok = sendText(mp.from,mp.channel,"DM commands: READ, STATUS, ALARM READ, ALARM STATUS, DIAG, VERSION, PING, HELP, TELEMETRY NOW. Read-only.");
    if (ok) { lastReply=now; replied=true; }
    return ProcessMessage::CONTINUE;
}
#endif
