#pragma once
#include <stdint.h>
#include "FishlakeAlarmInput.h"
namespace fishlake {
class AnalogAlarm {
public:
    static constexpr uint16_t LOW_MV=1800,HIGH_MV=2500;
    struct Settings {
        uint32_t low=LOW_MV, high=HIGH_MV, fault=0, hold=10000;
        bool valid() const { return low>=100 && low<high && high<=3600 && high-low>=100 &&
            (fault==0 || (fault>=50 && fault+100<=low)) && hold>=1000 && hold<=60000; }
    };
    Settings settings;
    bool faultPending=false, faultConfirmed=false;
    uint32_t faultEvidence=0;
    void configure(const Settings &s) {
        settings=s; count=0;pos=0;sum=0;decision=UNRESOLVED;
        faultPending=false;faultConfirmed=false;faultEvidence=0;
    }
    static constexpr uint8_t N=40;
    static constexpr uint32_t MAX_GAP_MS=1000;
    static constexpr uint32_t MAX_EVIDENCE_MS=50;
    enum Decision : uint8_t { UNRESOLVED, INACTIVE, ACTIVE };
    Decision decision=UNRESOLVED;
    uint16_t latest=0,average=0,minimum=0,maximum=0;
    uint8_t count=0;
    uint32_t lastSample=0,maxGap=0,gapResets=0;
    static uint16_t toMv(uint32_t code){
        if(code>1023)code=1023;
        return uint16_t((code*3600UL+512)/1024);
    }
    Decision sample(uint32_t now,uint16_t mv){
        const uint32_t dt=count?now-lastSample:0;
        if(count){
            const uint32_t gap=dt;
            if(gap>maxGap)maxGap=gap;
            if(gap>MAX_GAP_MS){
                count=0;pos=0;sum=0;decision=UNRESOLVED;++gapResets;
                faultPending=false;faultConfirmed=false;faultEvidence=0;
            }
        }
        lastSample=now;latest=mv;
        if(count==N)sum-=values[pos];else ++count;
        values[pos]=mv;sum+=mv;pos=(pos+1)%N;
        average=uint16_t((sum+count/2)/count);
        minimum=maximum=values[0];
        for(uint8_t i=1;i<count;++i){
            if(values[i]<minimum)minimum=values[i];
            if(values[i]>maximum)maximum=values[i];
        }
        if(count==N){
            if(settings.fault && average<settings.fault){
                if(!faultPending)faultEvidence=0;
                else if(faultEvidence<settings.hold)faultEvidence+=dt>MAX_EVIDENCE_MS?MAX_EVIDENCE_MS:dt;
                faultPending=true;faultConfirmed=faultEvidence>=settings.hold;
                decision=UNRESOLVED;
            } else {
                faultPending=false;faultConfirmed=false;faultEvidence=0;
                if(average<=settings.low)decision=ACTIVE;
                else if(average>=settings.high)decision=INACTIVE;
            }
        }
        return decision;
    }
    bool fresh(uint32_t now) const {
        return count==N && uint32_t(now-lastSample)<=MAX_GAP_MS;
    }
private:
    uint16_t values[N]={};
    uint32_t sum=0;
    uint8_t pos=0;
};
// Analog decisions are already filtered and hysteretic. Unlike the RAK's
// raw AC pulse detector, tolerate scheduler jitter, but never credit a long
// unsampled interval as continuous alarm/clear evidence.
class AnalogQualifier {
public:
    AlarmInput::State state=AlarmInput::UNKNOWN;
    bool rawActive=false;
    uint32_t transitions=0;
    bool sample(uint32_t now,AnalogAlarm::Decision d){
        const auto old=state;
        const uint32_t dt=now-last;
        const bool gap=started && dt>AnalogAlarm::MAX_GAP_MS;
        if(gap || d==AnalogAlarm::UNRESOLVED){
            state=AlarmInput::UNKNOWN;
            started=false;elapsed=0;previous=AnalogAlarm::UNRESOLVED;
        }
        rawActive=d==AnalogAlarm::ACTIVE;
        if(d!=AnalogAlarm::UNRESOLVED){
            if(!started || previous!=d){elapsed=0;}
            else if(elapsed<AlarmInput::CLEAR_MS){
                elapsed+=dt>AnalogAlarm::MAX_EVIDENCE_MS?AnalogAlarm::MAX_EVIDENCE_MS:dt;
            }
            started=true;previous=d;last=now;
            if(d==AnalogAlarm::ACTIVE && elapsed>=AlarmInput::ASSERT_MS)state=AlarmInput::ALARM;
            if(d==AnalogAlarm::INACTIVE && elapsed>=AlarmInput::CLEAR_MS)state=AlarmInput::NORMAL;
        }
        if(old!=state){++transitions;return true;}
        return false;
    }
    const char *name() const {
        return state==AlarmInput::ALARM?"ALARM":state==AlarmInput::NORMAL?"NORMAL":"UNKNOWN";
    }
private:
    bool started=false;
    AnalogAlarm::Decision previous=AnalogAlarm::UNRESOLVED;
    uint32_t last=0,elapsed=0;
};
}
