#include "configuration.h"
#if defined(ARCH_NRF52) && (defined(SEEED_XIAO_NRF52840_KIT) || defined(RAK_4631)) && defined(FISHLAKE_SENTINEL_V1)
#include "FishlakeSentinelModule.h"
#include "FishlakeAlarmProtocol.h"
#include "MeshService.h"
#include "NodeDB.h"
#include "Channels.h"
#include <Arduino.h>
#include "Nrf52SaadcLock.h"
#include "concurrency/LockGuard.h"
#include "FSCommon.h"
#include "SafeFile.h"
#include "SPILock.h"

#include <cctype>
#include <cstdio>
#include <cstring>

namespace {
constexpr uint32_t NORMAL_REPORT_MS = 300000UL;
constexpr uint32_t ALARM_REPORT_MS = 60000UL;
constexpr uint32_t RETRY_MS = 5000UL;
constexpr uint32_t MIN_EVENT_MS = 1000UL;
constexpr uint32_t DM_COOLDOWN_MS = 3000UL;
using Settings = fishlake::AnalogAlarm::Settings;
constexpr const char *SLOTS[]={"/fishlake-v2-a","/fishlake-v2-b"};
uint32_t settingsRevision=0;
int settingsSlot=-1;
bool storageError=false;
uint32_t checksum(const uint32_t *w) {
    uint32_t h=2166136261u;
    for(unsigned i=0;i<6;++i) for(unsigned b=0;b<4;++b) {
        h^=(w[i]>>(8*b))&255u;h*=16777619u;
    }
    return h;
}
bool readSettings(int slot,Settings &s,uint32_t &rev) {
    concurrency::LockGuard guard(spiLock);
    auto f=FSCom.open(SLOTS[slot],FILE_O_READ);
    if(!f)return false;
    uint32_t w[7]={};
    for(unsigned i=0;i<7;++i)for(unsigned b=0;b<4;++b){
        int v=f.read();if(v<0){f.close();return false;}
        w[i]|=uint32_t(v)<<(8*b);
    }
    bool exact=f.read()<0;f.close();
    if(!exact||w[0]!=0x464C5632u||w[6]!=checksum(w))return false;
    Settings next;next.low=w[2];next.high=w[3];next.fault=w[4];next.hold=w[5];
    if(!next.valid())return false;
    s=next;rev=w[1];return true;
}
Settings loadSettings() {
    Settings a,b;uint32_t ra=0,rb=0;
    bool va=readSettings(0,a,ra),vb=readSettings(1,b,rb);
    if(vb&&(!va||int32_t(rb-ra)>0)){settingsSlot=1;settingsRevision=rb;return b;}
    if(va){settingsSlot=0;settingsRevision=ra;return a;}
    {concurrency::LockGuard guard(spiLock);storageError=FSCom.exists(SLOTS[0])||FSCom.exists(SLOTS[1]);}
    return Settings{};
}
bool saveSettings(const Settings &s) {
    if(!s.valid())return false;
    int slot=settingsSlot==0?1:0;
    uint32_t w[7]={0x464C5632u,settingsRevision+1,s.low,s.high,s.fault,s.hold,0};
    w[6]=checksum(w);
    uint8_t bytes[28];
    for(unsigned i=0;i<7;++i)for(unsigned b=0;b<4;++b)bytes[4*i+b]=uint8_t(w[i]>>(8*b));
    SafeFile f(SLOTS[slot]);
    size_t written=f.write(bytes,sizeof(bytes));
    bool closed=f.close();
    Settings check;uint32_t rev=0;
    if(written!=sizeof(bytes)||!closed||!readSettings(slot,check,rev)||rev!=w[1]||
        check.low!=s.low||check.high!=s.high||check.fault!=s.fault||check.hold!=s.hold){
        storageError=true;return false;
    }
    settingsSlot=slot;settingsRevision=rev;storageError=false;return true;
}
bool authorized(const meshtastic_MeshPacket &mp) {
    if(!mp.pki_encrypted||mp.public_key.size!=32)return false;
    for(unsigned i=0;i<3;++i)if(config.security.admin_key[i].size==32&&
        memcmp(mp.public_key.bytes,config.security.admin_key[i].bytes,32)==0)return true;
    return false;
}
bool parseSettings(const char *p,Settings &s) {
    uint32_t values[4]={};
    for(unsigned i=0;i<4;++i){
        if(!fishlake::number(p,values[i]))return false;
        if(i!=3){if(*p!=' ')return false;while(*p==' ')++p;}
    }
    if(*p||values[0]>3600||values[1]>3600||values[2]>3600||values[3]>60)return false;
    s.low=values[0];s.high=values[1];s.fault=values[2];s.hold=values[3]*1000;
    return s.valid();
}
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
    const uint32_t now=millis();
    const bool fresh=voltage.fresh(now);
    return sendEvent(dest, channel, {fresh?input.state:fishlake::AlarmInput::UNKNOWN, fresh&&input.rawActive, reason, now, input.transitions});
}
int32_t FishlakeSentinelModule::runOnce()
{
    uint32_t now = millis();
    if (!initialized) {
        pinMode(PIN, INPUT); // driven isolated output; no internal pull-up
        voltage.configure(loadSettings());
        initialized = true;
        lastAttempt = now - RETRY_MS;
        LOG_INFO("Fishlake Sentinel V2: analog thresholds loaded; storage_error=%u", unsigned(storageError));
    }
    uint32_t code;
    {
        concurrency::LockGuard guard(concurrency::nrf52SaadcLock);
        analogReference(AR_INTERNAL);
        analogReadResolution(10);
        code=analogRead(PIN);
        analogReadResolution(BATTERY_SENSE_RESOLUTION_BITS);
#if defined(RAK_4631)
        analogReference(VBAT_AR_INTERNAL);
#endif
    }
    now=millis();
    const auto decision=voltage.sample(now,fishlake::AnalogAlarm::toMv(code));
    const bool changed=input.sample(now,decision);
    if (changed || (!resolvedOnce && voltage.count==fishlake::AnalogAlarm::N)) {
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
    const bool volts = !strcmp(cmd,"VOLTAGE") || !strcmp(cmd,"ALARM VOLTAGE");
    const bool version = !strcmp(cmd,"VERSION");
    const bool help = !strcmp(cmd,"HELP");
    const bool ping = !strcmp(cmd,"PING");
    const bool thresholds = !strcmp(cmd,"THRESHOLDS");
    const bool set = !strncmp(cmd,"THRESHOLDS SET ",15);
    const bool reset = !strcmp(cmd,"THRESHOLDS RESET");
    const bool fault = !strcmp(cmd,"FAULT");
    if (!(read || diag || volts || version || help || ping || thresholds || set || reset || fault)) return ProcessMessage::CONTINUE;
    const uint32_t now = millis();
    if (replied && uint32_t(now-lastReply) < DM_COOLDOWN_MS) return ProcessMessage::CONTINUE;
    bool ok = false;
    if (read) ok = report(mp.from,mp.channel,"DM");
    else if (thresholds || set || reset || fault) {
        char msg[180];
        if(set||reset){
            Settings next;
            if(!initialized)ok=sendText(mp.from,mp.channel,"NOT READY; retry after boot");
            else if(!authorized(mp))ok=sendText(mp.from,mp.channel,"DENIED: PKI DM from configured Admin Key required");
            else if(set&&!parseSettings(cmd+15,next))ok=sendText(mp.from,mp.channel,"INVALID: THRESHOLDS SET low high fault hold_s; mV; fault=0 disables; hold 1-60s");
            else if(!saveSettings(next))ok=sendText(mp.from,mp.channel,"ERROR: settings not saved; old active settings retained");
            else {
                voltage.configure(next);
                if(input.sample(now,fishlake::AnalogAlarm::UNRESOLVED))enqueue(now,resolvedOnce?"CHANGE":"BOOT");
                snprintf(msg,sizeof(msg),"SAVED rev=%lu low=%lu high=%lu fault=%lu hold=%lus",(unsigned long)settingsRevision,
                    (unsigned long)next.low,(unsigned long)next.high,(unsigned long)next.fault,(unsigned long)(next.hold/1000));
                ok=sendText(mp.from,mp.channel,msg);
            }
        } else {
            const auto &v=voltage.settings;
            const bool fresh=voltage.fresh(now);
            snprintf(msg,sizeof(msg),"low=%lu high=%lu fault=%lu hold=%lus rev=%lu avg=%u fresh=%u wiring=%s evidence=%lums storage_error=%u",
                (unsigned long)v.low,(unsigned long)v.high,(unsigned long)v.fault,(unsigned long)(v.hold/1000),
                (unsigned long)settingsRevision,unsigned(voltage.average),unsigned(fresh),
                !fresh?"UNKNOWN":!v.fault?"DISABLED":voltage.faultConfirmed?"SUSPECTED":voltage.faultPending?"PENDING":"NOT_DETECTED",
                (unsigned long)voltage.faultEvidence,unsigned(storageError));
            ok=sendText(mp.from,mp.channel,msg);
        }
    }
    else if (diag || volts) {
        char msg[180];
        const bool fresh=voltage.fresh(now);
        snprintf(msg,sizeof(msg),"Analog state=%s avg=%umV min=%umV max=%umV now=%umV n=%u fresh=%u raw=%u age=%lums gapmax=%lums resets=%lu changes=%lu",
            fresh?input.name():"UNKNOWN",unsigned(voltage.average),unsigned(voltage.minimum),unsigned(voltage.maximum),
            unsigned(voltage.latest),unsigned(voltage.count),unsigned(fresh),unsigned(input.rawActive?0:1),
            (unsigned long)(now-voltage.lastSample),(unsigned long)voltage.maxGap,(unsigned long)voltage.gapResets,(unsigned long)input.transitions);
        ok=sendText(mp.from,mp.channel,msg);
    } else if (version) ok=sendText(mp.from,mp.channel,"Fishlake Sentinel V2 (analog; configurable thresholds)");
    else if (ping) ok = sendText(mp.from,mp.channel,"Fishlake Sentinel V2 PONG");
    else ok = sendText(mp.from,mp.channel,"READ STATUS DIAG VOLTAGE FAULT THRESHOLDS VERSION PING HELP; admin PKI: THRESHOLDS SET low high fault hold_s; THRESHOLDS RESET");
    if (ok) { lastReply=now; replied=true; }
    return ProcessMessage::CONTINUE;
}
#endif
