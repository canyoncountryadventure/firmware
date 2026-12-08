#include "HoboHttpGatewayModule.h"
#include "CcaCc01DmParser.h"
#include "CcaGatewayRebootDm.h"
#include "CcaCloudRemote.h"
#include "CcaTlsMemory.h"
#include "CcaTlsAllocator.h"
#if defined(ARCH_ESP32) && HAS_WIFI && HOBO_HTTP_GATEWAY_ENABLED
#include "MeshService.h"
#include "Router.h"
#include "NodeDB.h"
#include "mesh/Throttle.h"
#include "main.h"
#include "gps/RTC.h"
#include "../mesh/generated/meshtastic/telemetry.pb.h"
#include <Preferences.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <WiFi.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <esp_heap_caps.h>
#include <esp_system.h>
namespace {
constexpr uint32_t CC01_POLL_NODE = 1695962694UL; // historical MB7388 radio
constexpr uint32_t SOUTH_COTTONWOOD_POLL_NODE = 1668198402UL;
constexpr uint32_t MATHESON_POLL_NODE = 2004386937UL;
constexpr uint32_t MILL_CREEK_POLL_NODE = 1252758033UL;
constexpr uint32_t CASTLE_VALLEY1_POLL_NODE = 1683604927UL;
constexpr uint32_t CASTLE_VALLEY2_POLL_NODE = 1439303287UL;
constexpr uint32_t CASTLE_VALLEY3_POLL_NODE = 647393146UL; // Seeed !26966f7a
constexpr uint32_t PACK_CREEK_POLL_NODE = 1949224949UL;
portMUX_TYPE scheduleLock = portMUX_INITIALIZER_UNLOCKED;
portMUX_TYPE diagLock = portMUX_INITIALIZER_UNLOCKED;

bool validPollIntervalMinutes(uint32_t minutes)
{
    return minutes == 15 || minutes == 30 || minutes == 45 || minutes == 60 ||
           minutes == 360 || minutes == 720 || minutes == 1440;
}
uint32_t pollNodeForName(const String &name)
{
    if (name == "COTTONWOOD" || name == "COTTONWOOD CREEK" || name == "CC01" || name == "DYP2" || name == "DYP02" || name == "DYPA08 2") return SOUTH_COTTONWOOD_POLL_NODE;
    if (name == "MATHESON" || name == "MATHESON GROUNDWATER") return MATHESON_POLL_NODE;
    if (name == "MILL CREEK" || name == "MILL") return MILL_CREEK_POLL_NODE;
    if (name == "CASTLE VALLEY 1" || name == "CV1" || name == "SMALL SEED") return CASTLE_VALLEY1_POLL_NODE;
    if (name == "CASTLE VALLEY 2" || name == "CV2" || name == "DYP1" || name == "DYP01" || name == "DYPA08 1") return CASTLE_VALLEY2_POLL_NODE;
    if (name == "CASTLE VALLEY 3" || name == "CV3" || name == "CASTLE CREEK AT CASTLETON" || name == "CASTLE CREEK" || name == "CASTLETON") return CASTLE_VALLEY3_POLL_NODE;
    if (name == "PACK CREEK" || name == "PACK") return PACK_CREEK_POLL_NODE;
    if (name == "MILL CREEK POWER DAM" || name == "POWER DAM") return MILL_CREEK_POLL_NODE;
    if (name == "SOUTH COTTONWOOD") return SOUTH_COTTONWOOD_POLL_NODE;
    if (name == "COTTONWOOD RELAY" || name == "CC02") return 2425602407UL;
    if (name == "HIDDEN VALLEY") return 3044869407UL;
    if (name == "FISHLAKE" || name == "FISHLAKE HIGHTOP") return 1577197109UL;
    if (name == "SEED RELAY" || name == "SEED RELAY 1" || name == "SEED") return CASTLE_VALLEY3_POLL_NODE;
    if (name == "THOUSAND LAKE" || name == "THOUSAND LAKE MOUNTAIN") return 2650172798UL;
    if (name == "MINI ME" || name == "MOM'S RADIO" || name == "MOMS RADIO") return 4241345683UL;
    if (name == "COTTONWOOD RELAY 2" || name == "CWR2") return 1222051909UL;
    if (name == "WHITEPINE" || name == "WHITE PINE") return 3943979587UL;
    if (name == "CLIFF SENSOR") return 3388602087UL;

    const char *number = name.c_str();
    int base = 10;
    if (*number == '!') {
        ++number;
        base = 16;
    } else if (number[0] == '0' && number[1] == 'X') {
        number += 2;
        base = 16;
    }
    if (!*number) return 0;
    char *end = nullptr;
    const unsigned long parsed = strtoul(number, &end, base);
    return end != number && *end == '\0' && parsed != 0 && parsed <= UINT32_MAX
        ? static_cast<uint32_t>(parsed) : 0;
}

String popPollToken(String &value)
{
    value.trim();
    const int split = value.lastIndexOf(' ');
    if (split < 0) {
        String token = value;
        value = "";
        return token;
    }
    String token = value.substring(split + 1);
    value = value.substring(0, split);
    value.trim();
    return token;
}
bool dualLevel(uint32_t node) {
    return node==PACK_CREEK_POLL_NODE || node==MILL_CREEK_POLL_NODE ||
           node==CASTLE_VALLEY1_POLL_NODE || node==CASTLE_VALLEY3_POLL_NODE;
}
bool rawDyp(uint32_t node) {return node==CASTLE_VALLEY2_POLL_NODE||node==SOUTH_COTTONWOOD_POLL_NODE;}
int modeForToken(uint32_t node,const String &mode) {
    if(mode=="READ"||mode=="TEMP"||mode=="MXTEMP") return 0;
    if(mode=="WATER"||mode=="ULTRASONIC"||mode=="DISTANCE")return 1;
    if(mode=="BOTH")return 2;
    if(mode=="MX2001"||mode=="STAGE"||mode=="LEVEL"||mode=="WATER TEMP"||mode=="WATER_TEMP")
        return dualLevel(node)?3:node==MATHESON_POLL_NODE?0:
               (rawDyp(node)&&mode!="WATER TEMP"&&mode!="WATER_TEMP"&&mode!="MX2001")?1:-1;
    if(mode=="FLOW")return node==PACK_CREEK_POLL_NODE||node==MILL_CREEK_POLL_NODE?3:-1;
    if(mode=="MX2501"||mode=="PH")return 4;
    if(mode=="HOBO"||mode=="READ ALL")return 5;
    if(mode=="ALL")return 6;
    if(mode=="BATTERY"||mode=="BATT"||mode=="DEVICE")return 7;
    if(mode=="AIR"||mode=="AIR TEMP"||mode=="AIR_TEMP"||mode=="AIR READ")return 8;
    return -1;
}
}
bool HoboHttpGatewayModule::sendCc01Text(uint32_t to, const char *command)
{
    if (!command || !nodeDB || !router || !service || to == 0) return false;
    const size_t len = strlen(command);
    if (!len || len > 240) return false;
    meshtastic_MeshPacket *packet = router->allocForSending();
    if (!packet) return false;
    memcpy(packet->decoded.payload.bytes, command, len);
    packet->decoded.payload.size = len;
    packet->decoded.portnum = meshtastic_PortNum_TEXT_MESSAGE_APP;
    packet->decoded.want_response = false;
    packet->to = to;
    packet->channel = CC01_LONGFAST_CHANNEL;
    packet->want_ack = true;
    packet->priority = meshtastic_MeshPacket_Priority_RELIABLE;
    if (to == CC01_POLL_NODE) ++cc01Requests;
    if (to == MATHESON_POLL_NODE) ++mathesonRequests;
    if (configuredPollActive >= 0 &&
        to == configuredPolls[configuredPollActive].node) ++configuredPollRequests;
    service->sendToMesh(packet, RX_SRC_LOCAL, true);
    return true; // Queued, not proof of RF reception.
}
bool HoboHttpGatewayModule::sendCc01Dm(const char *command)
{
    return sendCc01Text(CC01_POLL_NODE, command);
}
void HoboHttpGatewayModule::persistCc01Settings()
{
    Preferences prefs;
    if (prefs.begin("cca_cc01", false)) {
        prefs.putBool("fast", cc01FastMode);
        prefs.putBool("water", cc01WaterEnabled);
        prefs.putBool("hobo", cc01HoboEnabled);
        prefs.putUInt("admin", cc01AdminNode);
        prefs.putUInt("version", cc01ConfigVersion);
        prefs.putUShort("cc01_interval", cc01IntervalOverrideMinutes);
        prefs.putUShort("matheson_interval", mathesonIntervalMinutes);
        prefs.putBool("auto_dm_on", autoFallback.enabled);
        prefs.putUInt("auto_dm_mask21", autoFallback.pausedMask);
        prefs.putBytes("auto_dm_int21", autoFallback.intervalOverridesMinutes.data(),
                       sizeof(autoFallback.intervalOverridesMinutes));
        // V14 recurring settings have their own atomic NVS blob; leave V13 rollback keys unchanged.
        prefs.end();
    }
}
void HoboHttpGatewayModule::pollCc01()
{
    const uint32_t now = millis();
    const uint32_t interval = cc01IntervalOverrideMinutes ?
        static_cast<uint32_t>(cc01IntervalOverrideMinutes) * 60UL * 1000UL :
        (cc01FastMode ? CC01_FAST_INTERVAL_MS : CC01_NORMAL_INTERVAL_MS);
    const bool due = !cc01PollStarted ? now >= 120000UL :
                     !Throttle::isWithinTimespanMs(cc01LastPollMs, interval);
    if (due) {
        cc01PollStarted = true;
        cc01LastPollMs = now;
        cc01WaterPending = cc01WaterEnabled;
        cc01HoboPending = cc01HoboEnabled;
        cc01WaterAttempts = cc01HoboAttempts = 0;
        cc01Phase = cc01WaterPending ? Cc01Phase::Water :
                    cc01HoboPending ? Cc01Phase::Hobo : Cc01Phase::Done;
        LOG_INFO("CCA CC01 cycle: interval=%lu min water=%u hobo=%u",
                 static_cast<unsigned long>(interval/60000UL),
                 cc01WaterPending, cc01HoboPending);
    }
    if (!cc01PollStarted) return;
    if (cc01Phase == Cc01Phase::Water && (!cc01WaterPending || !cc01WaterEnabled)) {
        cc01WaterPending = false;
        cc01Phase = cc01HoboPending && cc01HoboEnabled ? Cc01Phase::Hobo : Cc01Phase::Done;
    }
    if (cc01Phase == Cc01Phase::Hobo && (!cc01HoboPending || !cc01HoboEnabled)) {
        cc01HoboPending = false;
        cc01Phase = Cc01Phase::Done;
    }
    if (cc01Phase == Cc01Phase::Done) return;
    if (cc01HasDmSent && Throttle::isWithinTimespanMs(cc01LastDmSendMs, CC01_DM_SPACING_MS)) return;
    if (cc01Phase == Cc01Phase::Water) {
        if (cc01WaterAttempts > 0 &&
            Throttle::isWithinTimespanMs(cc01WaterRequestMs, CC01_REPLY_TIMEOUT_MS)) return;
        if (cc01WaterAttempts >= CC01_ATTEMPT_LIMIT) {
            cc01WaterPending = false;
            cc01Phase = cc01HoboPending && cc01HoboEnabled ? Cc01Phase::Hobo : Cc01Phase::Done;
            return; // Next loop keeps command ordering and spacing.
        }
        if (sendCc01Dm("WATER READ")) {
            ++cc01WaterAttempts;
            if (cc01WaterAttempts > 1) ++cc01WaterRetries;
            cc01WaterRequestMs = now;
            cc01LastDmSendMs = now; cc01HasDmSent = true;
        }
        return;
    }
    if (cc01HoboAttempts > 0 &&
        Throttle::isWithinTimespanMs(cc01HoboRequestMs, CC01_REPLY_TIMEOUT_MS)) return;
    if (cc01HoboAttempts >= CC01_ATTEMPT_LIMIT) {
        cc01HoboPending = false; cc01Phase = Cc01Phase::Done;
        return;
    }
    if (sendCc01Dm("READ")) {
        ++cc01HoboAttempts;
        if (cc01HoboAttempts > 1) ++cc01HoboRetries;
        cc01HoboRequestMs = now;
        cc01LastDmSendMs = now; cc01HasDmSent = true;
    }
}

