#include "FishlakeAnalogInput.h"
#include "FishlakeAlarmInput.h"
#include <cassert>
using fishlake::AnalogAlarm;
using fishlake::AlarmInput;
using fishlake::AnalogQualifier;
static void step(AnalogAlarm &v,AnalogQualifier &a,uint32_t t,uint16_t mv){
    a.sample(t,v.sample(t,mv));
}
int main(){
    assert(AnalogAlarm::toMv(313)==1100);
    assert(AnalogAlarm::toMv(939)==3301);
    AnalogAlarm v;AnalogQualifier a;
    for(uint32_t t=0;t<2200;t+=5)step(v,a,t,3300);
    assert(a.state==AlarmInput::NORMAL&&v.average==3300);
    for(uint32_t t=2200;t<3000;t+=5)step(v,a,t,1100);
    assert(a.state==AlarmInput::ALARM&&v.average==1100);
    for(uint32_t t=3000;t<3300;t+=5)step(v,a,t,2100);
    assert(a.state==AlarmInput::ALARM&&v.decision==AnalogAlarm::ACTIVE);
    for(uint32_t t=3300;t<5300;t+=5)step(v,a,t,3300);
    assert(a.state==AlarmInput::ALARM);
    for(uint32_t t=5300;t<5600;t+=5)step(v,a,t,3300);
    assert(a.state==AlarmInput::NORMAL);
    for(uint32_t t=5600;t<5900;t+=5)step(v,a,t,2100);
    assert(a.state==AlarmInput::NORMAL&&v.decision==AnalogAlarm::INACTIVE);
    for(uint32_t t=5900;t<6800;t+=5)step(v,a,t,(t%15)==0?3300:0);
    assert(a.state==AlarmInput::ALARM&&v.minimum==0&&v.maximum==3300);
    step(v,a,8000,2100);assert(a.state==AlarmInput::UNKNOWN&&v.count==1);
    for(uint32_t t=8005;t<8500;t+=5)step(v,a,t,2100);
    assert(a.state==AlarmInput::UNKNOWN&&v.decision==AnalogAlarm::UNRESOLVED);
    AnalogAlarm z;AnalogQualifier az;
    for(uint32_t t=0;t<190;t+=5)step(z,az,t,1100);
    assert(az.state==AlarmInput::UNKNOWN);
    for(uint32_t t=190;t<600;t+=5)step(z,az,t,1100);
    assert(az.state==AlarmInput::ALARM);
    AnalogAlarm wrap;AnalogQualifier wa;
    for(uint32_t i=0;i<700;i+=5)step(wrap,wa,UINT32_MAX-100+i,1100);
    assert(wa.state==AlarmInput::ALARM);
    // Reproduce repeated scheduler interruptions that previously invalidated every window.
    AnalogAlarm j;AnalogQualifier ja;
    uint32_t tm=0;
    for(unsigned i=0;i<600;++i){step(j,ja,tm,3334);tm+=i%40==0?180:5;}
    assert(ja.state==AlarmInput::NORMAL && ja.transitions==1 && j.gapResets==0);
    assert(j.fresh(j.lastSample+180)&&!j.fresh(j.lastSample+1001));
    for(unsigned i=0;i<200;++i){step(j,ja,tm,1104);tm+=i%20==0?180:5;}
    assert(ja.state==AlarmInput::ALARM && ja.transitions==2);
    assert(j.maxGap==180 && j.gapResets==0);
    for(unsigned i=0;i<100;++i){step(j,ja,tm,3334);tm+=i%20==0?180:5;}
    assert(ja.state==AlarmInput::ALARM); // cannot clear using wall time without enough observed samples
    for(unsigned i=0;i<600;++i){step(j,ja,tm,3334);tm+=i%40==0?180:5;}
    assert(ja.state==AlarmInput::NORMAL && ja.transitions==3);
    step(j,ja,tm+1500,3334);
    assert(ja.state==AlarmInput::UNKNOWN && j.gapResets==1);
    AnalogQualifier q;
    q.sample(0,AnalogAlarm::ACTIVE);
    q.sample(900,AnalogAlarm::ACTIVE);
    assert(q.state==AlarmInput::UNKNOWN); // 900 ms gap only contributes 50 ms evidence
    // V2: defaults retain V1 semantics; opt-in low voltage fault becomes UNKNOWN.
    AnalogAlarm f;AnalogQualifier fa;
    AnalogAlarm::Settings settings;
    assert(settings.valid()&&settings.fault==0);
    settings.fault=800;settings.hold=1000;
    assert(settings.valid());f.configure(settings);
    for(uint32_t t=0;t<900;t+=5)step(f,fa,t,1100);
    assert(fa.state==AlarmInput::ALARM&&!f.faultPending);
    for(uint32_t t=900;t<1500;t+=5)step(f,fa,t,100);
    assert(fa.state==AlarmInput::UNKNOWN&&f.faultPending&&!f.faultConfirmed);
    for(uint32_t t=1500;t<2300;t+=5)step(f,fa,t,100);
    assert(f.faultConfirmed&&fa.state==AlarmInput::UNKNOWN);
    for(uint32_t t=2300;t<3200;t+=5)step(f,fa,t,1100);
    assert(!f.faultPending&&!f.faultConfirmed&&fa.state==AlarmInput::ALARM);
    for(uint32_t t=3200;t<5600;t+=5)step(f,fa,t,3300);
    assert(fa.state==AlarmInput::NORMAL);
    settings.fault=1800;assert(!settings.valid());
    settings.fault=800;settings.low=1000;settings.high=1050;assert(!settings.valid());
    settings.high=2500;settings.hold=0;assert(!settings.valid());
}
