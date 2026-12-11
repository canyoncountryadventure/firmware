#include "FishlakeAlarmInput.h"
#include <cassert>
#include <cstdint>
using fishlake::AlarmInput;
static void run(AlarmInput &a,uint32_t start,uint32_t end,bool active) {
    for(uint32_t t=start;t<=end;t+=5) a.sample(t,active);
}
int main(){
    AlarmInput a;
    run(a,0,1995,false); assert(a.state==AlarmInput::UNKNOWN);
    a.sample(2000,false); assert(a.state==AlarmInput::NORMAL);
    run(a,2005,2200,true); run(a,2205,2450,false); assert(a.state==AlarmInput::NORMAL);
    run(a,2455,2850,true); assert(a.state==AlarmInput::NORMAL);
    a.sample(2855,true); assert(a.state==AlarmInput::ALARM);
    for(uint32_t t=2860;t<=5000;t+=5) a.sample(t,(t%20)<5);
    assert(a.state==AlarmInput::ALARM);
    run(a,5005,6995,false); assert(a.state==AlarmInput::ALARM);
    a.sample(7000,false); assert(a.state==AlarmInput::NORMAL);
    a.sample(9000,false); assert(a.state==AlarmInput::UNKNOWN);
    run(a,9005,11000,false); assert(a.state==AlarmInput::NORMAL);
    AlarmInput b;
    for(uint32_t i=0;i<=400;i+=5) b.sample(UINT32_MAX-200+i,true);
    assert(b.state==AlarmInput::ALARM);
    AlarmInput c;
    for(uint32_t t=0;t<=400;t+=5) c.sample(t,true);
    assert(c.state==AlarmInput::ALARM);
    return 0;
}