void HoboHttpGatewayModule::pollMatheson()
{
    if (!cc01PollStarted || cc01Phase != Cc01Phase::Done)
        return;

    const uint32_t now = millis();
    const uint32_t interval = static_cast<uint32_t>(mathesonIntervalMinutes) * 60UL * 1000UL;
    const bool due = !mathesonPollStarted ||
        !Throttle::isWithinTimespanMs(mathesonLastPollMs, interval);
    if (due) {
        mathesonPollStarted = true;
        mathesonLastPollMs = now;
        mathesonHoboPending = true;
        mathesonHoboAttempts = 0;
        mathesonPhase = MathesonPhase::Hobo;
        LOG_INFO("CCA Matheson cycle: interval=%u min after CC01", mathesonIntervalMinutes);
    }

    if (mathesonPhase != MathesonPhase::Hobo || !mathesonHoboPending)
        return;
    if (cc01HasDmSent && Throttle::isWithinTimespanMs(cc01LastDmSendMs, CC01_DM_SPACING_MS))
        return;
    if (mathesonHoboAttempts > 0 &&
        Throttle::isWithinTimespanMs(mathesonHoboRequestMs, MATHESON_REPLY_TIMEOUT_MS))
        return;
    if (mathesonHoboAttempts >= MATHESON_ATTEMPT_LIMIT) {
        mathesonHoboPending = false;
        mathesonPhase = MathesonPhase::Done;
        return;
    }
    if (sendCc01Text(MATHESON_POLL_NODE, "READ")) {
        ++mathesonHoboAttempts;
        mathesonHoboRequestMs = now;
        cc01LastDmSendMs = now;
        cc01HasDmSent = true;
    }
}
bool HoboHttpGatewayModule::isConfiguredPollReply(uint32_t from) const
{
    return configuredPollActive >= 0 && configuredPollActive < CONFIGURED_POLL_SLOTS &&
        configuredPolls[configuredPollActive].node == from &&
        configuredPolls[configuredPollActive].phase != ConfiguredPollPhase::Done;
}

