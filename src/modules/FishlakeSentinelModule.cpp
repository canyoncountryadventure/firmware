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
#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
#include "FishlakePumpStorage.h"
#include <Wire.h>
#include <cstdlib>
#endif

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

#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
// ADS1115 single-ended A0/A1, GAIN +/-4.096 V, 860 SPS, single conversion.
// Each channel is observed every ~10 ms; sensor itself has finite response.
flpumpstore::Storage pumpStore;
flpumpstore::State pumpSettings;
constexpr uint8_t ADS_ADDRESS=0x48;
constexpr uint32_t PUMP_RETRY_MS=10000UL;
constexpr uint32_t PUMP_CHECKPOINT_MS=3600000UL;
bool adcStart(uint8_t channel) {
    const uint16_t bits=uint16_t(0x8000u|(channel?0x5000u:0x4000u)|0x0200u|0x0100u|0x00e0u|0x0003u);
    Wire.beginTransmission(ADS_ADDRESS);
    Wire.write(uint8_t(0x01)); Wire.write(uint8_t(bits>>8));Wire.write(uint8_t(bits));
    return Wire.endTransmission()==0;
}
bool adcRead(int16_t &code) {
    Wire.beginTransmission(ADS_ADDRESS);Wire.write(uint8_t(0x00));
    if(Wire.endTransmission()!=0)return false;
    if(Wire.requestFrom(ADS_ADDRESS,uint8_t(2))!=2)return false;
    int high=Wire.read(),low=Wire.read();
    if(high<0||low<0)return false;
    code=int16_t((uint16_t(high)<<8)|uint16_t(low));
    return code>=0;
}
#endif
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
#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
        pumpSettings=pumpStore.load();
        const uint32_t bootId=uint32_t(random(1,0x7fffffffUL))^micros()^nodeDB->getNodeNum();
        pumps.begin(now,bootId ? bootId : 1);
        pumps.setIntervalMinutes(pumpSettings.minutes);
        for(unsigned i=0;i<2;++i) {
            pumps.channels[i].configure(pumpSettings.config[i]);
            pumps.channels[i].totalRuntimeMs=pumpSettings.runtimeMs[i];
            pumps.channels[i].totalStarts=pumpSettings.starts[i];
        }
        Wire.begin();
        adcRetryAt=now;
        lastPumpSendAttempt=now-PUMP_RETRY_MS;
        lastPumpSave=now;
        LOG_INFO("Fishlake Sentinel RAK V3: dual ADS1115 pumps, boot=%lu pump_cfg=%lu pump_storage_error=%u alarm_storage_error=%u",
            (unsigned long)pumps.boot,(unsigned long)pumpStore.revision,unsigned(pumpStore.error),unsigned(storageError));
#else
        LOG_INFO("Fishlake Sentinel V2: analog thresholds loaded; storage_error=%u", unsigned(storageError));
#endif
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
#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
    pumpTick(now);
    // A completed 15-minute record cannot be silently replaced by a manual READ.
    pumps.closeDue(now);
    // Defer flash checkpoint if the next summary is imminent; sample and close it first.
    if (uint32_t(now-lastPumpSave)>=PUMP_CHECKPOINT_MS &&
        uint32_t(now-pumps.since)<pumps.intervalMs-5000UL) {
        for(unsigned i=0;i<2;++i) {
            pumpSettings.runtimeMs[i]=pumps.channels[i].totalRuntimeMs;
            pumpSettings.starts[i]=pumps.channels[i].totalStarts;
        }
        if(pumpStore.save(pumpSettings))lastPumpSave=now;
    }
#endif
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
#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
    // Existing alarm queue wins over the low-priority 15-minute pump upload.
    if (!count && pumps.count && uint32_t(now-lastPumpSendAttempt)>=PUMP_RETRY_MS) {
        lastPumpSendAttempt=now;
        sendPump(now,false);
    }
