#include "FishlakeAlarmProtocol.h"
#include <cassert>
using namespace fishlake;
bool p(const char*s,Alarm&a){return parse(reinterpret_cast<const uint8_t*>(s),strlen(s),a);}
int main(){
 Alarm a{};
 uint8_t wire[WIRE_BYTES]={};
 Alarm original{STATE_ALARM,REASON_CHANGE,0,0x12345678,42,3,2};
 assert(encodeWire(original,wire,sizeof(wire))&&wire[8]==0x78&&wire[11]==0x12);
 assert(decodeWire(wire,sizeof(wire),a)&&a.state==STATE_ALARM&&a.reason==REASON_CHANGE&&a.seq==original.seq&&a.up_ms==42&&a.changes==3&&a.lost==2);
 assert(!decodeWire(wire,23,a));wire[7]=1;assert(!decodeWire(wire,24,a));wire[7]=0;
 original.reason=REASON_DM;assert(!encodeWire(original,wire,24));
 assert(alarmRoute(NODE,HUB,HUB,0,true));assert(alarmRoute(SEEED,HUB,HUB,0,true));assert(!alarmRoute(SEEED,HUB,HUB,0,false));assert(nodeIndex(NODE)==0&&nodeIndex(SEEED)==1&&nodeIndex(123)==-1);assert(!alarmRoute(NODE,HUB,HUB,0,false));assert(!alarmRoute(NODE,0xffffffff,HUB,0,true));assert(!alarmRoute(999,HUB,HUB,0,true));assert(!alarmRoute(NODE,7,7,0,true));
 assert(dmRoute(999,HUB,HUB,0,true));assert(dmRoute(999,HUB,HUB,0,false));assert(dmRoute(999,HUB,HUB,1,false));assert(!dmRoute(999,HUB,HUB,1,true));assert(!dmRoute(999,0xffffffff,HUB,0,false));assert(!dmRoute(HUB,HUB,HUB,0,true));
 assert(p("FLA1 state=ALARM raw=0 reason=CHANGE seq=3 up_ms=12450 changes=2 lost=0",a)&&a.state==STATE_ALARM&&a.reason==REASON_CHANGE&&a.seq==3);
 assert(p("FLA1 state=NORMAL raw=1 reason=HEARTBEAT seq=4294967295 up_ms=0 changes=0 lost=0",a)&&a.state==STATE_NORMAL);
 assert(p("FLA1 state=UNKNOWN raw=1 reason=DM seq=0 up_ms=1 changes=1 lost=2",a)&&a.state==STATE_UNKNOWN);
 assert(!p("FLA1 state=ALARM raw=2 reason=CHANGE seq=1 up_ms=2 changes=0 lost=0",a));
 assert(!p("FLA1 state=ALARM raw=0 reason=CHANGE seq=4294967296 up_ms=2 changes=0 lost=0",a));
 assert(!p("FLA1 state=ALARM raw=0 reason=CHANGE seq=1 up_ms=2 changes=0 lost=0 trailing",a));
 assert(!p("FLA1 state=ALARM raw=0 reason=CHANGE seq=-1 up_ms=2 changes=0 lost=0",a));
 assert(!p("FLA1 state=ALARM raw=0 reason=CHANGE seq=1 up_ms=2 changes=0",a));
 assert(!p("hello",a));
}