bool HoboHttpGatewayModule::sendGatewayReply(uint32_t to,uint8_t channel,const char *text)
{
    if(!text||!to||!router||!service) return false;
    size_t n=strlen(text);
    if(!n||n>200) return false;
    auto *p=router->allocForSending();
    if(!p)return false;
    memcpy(p->decoded.payload.bytes,text,n);p->decoded.payload.size=n;
    p->decoded.portnum=meshtastic_PortNum_TEXT_MESSAGE_APP;
    p->decoded.want_response=false;p->to=to;p->channel=channel;p->want_ack=true;
    p->priority=meshtastic_MeshPacket_Priority_RELIABLE;
    service->sendToMesh(p,RX_SRC_LOCAL,true);
    return true;
}
cca_v14_diag::Snapshot HoboHttpGatewayModule::diagnosticSnapshot() const
{
    cca_v14_diag::Snapshot s{};
    s.boot=CcaTlsMemory::bootNumber();s.uptime=millis()/1000UL;s.config=CcaCloudRemote::configVersion();
    s.queue=const_cast<HoboHttpGatewayModule*>(this)->healthQueueUsed();
    s.reset=static_cast<int>(esp_reset_reason());s.ip=WiFi.isConnected();s.rssi=WiFi.RSSI();
    const auto &net=CcaCloudRemote::networkEvidence();
    s.configHttp=net.configStatus;s.healthHttp=net.healthStatus;s.legacyHttp=net.legacyStatus;s.probeHttp=net.probeStatus;
    const uint32_t caps=MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT;
    s.free=heap_caps_get_free_size(caps);s.largest=heap_caps_get_largest_free_block(caps);
    s.minimum=heap_caps_get_minimum_free_size(caps);s.psram=heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
    s.allocator=CcaTlsAllocator::active();s.allocations=CcaTlsAllocator::externalAllocations();
    s.fallbacks=CcaTlsAllocator::internalFallbacks();s.failures=CcaTlsAllocator::allocationFailures();
    auto last=CcaTlsMemory::lastFailureRecord();s.lastFailure=last.sequence;s.lastHttp=last.http;s.tlsError=last.tls;s.socketError=last.socketError;
    char full[530]={};
    esp32FieldDiagFormat(full,sizeof(full));
    const char *p=strstr(full,"Prev event:");
    if(p) {
        p+=11;while(*p==' ')++p;
        size_t n=strcspn(p,"\r\n|");if(n>24)n=24;
        memcpy(s.previous,p,n);
    }
    for(size_t i=0;i<autoFallback.watches.size();++i)if(autoFallback.isEnabled(i))++s.enabled;
    for(size_t i=0;i<CONFIGURED_POLL_PERSISTENT_SLOTS;++i)if(configuredPolls[i].node)++s.scheduled;
    return s;
}
bool HoboHttpGatewayModule::queueGatewayDiag(uint32_t to,uint8_t channel,const cca_v14_diag::Snapshot &s,uint8_t page)
{
    char first[cca_v14_diag::CAPACITY]={},second[cca_v14_diag::CAPACITY]={};
    if(!cca_v14_diag::page1(s,first,sizeof(first))||!cca_v14_diag::page2(s,second,sizeof(second)))return false;
    const uint32_t now=millis();
    portENTER_CRITICAL(&diagLock);
    bool ok=!diagTarget && (page!=0||!diagRequested||uint32_t(now-lastDiagMs)>=10000UL);
    if(ok) {
        diagTarget=to;diagChannel=channel;diagQueuedMs=now;diagNext=0;diagCount=page?1:2;
        memcpy(diagPages[0],page==2?second:first,sizeof(first));
        memcpy(diagPages[1],second,sizeof(second));lastDiagMs=now;diagRequested=true;
    }
    portEXIT_CRITICAL(&diagLock);
    if(ok)setIntervalFromNow(0);
    return ok;
}
void HoboHttpGatewayModule::serviceGatewayDiag()
{
    const uint32_t now=millis();
    if(cc01HasDmSent && uint32_t(now-cc01LastDmSendMs)<CC01_DM_SPACING_MS)return;
    uint32_t target=0;uint8_t channel=0;char page[cca_v14_diag::CAPACITY]={};
    portENTER_CRITICAL(&diagLock);
    if(diagTarget&&uint32_t(now-diagQueuedMs)>30000UL)diagTarget=0;
    if(diagTarget) {target=diagTarget;channel=diagChannel;memcpy(page,diagPages[diagNext],sizeof(page));}
    portEXIT_CRITICAL(&diagLock);
    if(target&&sendGatewayReply(target,channel,page)) {
        portENTER_CRITICAL(&diagLock);
        if(++diagNext>=diagCount)diagTarget=0;
        portEXIT_CRITICAL(&diagLock);
        cc01LastDmSendMs=now;cc01HasDmSent=true;
    }
}
String HoboHttpGatewayModule::scheduledStatusText() const
{
    String s="SCHED rev"+String(scheduleState.revision)+(scheduleState.dirty?" local pending":" synced");
    if(scheduleConflict)s+=" CONFLICT";
    if(scheduleStorageError)s+=" SAVE ERR";
    for(size_t i=0;i<CONFIGURED_POLL_PERSISTENT_SLOTS;++i) {
        const auto &p=configuredPolls[i];
        s+="\n"+String(i+1)+":";
        if(!p.node){s+="OFF";continue;}
        s+="!"+String(p.node,HEX)+" "+String(p.intervalMinutes)+"m "+(p.mode==ConfiguredPollMode::Read?"R":p.mode==ConfiguredPollMode::Water?"W":p.mode==ConfiguredPollMode::Both?"B":p.mode==ConfiguredPollMode::Mx2001?"M":p.mode==ConfiguredPollMode::Mx2501?"P":p.mode==ConfiguredPollMode::AllHobo?"H":p.mode==ConfiguredPollMode::Battery?"BAT":p.mode==ConfiguredPollMode::Air?"AIR":"A");
        if(p.started){const uint32_t elapsed=millis()-p.lastPollMs,interval=uint32_t(p.intervalMinutes)*60000UL;s+=" due"+String(elapsed>=interval?0:(interval-elapsed)/1000UL)+"s";}
    }
    return s;
}
String HoboHttpGatewayModule::compactDmStatus() const
{
    unsigned n=0;for(size_t i=0;i<autoFallback.watches.size();++i)if(autoFallback.isEnabled(i))++n;
    return "AUTO DM "+String(autoFallback.enabled?"ON":"OFF")+" streams "+String(n)+"; "+scheduledStatusText();
}
bool HoboHttpGatewayModule::saveSchedule(const cca_v14_schedule::State &state)
{
    Preferences p;
    if (!p.begin("cca_v14_sched",false)) return false;
    const bool ok=p.putBytes("state",&state,sizeof(state))==sizeof(state);
    p.end();
    return ok;
}
bool HoboHttpGatewayModule::queueScheduleEdit(uint8_t slot,const cca_v14_schedule::Slot &value)
{
    if(slot>=cca_v14_schedule::COUNT || !cca_v14_schedule::valid(value)) return false;
    portENTER_CRITICAL(&scheduleLock);
    bool ok=scheduleLoaded && !scheduleEditQueued;
    if(ok) {
        pendingSchedule=scheduleState;
        pendingSchedule.slots[slot]=value;
        pendingSchedule.dirty=1;
        ok=cca_v14_schedule::valid(pendingSchedule);
        scheduleEditQueued=ok;
    }
    portEXIT_CRITICAL(&scheduleLock);
    return ok;
}
void HoboHttpGatewayModule::serviceScheduledConfig()
{
    // Never retarget an in-flight request. The existing bounded job finishes first.
    if(configuredPollActive>=0) return;
    if(scheduleStorageError && uint32_t(millis()-scheduleLastSaveFail)<60000UL) return;
    if(!scheduleLoaded) {
        cca_v14_schedule::State stored;
        Preferences p;
        if(p.begin("cca_v14_sched",true)) {
            if(p.getBytesLength("state")==sizeof(stored)) p.getBytes("state",&stored,sizeof(stored));
            p.end();
        }
        if(!cca_v14_schedule::valid(stored)) stored=cca_v14_schedule::State{};
        for(size_t i=0;i<cca_v14_schedule::COUNT;++i) {
            configuredPolls[i]=ConfiguredPoll{};
            configuredPolls[i].node=stored.slots[i].node;
            configuredPolls[i].intervalMinutes=stored.slots[i].minutes;
            configuredPolls[i].mode=static_cast<ConfiguredPollMode>(stored.slots[i].mode);
        }
        portENTER_CRITICAL(&scheduleLock);
        scheduleState=stored;
        scheduleLoaded=true;
        portEXIT_CRITICAL(&scheduleLock);
    }
    cca_v14_schedule::State next;
    bool local=false;
    portENTER_CRITICAL(&scheduleLock);
    local=scheduleEditQueued;
    if(local) next=pendingSchedule;
    portEXIT_CRITICAL(&scheduleLock);
    cca_v14_schedule::Remote remote;
    bool haveRemote=CcaCloudRemote::readScheduledSettings(remote);
    bool apply=local;
    if(!local && haveRemote) {
        auto decision=cca_v14_schedule::reconcile(scheduleState,remote,next);
        scheduleConflict=decision==cca_v14_schedule::Decision::Conflict;
        apply=decision==cca_v14_schedule::Decision::Apply;
    }
    if(!apply) return;
    if(!saveSchedule(next)) {
        scheduleStorageError=true;scheduleLastSaveFail=millis();
        if(local) {
            portENTER_CRITICAL(&scheduleLock);
            scheduleEditQueued=false;
            portEXIT_CRITICAL(&scheduleLock);
        }
        return;
    }
    for(size_t i=0;i<cca_v14_schedule::COUNT;++i) {
        if(cca_v14_schedule::same(scheduleState.slots[i],next.slots[i])) continue;
        auto &p=configuredPolls[i];
        p=ConfiguredPoll{};
        p.node=next.slots[i].node;p.intervalMinutes=next.slots[i].minutes;
        p.mode=static_cast<ConfiguredPollMode>(next.slots[i].mode);
    }
    portENTER_CRITICAL(&scheduleLock);
    scheduleState=next;
    if(local) scheduleEditQueued=false;
    portEXIT_CRITICAL(&scheduleLock);
    scheduleStorageError=false;
    scheduleConflict=local&&haveRemote&&remote.revision!=next.revision;
    CcaCloudRemote::requestHealth();
}
bool HoboHttpGatewayModule::recentDm(uint32_t node,bool water,uint32_t now) const
{
    for(size_t i=0;i<autoFallback.watches.size();++i) {
        const auto &w=autoFallback.watches[i];
        if(w.node==node&&(water?w.kind==cca_auto_fallback::Kind::Water:(w.kind==cca_auto_fallback::Kind::Mx2001||w.kind==cca_auto_fallback::Kind::Temperature))&&recentDmValid[i])
            return uint32_t(now-recentDmMs[i])<120000UL;
    }
    return false;
}
void HoboHttpGatewayModule::recordRecentDm(uint32_t node,bool water,uint32_t now)
{
    for(size_t i=0;i<autoFallback.watches.size();++i) {
        const auto &w=autoFallback.watches[i];
        if(w.node==node&&(w.kind==cca_auto_fallback::Kind::Water)==water) {
            recentDmMs[i]=now;recentDmValid[i]=true;
        }
    }
}
HoboHttpGatewayModule::ConfiguredPollPhase HoboHttpGatewayModule::nextPollPhase(uint8_t remaining)
{
    return remaining&2?ConfiguredPollPhase::Water:remaining&1?ConfiguredPollPhase::Read:
           remaining&4?ConfiguredPollPhase::Ph:remaining&8?ConfiguredPollPhase::Battery:
           remaining&16?ConfiguredPollPhase::Air:ConfiguredPollPhase::Done;
}
void HoboHttpGatewayModule::appendPollSummary(ConfiguredPoll &poll,const char *text)
{
    if(!poll.requester||!text)return;
    const size_t used=strlen(poll.summary);
    if(used<sizeof(poll.summary)-1)
        snprintf(poll.summary+used,sizeof(poll.summary)-used,"%s%s",used?"; ":"",text);
}
void HoboHttpGatewayModule::finishPollPhase(ConfiguredPoll &poll,bool success)
{
    const uint8_t bit=poll.phase==ConfiguredPollPhase::Water?2:poll.phase==ConfiguredPollPhase::Ph?4:
        poll.phase==ConfiguredPollPhase::Battery?8:poll.phase==ConfiguredPollPhase::Air?16:1;
    poll.finishedMask|=bit;
    if(success) {
        poll.successMask|=bit;poll.lastReplyMs=millis();poll.hasReply=true;
        // Per-stream reply age is separate from the AUTO clock.
        for(size_t i=0;i<autoFallback.watches.size();++i) {
            const auto &w=autoFallback.watches[i];
            if(w.node!=poll.node)continue;
            const bool matched=bit==2?w.kind==cca_auto_fallback::Kind::Water:
                bit==4?w.kind==cca_auto_fallback::Kind::Mx2501:
                bit==1?(w.kind==cca_auto_fallback::Kind::Mx2001||w.kind==cca_auto_fallback::Kind::Temperature):false;
            if(matched){recentDmValid[i]=true;recentDmMs[i]=poll.lastReplyMs;}
        }
        if(configuredPollActive==AUTO_FALLBACK_POLL_SLOT)++autoFallbackReplies;
    }
    const uint8_t mask=cca_v14_schedule::mask(static_cast<uint8_t>(poll.mode));
    poll.phase=nextPollPhase(mask & ~poll.finishedMask);
    poll.attempts=0;poll.requestPacketId=0;
    poll.result=poll.phase==ConfiguredPollPhase::Done?(poll.successMask==mask?2:3):(success?2:3);
    setIntervalFromNow(0);
}
bool HoboHttpGatewayModule::sendBatteryRequest(ConfiguredPoll &poll)
{
    if(!router||!service||!poll.node)return false;
    meshtastic_Telemetry request=meshtastic_Telemetry_init_zero;
    request.which_variant=meshtastic_Telemetry_device_metrics_tag;
    uint8_t encoded[16]={};
    const size_t n=pb_encode_to_bytes(encoded,sizeof(encoded),&meshtastic_Telemetry_msg,&request);
    if(!n||n>sizeof(encoded))return false;
    auto *packet=router->allocForSending();
    if(!packet)return false;
    memcpy(packet->decoded.payload.bytes,encoded,n);packet->decoded.payload.size=n;
    packet->decoded.portnum=meshtastic_PortNum_TELEMETRY_APP;
    packet->decoded.want_response=true;
    packet->to=poll.node;packet->channel=CC01_LONGFAST_CHANNEL;packet->want_ack=true;
    packet->priority=meshtastic_MeshPacket_Priority_RELIABLE;
    poll.requestPacketId=packet->id;
    ++configuredPollRequests;
    service->sendToMesh(packet,RX_SRC_LOCAL,true);
    return true;
}
void HoboHttpGatewayModule::pollConfiguredStations()
{
    ConfiguredPoll &fallback = configuredPolls[AUTO_FALLBACK_POLL_SLOT];
    if (fallback.node && !autoFallback.nodeEnabled(fallback.node)) {
        fallback = ConfiguredPoll{};
        if (configuredPollActive == AUTO_FALLBACK_POLL_SLOT) configuredPollActive = -1;
    }
    const uint32_t now=millis();
    if(configuredPollActive<0) {
        for(uint8_t order=0;order<CONFIGURED_POLL_SLOTS;++order) {
            const uint8_t i=order==0?CONFIGURED_POLL_PERSISTENT_SLOTS:order==1?AUTO_FALLBACK_POLL_SLOT:order-2;
            auto &candidate=configuredPolls[i];
            if(!candidate.node||candidate.node==CC01_POLL_NODE||(!candidate.oneShot&&!candidate.intervalMinutes))continue;
            const uint32_t interval=uint32_t(candidate.intervalMinutes)*60000UL;
            if(!candidate.oneShot&&candidate.started&&Throttle::isWithinTimespanMs(candidate.lastPollMs,interval))continue;
            candidate.started=true;candidate.lastPollMs=now;candidate.attempts=0;candidate.successMask=0;candidate.finishedMask=0;candidate.result=0;
            const uint8_t mask=cca_v14_schedule::mask(static_cast<uint8_t>(candidate.mode));
            const bool coalesce=i!=CONFIGURED_POLL_PERSISTENT_SLOTS;
            if((mask&2)&&coalesce&&recentDm(candidate.node,true,now))candidate.successMask|=2;
            if((mask&1)&&coalesce&&static_cast<uint8_t>(candidate.mode)<3&&recentDm(candidate.node,false,now))candidate.successMask|=1;
            candidate.finishedMask=candidate.successMask;
            candidate.phase=nextPollPhase(mask&~candidate.finishedMask);
            if(candidate.phase==ConfiguredPollPhase::Done)candidate.result=4;
            configuredPollActive=static_cast<int8_t>(i);break;
        }
    }
    if(configuredPollActive<0)return;
    auto &poll=configuredPolls[configuredPollActive];
    if(poll.phase==ConfiguredPollPhase::Done) {
        if(poll.requester) {
            if(cc01HasDmSent&&Throttle::isWithinTimespanMs(cc01LastDmSendMs,CC01_DM_SPACING_MS))return;
            char message[201]={};
            const bool full=poll.successMask==cca_v14_schedule::mask(static_cast<uint8_t>(poll.mode));
            snprintf(message,sizeof(message),"RESULT !%08lx %s: %s%s",(unsigned long)poll.node,
                     full?"OK":poll.successMask?"PARTIAL":"TIMEOUT",poll.summary[0]?poll.summary:"No valid reply",
                     poll.successMask?"; queued to cloud":"");
            if(sendGatewayReply(poll.requester,poll.requesterChannel,message)) {
                cc01LastDmSendMs=now;cc01HasDmSent=true;
            }
        }
        if(poll.oneShot)poll=ConfiguredPoll{};
        configuredPollActive=-1;
        return;
    }
    if(cc01HasDmSent&&Throttle::isWithinTimespanMs(cc01LastDmSendMs,CC01_DM_SPACING_MS))return;
    const bool logger=poll.phase==ConfiguredPollPhase::Read||poll.phase==ConfiguredPollPhase::Ph;
    const uint32_t timeout=logger?125000UL:CC01_REPLY_TIMEOUT_MS;
    if(poll.attempts>0&&Throttle::isWithinTimespanMs(poll.requestMs,timeout))return;
    if(poll.attempts>=CC01_ATTEMPT_LIMIT) {
        appendPollSummary(poll,poll.phase==ConfiguredPollPhase::Water?"Ultrasonic missing":
            poll.phase==ConfiguredPollPhase::Ph?"pH missing":poll.phase==ConfiguredPollPhase::Battery?"Battery missing":
            poll.phase==ConfiguredPollPhase::Air?"Air missing":"HOBO missing");
        finishPollPhase(poll,false);return;
    }
    const char *command=poll.phase==ConfiguredPollPhase::Water?"WATER READ":
        poll.phase==ConfiguredPollPhase::Ph?"READ MX2501":
        poll.phase==ConfiguredPollPhase::Air?"AIR READ":
        static_cast<uint8_t>(poll.mode)>=3?"READ MX2001":"READ";
    const bool sent=poll.phase==ConfiguredPollPhase::Battery?sendBatteryRequest(poll):sendCc01Text(poll.node,command);
    if(sent) {
        ++poll.attempts;poll.requestMs=now;poll.result=1;
        cc01LastDmSendMs=now;cc01HasDmSent=true;
    }
}
void HoboHttpGatewayModule::noteAutomaticSensor(uint32_t node, cca_auto_fallback::Kind kind)
{
    if (!autoFallback.receivedAuto(node, kind, millis())) return;
    missingAutoRescue.cancel(node, kind, autoFallback);
    // A recovered automatic packet cancels an unsent fallback for exactly
    // this sensor, but never disables a different sensor on the same node.
    ConfiguredPoll &fallback = configuredPolls[AUTO_FALLBACK_POLL_SLOT];
    const ConfiguredPollMode mode = kind == cca_auto_fallback::Kind::Water ?
        ConfiguredPollMode::Water : kind == cca_auto_fallback::Kind::Mx2001 &&
        dualLevel(node) ?
        ConfiguredPollMode::Mx2001 : ConfiguredPollMode::Read;
    const ConfiguredPollMode sensorMode = kind == cca_auto_fallback::Kind::Mx2501 ?
        ConfiguredPollMode::Mx2501 : mode;
    if (fallback.node == node && fallback.mode == sensorMode) {
        fallback = ConfiguredPoll{};
        if (configuredPollActive == AUTO_FALLBACK_POLL_SLOT) configuredPollActive = -1;
    }
}
void HoboHttpGatewayModule::pollMissingAutomatic()
{
    const uint32_t now = millis();

    missingAutoRescue.observe(now, autoFallback);

    // Overdue sensors wait here while another LoRa job finishes.
    // Sensor jobs are dispatched ONE AT A TIME; up to three retries per job.
    if (configuredPolls[AUTO_FALLBACK_POLL_SLOT].node) return;
    const int index = missingAutoRescue.takeNext(autoFallback, now);
    if (index < 0) return;

    const auto &watch = autoFallback.watches[static_cast<size_t>(index)];
    ConfiguredPoll &rescue = configuredPolls[AUTO_FALLBACK_POLL_SLOT];
    rescue = ConfiguredPoll{};
    rescue.node = watch.node;
    rescue.mode = watch.kind == cca_auto_fallback::Kind::Water ? ConfiguredPollMode::Water :
        watch.kind == cca_auto_fallback::Kind::Mx2501 ? ConfiguredPollMode::Mx2501 :
        watch.kind == cca_auto_fallback::Kind::Mx2001 &&
        dualLevel(watch.node) ?
        ConfiguredPollMode::Mx2001 : ConfiguredPollMode::Read;
    rescue.oneShot = true;
    autoFallback.attemptedAt(static_cast<size_t>(index), now);
    ++autoFallbackQueued;
    LOG_INFO("CCA V19 missed-TX rescue node=0x%08lx kind=%u age=%lu sec",
             static_cast<unsigned long>(watch.node),
             static_cast<unsigned>(watch.kind),
             static_cast<unsigned long>((now - watch.lastAutoMs) / 1000UL));
    setIntervalFromNow(0);
}