#endif
    return 5;
}
#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
void FishlakeSentinelModule::pumpTick(uint32_t now) {
    if(!adcPending) {
        if(int32_t(now-adcRetryAt)<0)return;
        if(adcStart(adcChannel)) {adcPending=true;adcStarted=now;adcReady=true;}
        else {++adcFailures;adcReady=false;adcRetryAt=now+2000UL;pumps.noSample(adcChannel);}
        return;
    }
    if(uint32_t(now-adcStarted)<3)return;
    int16_t code=0; const uint8_t previous=adcChannel;
    if(adcRead(code)) {pumps.sample(previous,now,code);++adcReads;}
    else {++adcFailures;pumps.noSample(previous);adcPending=false;adcReady=false;adcRetryAt=now+2000UL;return;}
    adcChannel=uint8_t(previous^1u);
    adcPending=false;
    if(adcStart(adcChannel)) {adcPending=true;adcStarted=now;adcReady=true;}
    else {++adcFailures;adcReady=false;adcRetryAt=now+2000UL;pumps.noSample(adcChannel);}
}
bool FishlakeSentinelModule::sendPump(uint32_t now,bool replay) {
    flpump::Report reportData{};
    if(!(replay?pumps.replay(now,reportData):pumps.next(now,reportData)))return false;
    const uint32_t dest=fishlake::HUB;
    if(!service||!nodeDB||!router||!config.lora.tx_enabled||
       config.lora.region==meshtastic_Config_LoRaConfig_RegionCode_UNSET ||
       config.security.private_key.size!=32)return false;
    const auto *peer=nodeDB->getMeshNode(dest);
    if(!peer||peer->user.public_key.size!=32)return false;
    uint8_t bytes[flpump::WIRE_BYTES];
    if(!flpump::encode(reportData,bytes,sizeof(bytes)))return false;
    auto *p=allocDataPacket();
    if(!p || sizeof(bytes)>sizeof(p->decoded.payload.bytes))return false;
    p->to=dest;p->channel=0;p->pki_encrypted=true;p->want_ack=true;
    p->decoded.portnum=meshtastic_PortNum_PRIVATE_APP;
    p->decoded.want_response=false;
    p->priority=meshtastic_MeshPacket_Priority_RELIABLE;
    p->decoded.payload.size=sizeof(bytes);
    memcpy(p->decoded.payload.bytes,bytes,sizeof(bytes));
    service->sendToMesh(p,RX_SRC_LOCAL,true);
    if(!replay)pumps.sent(); // only a local submission, NOT cloud/RF delivery proof
    LOG_INFO("FLP2 pump queued seq=%lu reason=%u age=%lu", (unsigned long)reportData.seq,
      unsigned(reportData.reason),(unsigned long)reportData.age);
    return true;
}
bool FishlakeSentinelModule::pumpCommand(const meshtastic_MeshPacket &mp,const char *cmd,uint32_t now) {
    char reply[190]={};
    if(!strcmp(cmd,"PUMP READ")) {
        if(mp.from!=fishlake::HUB||!mp.pki_encrypted)
            return sendText(mp.from,mp.channel,"PUMP READ denied: Heltec PKI only");
        if(!pumps.hasCompleted)return sendText(mp.from,mp.channel,"PUMP READ: no completed interval");
        return sendPump(now,true);
    }
    if(!strcmp(cmd,"PUMP SEND NOW")) {
        // Allow only the configured PKI administrator or authenticated Fishlake hub.
        if(!authorized(mp) && !(mp.from==fishlake::HUB && mp.pki_encrypted))
            return sendText(mp.from,mp.channel,"DENIED: Admin Key or Heltec PKI required");
        if(!pumps.closeNow(now))
            return sendText(mp.from,mp.channel,"PUMP SEND NOW: need 5s of a new interval");
        // The regular runOnce queue preserves alarm priority and retries radio sends.
        // This is a fresh FLP2 interval (new sequence), NOT a replay of old data.
        return sendText(mp.from,mp.channel,"PUMP SEND NOW: fresh FLP2 queued for gateway");
    }
    if(!strcmp(cmd,"PUMP DIAG")||!strcmp(cmd,"PUMP STATUS")) {
        const auto &a=pumps.channels[0],&b=pumps.channels[1];
        snprintf(reply,sizeof(reply),"PUMP V3 ADS=%s reads=%lu err=%lu P1raw=%lu mA=%lu state=%u P2raw=%lu mA=%lu state=%u cfg_rev=%lu queued=%u lost=%lu",
          adcReady?"OK":"MISSING",(unsigned long)adcReads,(unsigned long)adcFailures,
          (unsigned long)a.lastRaw,(unsigned long)a.current,unsigned(a.running),
          (unsigned long)b.lastRaw,(unsigned long)b.current,unsigned(b.running),
          (unsigned long)pumpStore.revision,unsigned(pumps.count),(unsigned long)pumps.discarded);
        return sendText(mp.from,mp.channel,reply);
    }
    if(!strcmp(cmd,"PUMP HELP"))
        return sendText(mp.from,mp.channel,"PUMP STATUS|DIAG|READ|SEND NOW; PUMP 1|2 STATUS; admin: ZERO CAL LIMITS; PUMP INTERVAL <minutes>");
    if(!strncmp(cmd,"PUMP INTERVAL ",14)) {
        unsigned long minutes=0;char trailing=0;
        if(sscanf(cmd+14,"%lu %c",&minutes,&trailing)!=1 ||
           !(minutes==5||minutes==10||minutes==15||minutes==30||minutes==60))
            return sendText(mp.from,mp.channel,"INVALID: PUMP INTERVAL 5|10|15|30|60");
        if(!authorized(mp))return sendText(mp.from,mp.channel,"DENIED: configured PKI Admin Key required");
        auto state=pumpSettings;state.minutes=uint32_t(minutes);
        if(!pumpStore.save(state))return sendText(mp.from,mp.channel,"ERROR: pump settings not saved");
        pumpSettings=state;
        pumps.setIntervalMinutes(uint32_t(minutes));
        snprintf(reply,sizeof(reply),"SAVED pump interval=%lu min rev=%lu",minutes,(unsigned long)pumpStore.revision);
        return sendText(mp.from,mp.channel,reply);
    }
    if(strncmp(cmd,"PUMP ",5)||cmd[5]<'1'||cmd[5]>'2'||cmd[6]!=' ')return false;
    const unsigned index=unsigned(cmd[5]-'1');
    const char *action=cmd+7;
    auto &channel=pumps.channels[index];
    const auto &c=channel.calibration;
    if(!strcmp(action,"STATUS")||!strcmp(action,"CONFIG")) {
        snprintf(reply,sizeof(reply),"P%u raw=%lu mA=%lu run=%u fault=%u zero=%lu gainx1000=%lu on=%lu off=%lu faultAt=%lu starts=%lu runtime_s=%lu",
          index+1,(unsigned long)channel.lastRaw,(unsigned long)channel.current,unsigned(channel.running),unsigned(channel.fault),
          (unsigned long)c.zero,(unsigned long)c.milli_per_count_x1000,(unsigned long)c.on_ma,
          (unsigned long)c.off_ma,(unsigned long)c.fault_ma,(unsigned long)channel.totalStarts,
          (unsigned long)(channel.totalRuntimeMs/1000));
        return sendText(mp.from,mp.channel,reply);
    }
    if(!authorized(mp))return sendText(mp.from,mp.channel,"DENIED: configured PKI Admin Key required");
    auto proposed=pumpSettings;
    auto &next=proposed.config[index];
    if(!strcmp(action,"ZERO")) {
        if(!channel.haveSample||uint32_t(now-channel.lastSeen)>2000||channel.lastRaw>32000)
            return sendText(mp.from,mp.channel,"ERROR: missing fresh ADC reading; motor MUST be OFF");
        next.zero=channel.lastRaw;
        // A new zero invalidates any old calibration to prevent misleading current.
        next.milli_per_count_x1000=0;
    } else if(!strncmp(action,"CAL ",4)) {
        unsigned long reference=0;char trailing=0;
        if(sscanf(action+4,"%lu %c",&reference,&trailing)!=1||reference<500||reference>100000||
           !channel.haveSample||uint32_t(now-channel.lastSeen)>2000)
            return sendText(mp.from,mp.channel,"INVALID: CAL <500..100000 mA>; live known current required");
        uint32_t diff=channel.lastRaw>=next.zero?channel.lastRaw-next.zero:next.zero-channel.lastRaw;
        if(diff<20)return sendText(mp.from,mp.channel,"ERROR: signal too close to zero; check CT and ADC");
        next.milli_per_count_x1000=uint32_t((uint64_t(reference)*1000+diff/2)/diff);
    } else if(!strncmp(action,"LIMITS ",7)) {
        unsigned long on=0,off=0,fault=0;char trailing=0;
        if(sscanf(action+7,"%lu %lu %lu %c",&on,&off,&fault,&trailing)!=3)
            return sendText(mp.from,mp.channel,"INVALID: LIMITS <on_mA off_mA fault_mA>; fault=0 disables");
        next.on_ma=on;next.off_ma=off;next.fault_ma=fault;
    } else return false;
    if(!next.valid())return sendText(mp.from,mp.channel,"INVALID: off>=50; on>off; optional fault>on; ADC/gain limits");
    for(unsigned i=0;i<2;++i){
        proposed.runtimeMs[i]=pumps.channels[i].totalRuntimeMs;
        proposed.starts[i]=pumps.channels[i].totalStarts;
    }
    if(!pumpStore.save(proposed))return sendText(mp.from,mp.channel,"ERROR: pump config save/readback failed");
    pumpSettings=proposed;
    channel.configure(next);
    snprintf(reply,sizeof(reply),"SAVED P%u zero=%lu gainx1000=%lu on=%lu off=%lu fault=%lu rev=%lu",
      index+1,(unsigned long)next.zero,(unsigned long)next.milli_per_count_x1000,
      (unsigned long)next.on_ma,(unsigned long)next.off_ma,(unsigned long)next.fault_ma,
      (unsigned long)pumpStore.revision);
    return sendText(mp.from,mp.channel,reply);
}
#endif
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
#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
    const bool pumpCmd=!strncmp(cmd,"PUMP ",5);
