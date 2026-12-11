#include "FishlakeAnalogInput.h"
#include "FishlakeAlarmInput.h"
#include <cassert>
using fishlake::AnalogAlarm;
using fishlake::AlarmInput;
static void step(AnalogAlarm &v,AlarmInput &a,uint32_t t,uint16_t mv){
    auto d=v.sample(t,mv);
    if(d==AnalogAlarm::UNRESOLVED)a.invalidate(t);
    else a.sample(t,d==AnalogAlarm::ACTIVE);
}
int main(){
    assert(AnalogAlarm::toMv(313)==1100);
    assert(AnalogAlarm::toMv(939)==3301);
    AnalogAlarm v;AlarmInput a;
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
    step(v,a,7000,3300);assert(a.state==AlarmInput::UNKNOWN&&v.count==1);
    for(uint32_t t=7005;t<7500;t+=5)step(v,a,t,2100);
    assert(a.state==AlarmInput::UNKNOWN&&v.decision==AnalogAlarm::UNRESOLVED);
    AnalogAlarm z;AlarmInput az;
    for(uint32_t t=0;t<190;t+=5)step(z,az,t,1100);
    assert(az.state==AlarmInput::UNKNOWN);
    for(uint32_t t=190;t<600;t+=5)step(z,az,t,1100);
    assert(az.state==AlarmInput::ALARM);
    AnalogAlarm wrap;AlarmInput wa;
    for(uint32_t i=0;i<700;i+=5)step(wrap,wa,UINT32_MAX-100+i,1100);
    assert(wa.state==AlarmInput::ALARM);
}