void HoboHttpGatewayModule::handleCc01Reply(const meshtastic_MeshPacket &mp)
{
    ++cc01Replies;
    cc01LastReplyMs = millis(); cc01LastReplyPacket = mp.id;
    const size_t n = mp.decoded.payload.size;
    if (!n || n >= 240) { ++cc01Rejected; return; }
    char reply[241] = {};
    memcpy(reply, mp.decoded.payload.bytes, n);
    String normalized(reply); normalized.toUpperCase();
    if (normalized.indexOf("HOBO UNAVAILABLE") >= 0) {
        if (cc01Phase == Cc01Phase::Hobo && cc01HoboPending && cc01HoboAttempts) {
            ++cc01Rejected; // Unavailable sensor: diagnostic stays local, never POST to Neon.
            cc01HoboPending = false; cc01Phase = Cc01Phase::Done;
        }
        return;
    }
    if (normalized.startsWith("READ FAILED:") && normalized.indexOf("TIMEOUT")>=0) {
        if (cc01Phase == Cc01Phase::Water && cc01WaterPending && cc01WaterAttempts) {
            ++cc01Rejected; // Failed water read stays local.
        }
        // Still honor the 30s separation between retry attempts.
        return;
    }
    if (normalized.startsWith("HOBO READ FAILED")) {
        if (cc01Phase == Cc01Phase::Hobo && cc01HoboPending && cc01HoboAttempts)
            ++cc01Rejected; // Failed HOBO read stays local.
        return;
    }
    cca_cc01_dm::WaterReading water;
    cca_cc01_dm::HoboReading hobo;
    if (cca_cc01_dm::parseWaterRead(reply, water)) {
        UploadJob job = {};
        job.type = JobType::WATER_DISTANCE;
        fillCommon(job,mp); job.dmPollResult=true; ++cc01Parsed;
        job.distanceValid = true; job.stageCalibrated = true;
        job.distanceSensorType = 5;
        job.distanceMm = water.distanceMm;
        job.stageMm = static_cast<int32_t>(lroundf(water.stageFeet*304.8f));
        if (uploadQueue.enqueue(job, 0)) {
            ++cc01Queued;
            cc01HaveStage = true;
            cc01LastStageFt = water.stageFeet; cc01LastStageMs = millis();
            const bool fast = water.stageFeet > 0.75f;
            if (fast != cc01FastMode) cc01FastMode = fast; // In-memory diagnostic only
            if (cc01Phase == Cc01Phase::Water && cc01WaterPending) {
                cc01WaterPending = false;
                cc01Phase = cc01HoboPending && cc01HoboEnabled ? Cc01Phase::Hobo : Cc01Phase::Done;
            }
            setIntervalFromNow(0);
        } else ++cc01QueueFull;
    } else if (cca_cc01_dm::parseHoboRead(reply,hobo)) {
        UploadJob job = {};
        job.type = JobType::MX2001;
        fillCommon(job,mp); job.dmPollResult=true; ++cc01Parsed;
        job.waterLevelFt = hobo.levelFeet;
        job.temperatureF = hobo.temperatureF;
        job.temperatureC = (hobo.temperatureF-32.0f)*(5.0f/9.0f);
        job.bleRssi = static_cast<int8_t>(hobo.bleRssi);
        snprintf(job.loggerMac,sizeof(job.loggerMac),"%s",hobo.mac);
        snprintf(job.loggerModel,sizeof(job.loggerModel),"MX2001");
        if (uploadQueue.enqueue(job,0)) {
            ++cc01Queued;
            if (cc01Phase == Cc01Phase::Hobo && cc01HoboPending) {
                cc01HoboPending=false; cc01Phase=Cc01Phase::Done;
            }
            setIntervalFromNow(0);
        } else ++cc01QueueFull;
    } else {
        ++cc01Rejected;
        LOG_WARN("CCA CC01 reply rejected: %u bytes", static_cast<unsigned>(n));
    }
}