#else
    const bool pumpCmd=false;
#endif
    if (!(read || diag || volts || version || help || ping || thresholds || set || reset || fault || pumpCmd)) return ProcessMessage::CONTINUE;
    const uint32_t now = millis();
    if (replied && uint32_t(now-lastReply) < DM_COOLDOWN_MS) return ProcessMessage::CONTINUE;
    bool ok = false;
#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
    if (pumpCmd) ok=pumpCommand(mp,cmd,now);
    else
#endif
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
    } else if (version) {
#if defined(RAK_4631) && defined(FISHLAKE_RAK_V3)
        ok=sendText(mp.from,mp.channel,"Fishlake Sentinel RAK V3; dual ADS1115 pumps + V2 alarm; FLP2");
#else
        ok=sendText(mp.from,mp.channel,"Fishlake Sentinel V2 (analog; configurable thresholds)");
#endif
    }
    else if (ping) ok = sendText(mp.from,mp.channel,"Fishlake Sentinel PONG");
    else ok = sendText(mp.from,mp.channel,"READ STATUS DIAG VOLTAGE THRESHOLDS VERSION PING; PUMP STATUS PUMP READ PUMP SEND NOW; admin PKI: THRESHOLDS SET/RESET");
    if (ok) { lastReply=now; replied=true; }
    return ProcessMessage::CONTINUE;
}
#endif
