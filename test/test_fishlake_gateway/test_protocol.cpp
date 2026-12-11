#include "FishlakeAlarmProtocol.h"
#include <cassert>
using namespace fishlake;
bool p(const char*s,Alarm&a){return parse(reinterpret_cast<const uint8_t*>(s),strlen(s),a);}
int main(){
 Alarm a{};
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