void HoboHttpGatewayModule::handleMathesonReply(const meshtastic_MeshPacket &mp)
{
    ++mathesonReplies;
    mathesonLastReplyMs = millis();
    const size_t n = mp.decoded.payload.size;
    if (!n || n >= 240) { ++mathesonRejected; return; }
    char reply[241] = {};
    memcpy(reply, mp.decoded.payload.bytes, n);
    String normalized(reply); normalized.toUpperCase();
    if (normalized.indexOf("HOBO UNAVAILABLE") >= 0) {
        if (mathesonPhase == MathesonPhase::Hobo && mathesonHoboPending) {
            ++mathesonRejected; // Failed Matheson read stays local.
            mathesonHoboPending = false;
            mathesonPhase = MathesonPhase::Done;
        }
        return;
    }
    cca_cc01_dm::HoboReading hobo;
    if (!cca_cc01_dm::parseHoboRead(reply, hobo)) { ++mathesonRejected; return; }

    UploadJob job = {};
    job.type = JobType::MX2001;
    fillCommon(job, mp);
    job.dmPollResult = true;
    job.waterLevelFt = hobo.levelFeet;
    job.temperatureF = hobo.temperatureF;
    job.temperatureC = (hobo.temperatureF - 32.0f) * (5.0f / 9.0f);
    job.bleRssi = static_cast<int8_t>(hobo.bleRssi);
    snprintf(job.loggerMac, sizeof(job.loggerMac), "%s", hobo.mac);
    snprintf(job.loggerModel, sizeof(job.loggerModel), "MX2001");
    if (!uploadQueue.enqueue(job, 0)) { ++cc01QueueFull; return; }
    ++mathesonParsed;
    ++mathesonQueued;
    mathesonHoboPending = false;
    mathesonPhase = MathesonPhase::Done;
    setIntervalFromNow(0);
}
bool HoboHttpGatewayModule::queuePhDm(const meshtastic_MeshPacket &mp,const char *reply)
{
    if(getFrom(&mp)!=PACK_CREEK_POLL_NODE && getFrom(&mp)!=MILL_CREEK_POLL_NODE && getFrom(&mp)!=CASTLE_VALLEY1_POLL_NODE && getFrom(&mp)!=CASTLE_VALLEY3_POLL_NODE)return false;
    cca_ph1::Reading v={};
    if(!cca_cc01_dm::parsePhRead(reply,v))return false;
    // PC/MC are watershed stations; automatic and manual PH1 share Neon.
    // Never let the companion pH traffic fill the ordinary legacy queue.
    if(uploadQueue.numUsed()>=UPLOAD_QUEUE_SIZE-8)return false;
    UploadJob job={};fillCommon(job,mp);job.type=JobType::MX2501;job.dmPollResult=true;job.cloudOnly=false;job.phReading=v;
    return uploadQueue.enqueue(job,0);
}
void HoboHttpGatewayModule::handleConfiguredPollReply(const meshtastic_MeshPacket &mp)
{
    if (!isConfiguredPollReply(getFrom(&mp))) return;
    ++configuredPollReplies;
    const size_t n = mp.decoded.payload.size;
    if (!n || n >= 240) { ++configuredPollRejected; return; }
    char reply[241] = {};
    memcpy(reply, mp.decoded.payload.bytes, n);
    ConfiguredPoll &poll = configuredPolls[configuredPollActive];
    if (!poll.attempts) return; // Retain R12 acceptance of delayed same-target replies while the slot is active.
    String normalized(reply); normalized.toUpperCase();
    if (normalized.indexOf("HOBO UNAVAILABLE") >= 0) {
        // The station was unreachable. Log locally; never wake Neon to report a failed DM.
        ++configuredPollRejected;
        // A failed sensor does not cancel other requested sensors.
        poll.result=3;
        poll.finishedMask|=poll.phase==ConfiguredPollPhase::Water?2:poll.phase==ConfiguredPollPhase::Ph?4:1;
        const uint8_t remaining=cca_v14_schedule::mask(static_cast<uint8_t>(poll.mode)) & ~poll.finishedMask;
        poll.phase=(remaining&2)?ConfiguredPollPhase::Water:(remaining&1)?ConfiguredPollPhase::Read:(remaining&4)?ConfiguredPollPhase::Ph:ConfiguredPollPhase::Done;
        poll.attempts=0;
        return;
    }
    if (normalized.startsWith("READ FAILED:")) {
        // Preserve the retry timer and wait for the bounded re-request.
        return;
    }

    cca_cc01_dm::WaterReading water;
    cca_cc01_dm::HoboReading hobo;
    cca_cc01_dm::HoboTemperatureReading hoboTemp;
    UploadJob job = {};
    const ConfiguredPollPhase originalPhase = poll.phase;
    const bool cv1Mx2001Rescue = poll.node == CASTLE_VALLEY1_POLL_NODE && configuredPollActive == AUTO_FALLBACK_POLL_SLOT;
    if (poll.phase==ConfiguredPollPhase::Ph ||
        (!cv1Mx2001Rescue && poll.phase==ConfiguredPollPhase::Read && poll.mode==ConfiguredPollMode::Read && strncmp(reply,"MX2501\n",7)==0)) {
        if (!queuePhDm(mp,reply)) { ++configuredPollRejected; return; }
        const uint8_t bit=poll.phase==ConfiguredPollPhase::Ph?4:1;
        poll.successMask|=bit;poll.finishedMask|=bit;
        const uint8_t remaining=cca_v14_schedule::mask(static_cast<uint8_t>(poll.mode)) & ~poll.finishedMask;
        poll.phase=(remaining&2)?ConfiguredPollPhase::Water:(remaining&1)?ConfiguredPollPhase::Read:(remaining&4)?ConfiguredPollPhase::Ph:ConfiguredPollPhase::Done;
        poll.attempts=0;
        poll.lastReplyMs=millis();poll.hasReply=true;
        poll.result=(poll.phase==ConfiguredPollPhase::Done && poll.successMask!=cca_v14_schedule::mask(static_cast<uint8_t>(poll.mode)))?3:2;
        ++configuredPollParsed;++configuredPollQueued;setIntervalFromNow(0);return;
    }
    const bool dyp = getFrom(&mp) == CASTLE_VALLEY2_POLL_NODE;
    if (poll.phase == ConfiguredPollPhase::Water && (dyp ? cca_cc01_dm::parseRawDypRead(reply, water) : cca_cc01_dm::parseWaterRead(reply, water))) {
        job.type = JobType::WATER_DISTANCE;
        fillCommon(job, mp);
        job.dmPollResult = true;
        job.distanceValid = true;
        if(dyp) job.cloudOnly = true; // Castle Valley 2 remains in monitor D1.
        job.stageCalibrated = !dyp;
        job.distanceSensorType = dyp ? 6 : getFrom(&mp) == CC01_POLL_NODE ? 5 :
            getFrom(&mp) == PACK_CREEK_POLL_NODE ? 3 : 0;
        job.distanceMm = water.distanceMm;
        job.stageMm = static_cast<int32_t>(lroundf(water.stageFeet * 304.8f));
        // Advance only after successful queue admission.
    } else if (poll.phase == ConfiguredPollPhase::Read && cca_cc01_dm::parseHoboRead(reply, hobo)) {
        // A temperature-only station can carry an MX2001 despite having no
        // groundwater stage configured on its station dashboard. Preserve
        // its rescue temperature as environmental telemetry in that case.
        bool temperatureOnly = false;
        {
            for (const auto &watch : autoFallback.watches) {
                if (watch.node == getFrom(&mp) && watch.kind == cca_auto_fallback::Kind::Temperature) {
                    temperatureOnly = true;
                    break;
                }
            }
        }
        // CV3's MX2001 mode carries water level as well as temperature.
        // Other temperature-only relays keep their established environmental route.
        job.type = temperatureOnly && getFrom(&mp) != CASTLE_VALLEY3_POLL_NODE ? JobType::ENVIRONMENT : JobType::MX2001;
        fillCommon(job, mp);
        job.dmPollResult = true;
        job.waterLevelFt = hobo.levelFeet;
        job.temperatureF = hobo.temperatureF;
        job.temperatureC = (hobo.temperatureF - 32.0f) * (5.0f / 9.0f);
        job.bleRssi = static_cast<int8_t>(hobo.bleRssi);
        snprintf(job.loggerMac, sizeof(job.loggerMac), "%s", hobo.mac);
        snprintf(job.loggerModel, sizeof(job.loggerModel), "MX2001");
    } else if (poll.phase == ConfiguredPollPhase::Read && static_cast<uint8_t>(poll.mode)<3 && cca_cc01_dm::parseHoboTemperatureRead(reply, hoboTemp)) {
        job.type = JobType::ENVIRONMENT;
        fillCommon(job, mp);
        job.dmPollResult = true;
        job.temperatureC = (hoboTemp.temperatureF - 32.0f) * (5.0f / 9.0f);
    } else {
        ++configuredPollRejected;
        LOG_WARN("CCA configured poll reply rejected: node=0x%08lx bytes=%u",
                 static_cast<unsigned long>(getFrom(&mp)), static_cast<unsigned>(n));
        return;
    }
    if (!(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job, 0)) {
        ++cc01QueueFull;
        return;
    }
    const bool wasWater=originalPhase==ConfiguredPollPhase::Water;
    poll.successMask|=wasWater?2:1;
    poll.finishedMask|=wasWater?2:1;
    const uint8_t remaining=cca_v14_schedule::mask(static_cast<uint8_t>(poll.mode)) & ~poll.finishedMask;
        poll.phase=(remaining&2)?ConfiguredPollPhase::Water:(remaining&1)?ConfiguredPollPhase::Read:(remaining&4)?ConfiguredPollPhase::Ph:ConfiguredPollPhase::Done;
        poll.attempts=0;
    poll.lastReplyMs=millis();poll.hasReply=true;
    poll.result=(poll.phase==ConfiguredPollPhase::Done &&
        (poll.successMask&cca_v14_schedule::mask(static_cast<uint8_t>(poll.mode)))!=cca_v14_schedule::mask(static_cast<uint8_t>(poll.mode)))?3:2;
    recordRecentDm(poll.node,wasWater,poll.lastReplyMs);
    if (configuredPollActive == AUTO_FALLBACK_POLL_SLOT) ++autoFallbackReplies;
    ++configuredPollParsed;
    ++configuredPollQueued;
    setIntervalFromNow(0);
}

void HoboHttpGatewayModule::handleManualSensorReply(const meshtastic_MeshPacket &mp)
{
    // Manual app-generated READ DMs bypass pollConfiguredStations() and
    // therefore have no active poll slot. Admit only known monitored sources,
    // exact addressed-to-gateway DMs, and valid sensor-response formats.
    if (!nodeDB || mp.to != nodeDB->getNodeNum() ||
        !(mp.pki_encrypted ? mp.channel == 0 : mp.channel == CC01_LONGFAST_CHANNEL))
        return;
    const uint32_t source = getFrom(&mp);
    bool hasLevel = false, hasWater = false, temperatureOnly = false;
    for (const auto &watch : autoFallback.watches) {
        if (watch.node != source) continue;
        if (watch.kind == cca_auto_fallback::Kind::Mx2001) hasLevel = true;
        if (watch.kind == cca_auto_fallback::Kind::Water) hasWater = true;
        if (watch.kind == cca_auto_fallback::Kind::Temperature) temperatureOnly = true;
    }
    // CV3 retains a temperature fallback watch, but its assigned primary
    // logger is now an MX2001. Preserve stage in unsolicited READ ALL replies.
    if (source == CASTLE_VALLEY3_POLL_NODE) hasLevel = true;
    if (!hasLevel && !hasWater && !temperatureOnly) return;
    ++manualDmReceived;
    const size_t size = mp.decoded.payload.size;
    if (!size || size >= 240) { ++manualDmRejected; return; }
    char reply[241] = {};
    memcpy(reply, mp.decoded.payload.bytes, size);
    cca_cc01_dm::HoboReading hobo;
    cca_cc01_dm::HoboTemperatureReading temp;
    cca_cc01_dm::WaterReading water;
    UploadJob job = {};
    if (strncmp(reply,"MX2501\n",7)==0) {
        if(queuePhDm(mp,reply)){++manualDmQueued;setIntervalFromNow(0);}else ++manualDmRejected;
        return;
    }
    if ((hasLevel || temperatureOnly) && cca_cc01_dm::parseHoboRead(reply, hobo)) {
        job.type = hasLevel ? JobType::MX2001 : JobType::ENVIRONMENT;
        job.waterLevelFt = hobo.levelFeet;
        job.temperatureF = hobo.temperatureF;
        job.temperatureC = (hobo.temperatureF - 32.0f) * (5.0f / 9.0f);
        job.bleRssi = static_cast<int8_t>(hobo.bleRssi);
        snprintf(job.loggerMac, sizeof(job.loggerMac), "%s", hobo.mac);
        snprintf(job.loggerModel, sizeof(job.loggerModel), "MX2001");
    } else if (hasWater && cca_cc01_dm::parseWaterRead(reply, water)) {
        job.type = JobType::WATER_DISTANCE;
        job.distanceValid = true;
        job.stageCalibrated = true;
        job.distanceSensorType = source == CC01_POLL_NODE ? 5 :
                                 source == PACK_CREEK_POLL_NODE ? 3 : 0;
        job.distanceMm = water.distanceMm;
        job.stageMm = static_cast<int32_t>(lroundf(water.stageFeet * 304.8f));
    } else if (temperatureOnly && cca_cc01_dm::parseHoboTemperatureRead(reply, temp)) {
        job.type = JobType::ENVIRONMENT;
        job.temperatureF = temp.temperatureF;
        job.temperatureC = (temp.temperatureF - 32.0f) * (5.0f / 9.0f);
        job.bleRssi = static_cast<int8_t>(temp.bleRssi);
    } else {
        ++manualDmRejected; // Includes HOBO unavailable, timeouts, and chat.
        return;
    }
    fillCommon(job, mp); // Original remote node and packet ID for dedupe.
    job.dmPollResult = true; // Label as heltec_dm; never refresh AUTO clock.
    if (!uploadQueue.enqueue(job, 0)) { ++cc01QueueFull; return; }
    ++manualDmQueued;
    setIntervalFromNow(0);
}
void HoboHttpGatewayModule::handleCc01ControlDm(const meshtastic_MeshPacket &mp)
{
    const size_t n = mp.decoded.payload.size;
    if (!n || n > 120) return;
    char command[121] = {};
    memcpy(command, mp.decoded.payload.bytes, n);
    String text(command);
    text.trim();
    text.toUpperCase();
    const uint32_t sender = getFrom(&mp);
#if defined(HELTEC_V4)
    // Match the existing any-radio gateway-control trust model. Only a valid
    // decoded direct message on PKI or LongFast may request a restart.
    if (cca_gateway_reboot::isCommand(mp.decoded.payload.bytes, n)) {
        const bool direct = nodeDB && mp.to == nodeDB->getNodeNum() && sender != 0 && sender != nodeDB->getNodeNum();
        if (!cca_gateway_reboot::authorized(direct, mp.pki_encrypted, mp.channel))
            return;
        if (rebootAtMsec != 0) {
            sendCc01Text(sender, "REBOOT already scheduled.");
            return;
        }
        sendCc01Text(sender, "REBOOT accepted; restarting in 20 seconds.");
        esp32FieldDiagEvent(5, 2, sender);
        rebootAtMsec = millis() + 20000UL;
        if (rebootAtMsec == 0) rebootAtMsec = 1;
        LOG_WARN("CCA V13: authorized REBOOT DM; restarting in 20 seconds");
        return;
    }
#endif
    // V14 control messages use the same decoded direct PKI/LongFast trust boundary.
#if defined(HELTEC_V4_OLED)
    if(handleAirQualityDm(text,sender,mp.channel))return;
#endif
    if(text=="HELP") {
        sendGatewayReply(sender,mp.channel,"V20: DIAG, STATUS, SYNC; AUTO DM <station> <interval|OFF>; DM STATUS <station>; POLL <station> [READ|TEMP|WATER|BOTH|MX2001|MX2501|HOBO|ALL]; SCHED STATUS");
        return;
    }
    if(text=="DIAG"||text=="CRASHLOG"||text.startsWith("DIAG ")||text.startsWith("CRASHLOG ")) {
        const int space=text.indexOf(' ');String arg=space<0?String(""):text.substring(space+1);arg.trim();
        if(arg=="3"){sendGatewayReply(sender,mp.channel,"DIAG now has two pages. Full retained trace: Cloudflare dashboard.");return;}
        if(arg.length()&&arg!="1"&&arg!="2"){sendGatewayReply(sender,mp.channel,"Use DIAG, DIAG 1 or DIAG 2.");return;}
        const uint8_t page=arg=="1"?1:arg=="2"?2:0;
        if(!queueGatewayDiag(sender,mp.channel,diagnosticSnapshot(),page))
            sendGatewayReply(sender,mp.channel,"DIAG busy; retry in 10s.");
        else CcaCloudRemote::requestHealth();
        return;
    }
    if(text=="STATUS"||text=="NET"||text=="MEM") {
        const auto s=diagnosticSnapshot();char out[cca_v14_diag::CAPACITY]={};
        if(text=="STATUS")cca_v14_diag::page1(s,out,sizeof(out));
        else if(text=="MEM")cca_v14_diag::page2(s,out,sizeof(out));
        else snprintf(out,sizeof(out),"NET V14 IP%d RSSI%d cfg%lu HTTP config%d health%d legacy%d probe%d q%lu; last TLS%d errno%d",
             s.ip?1:0,s.rssi,(unsigned long)s.config,s.configHttp,s.healthHttp,s.legacyHttp,s.probeHttp,(unsigned long)s.queue,s.tlsError,s.socketError);
        sendGatewayReply(sender,mp.channel,out);return;
    }
    if(text=="SYNC") {
        const bool ok=CcaCloudRemote::requestSync();
        if(ok)CcaCloudRemote::requestHealth();
        sendGatewayReply(sender,mp.channel,ok?"Config sync queued; subject to Wi-Fi/retry gate.":"SYNC pending or cooldown (60s).");return;
    }
    if(text=="SCHED"||text=="SCHED STATUS") {
        sendGatewayReply(sender,mp.channel,scheduledStatusText().c_str());return;
    }
    if(text.startsWith("SCHED ")) {
        String request=text.substring(6);request.trim();
        const int sp=request.indexOf(' ');
        if(sp!=1||request[0]<'1'||request[0]>'4') {sendGatewayReply(sender,mp.channel,"SCHED <1-4> <station> <interval> READ|WATER|BOTH|MX2001|MX2501|HOBO|ALL, or OFF");return;}
        const uint8_t slot=uint8_t(request[0]-'1');request=request.substring(2);request.trim();
        cca_v14_schedule::Slot value;
        if(request!="OFF") {
            String mode=popPollToken(request),interval=popPollToken(request);
            uint16_t mins=0;
            if(interval=="15MIN"||interval=="15M")mins=15;
            else if(interval=="30MIN"||interval=="30M")mins=30;
            else if(interval=="45MIN"||interval=="45M")mins=45;
            else if(interval=="1HR"||interval=="1H"||interval=="60MIN")mins=60;
            else if(interval=="3HR"||interval=="3H"||interval=="180MIN")mins=180;
            else if(interval=="6HR"||interval=="6H"||interval=="360MIN")mins=360;
            else if(interval=="12HR"||interval=="12H"||interval=="720MIN")mins=720;
            else if(interval=="24HR"||interval=="24H"||interval=="1440MIN")mins=1440;
            const uint32_t node=pollNodeForName(request);
            if(!node||!mins||(mode!="READ"&&mode!="TEMP"&&mode!="MXTEMP"&&mode!="WATER"&&mode!="BOTH"&&mode!="MX2001"&&mode!="MX2501"&&mode!="HOBO"&&mode!="ALL")) {
                sendGatewayReply(sender,mp.channel,"Invalid station, interval or mode. Try SCHED 1 MILL 3HR READ.");return;
            }
            value={node,mins,static_cast<uint8_t>(mode=="READ"||mode=="TEMP"||mode=="MXTEMP"?0:mode=="WATER"?1:mode=="BOTH"?2:mode=="MX2001"?3:mode=="MX2501"?4:mode=="HOBO"?5:6),0};
        }
        const bool ok=queueScheduleEdit(slot,value);
        sendGatewayReply(sender,mp.channel,ok?"SCHED change queued; applies when active radio job finishes. See SCHED STATUS.":"SCHED rejected: busy, unsupported mode or duplicate sensor.");
        if(ok)setIntervalFromNow(0);return;
    }
    if(text.startsWith("DM STATUS ")) {
        String name=text.substring(10);name.trim();uint32_t node=pollNodeForName(name);
        String out="DM !"+String(node,HEX);
        const uint32_t now=millis();bool found=false;
        for(size_t i=0;i<autoFallback.watches.size();++i) {
            const auto &w=autoFallback.watches[i];if(w.node!=node)continue;found=true;
            out+="\n"+String(w.kind==cca_auto_fallback::Kind::Water?"W":w.kind==cca_auto_fallback::Kind::Mx2501?"P":"R")+" "+(autoFallback.isEnabled(i)?"ON ":"OFF ")+String(autoFallback.intervalMinutes(i))+"m";
            out+=" A:"+(w.lastAutoMs?String((now-w.lastAutoMs)/1000UL):String("-"));
            out+=" Q:"+(w.attempted?String((now-w.lastAttemptMs)/1000UL):String("-"));
            out+=" R:"+(recentDmValid[i]?String((now-recentDmMs[i])/1000UL):String("-"));
        }
        if(!found)out="DM STATUS: unknown station";else out+=" ages sec";
        sendGatewayReply(sender,mp.channel,out.c_str());return;
    }
    // Deliberately accept gateway control DMs from ANY radio with a
    // correctly addressed, decoded PKI or LongFast message. This is an
    // operator-requested trust model; no stored sender allowlist is used.

    // V9 presets enable five stations; others must be enabled via direct DM.
    // Only real AUTO sensor packets reset the saved-interval deadline.
    if (text.startsWith("AUTO DM ")) {
        String request = text.substring(8);
        request.trim();
        if (request == "STATUS") {
            String reply = "AUTO DM missed-TX. Enabled:";
            uint32_t enabledStations = 0;
            for (size_t i = 0; i < autoFallback.watches.size(); ++i) {
                const uint32_t node = autoFallback.watches[i].node;
                bool earlier = false;
                for (size_t j = 0; j < i; ++j)
                    if (autoFallback.watches[j].node == node) earlier = true;
                if (earlier || !autoFallback.nodeEnabled(node)) continue;
                ++enabledStations;
                reply += " !" + String(node, HEX) + "=" +
                         String(autoFallback.nodeIntervalMinutes(node)) + "m";
            }
            if (!enabledStations) reply += " none";
            sendCc01Text(sender, reply.c_str());
            return;
        }
        if (request == "OFF") {
            autoFallback.pauseAll();
            missingAutoRescue.clearPending();
            ConfiguredPoll &rescue = configuredPolls[AUTO_FALLBACK_POLL_SLOT];
            rescue = ConfiguredPoll{};
            if (configuredPollActive == AUTO_FALLBACK_POLL_SLOT) configuredPollActive = -1;
            persistCc01Settings();
            sendCc01Text(sender, "AUTO DM all OFF. Automatic telemetry unaffected.");
            return;
        }

        String intervalText = popPollToken(request);
        uint16_t minutes = 0;
        const bool disable = intervalText == "OFF";
        if (intervalText == "15MIN" || intervalText == "15M" || intervalText == "15MINUTES") minutes = 15;
        else if (intervalText == "30MIN" || intervalText == "30M" || intervalText == "30MINUTES") minutes = 30;
        else if (intervalText == "45MIN" || intervalText == "45M" || intervalText == "45MINUTES") minutes = 45;
        else if (intervalText == "1HR" || intervalText == "1H" || intervalText == "60MIN") minutes = 60;
        else if (intervalText == "6HR" || intervalText == "6H" || intervalText == "360MIN") minutes = 360;
        else if (intervalText == "12HR" || intervalText == "12H" || intervalText == "720MIN") minutes = 720;
        else if (intervalText == "24HR" || intervalText == "24H" || intervalText == "1440MIN") minutes = 1440;
        if (!disable && !minutes) {
            sendCc01Text(sender, "Use AUTO DM <station> 15MIN|30MIN|45MIN|1HR|6HR|12HR|24HR|OFF");
            return;
        }
        const uint32_t node = pollNodeForName(request);
        if (!node || !autoFallback.isKnownNode(node)) {
            sendCc01Text(sender, "AUTO DM: unknown sensor station or invalid node");
            return;
        }
        // A changed interval starts a fresh expected-transmission deadline.
        missingAutoRescue.cancelNode(node, autoFallback);
        if (disable) {
            autoFallback.setNodeEnabled(node, false);
        } else {
            autoFallback.enabled = true;
            autoFallback.setNodeEnabled(node, true);
            autoFallback.setNodeIntervalMinutes(node, minutes);
            autoFallback.armNode(node, millis());
        }
        ConfiguredPoll &rescue = configuredPolls[AUTO_FALLBACK_POLL_SLOT];
        if (rescue.node == node) {
            rescue = ConfiguredPoll{};
            if (configuredPollActive == AUTO_FALLBACK_POLL_SLOT) configuredPollActive = -1;
        }
        persistCc01Settings();
        const String reply = String("AUTO DM !") + String(node, HEX) +
                             (disable ? " OFF; auto only." :
                              " ON; poll after " + String(minutes) + "m without AUTO, no clock slots.");
        sendCc01Text(sender, reply.c_str());
        return;
    }

    // One-time manual test remains available. No recurring POLL schedules.
    if (text.startsWith("POLL ")) {
        String target = text.substring(5);
        target.trim();
        ConfiguredPollMode mode = ConfiguredPollMode::Read;
        String last = popPollToken(target);
        if (last == "ALL" && target.endsWith(" READ")) {
            // Match the station's familiar READ ALL spelling for both HOBOs.
            // Plain ALL keeps its existing all-sensors meaning.
            target.remove(target.length() - 5);
            mode = ConfiguredPollMode::AllHobo;
        } else if (last == "WATER" || last == "READ" || last == "TEMP" || last == "MXTEMP" || last == "BOTH" || last == "MX2001" || last == "MX2501" || last == "HOBO" || last == "ALL") {
            mode = last == "WATER" ? ConfiguredPollMode::Water :
                   last == "BOTH" ? ConfiguredPollMode::Both : last == "MX2001" ? ConfiguredPollMode::Mx2001 :
                   last == "MX2501" ? ConfiguredPollMode::Mx2501 : last == "HOBO" ? ConfiguredPollMode::AllHobo :
                   last == "ALL" ? ConfiguredPollMode::AllSensors : ConfiguredPollMode::Read;
        } else {
            target = text.substring(5);
            target.trim();
        }
        const uint32_t node = pollNodeForName(target);
        if (!node || !autoFallback.isKnownNode(node) ||
            !cca_v14_schedule::valid(cca_v14_schedule::Slot{node,60,static_cast<uint8_t>(mode),0})) {
            sendGatewayReply(sender, mp.channel, "Use POLL <station> [READ|TEMP|WATER|BOTH|MX2001|MX2501|HOBO|ALL]");
            return;
        }
        ConfiguredPoll &manual = configuredPolls[CONFIGURED_POLL_PERSISTENT_SLOTS];
        if (manual.node || configuredPollActive == CONFIGURED_POLL_PERSISTENT_SLOTS) {
            sendGatewayReply(sender, mp.channel, "Manual poll busy; retry when current request finishes.");
            return;
        }
        manual = ConfiguredPoll{};
        manual.node = node;
        manual.mode = mode;
        manual.oneShot = true;
        sendGatewayReply(sender, mp.channel, "One-time manual sensor read queued. Check the station dashboard for results.");
        return;
    }
    sendCc01Text(sender, "Use AUTO DM <station> 15MIN|30MIN|1HR|24HR|OFF, AUTO DM STATUS");
}
#endif
