#include "src/modules/Telemetry/HOBOMX2001MX2201MX2203/HoboControlV10.h"
#include <cassert>
int main(){
    using namespace hobo_v10;
    Config c;uint8_t a[6],b[6],bad[6];
    assert(parseMac("D5:9C:23:C1:AE:7D",a));
    assert(parseMac("e4:62:55:ef:45:37",b));
    assert(!parseMac("00:00:00:00:00:00",bad));
    assert(!parseMac("FF:FF:FF:FF:FF:FF",bad));
    assert(!parseMac("E4:62:55:EF:45:3G",bad));
    assert(!parseMac("E4:62:55:EF:45:37 ",bad));
    assert(c.lock(1,b)&&c.configured==PH&&c.enabled==PH);
    assert(c.lock(0,a)&&c.configured==BOTH&&c.enabled==BOTH);
    assert(!c.lock(0,b)&&c.find(a)==0&&c.find(b)==1);
    c.enabled&=~LEVEL;uint8_t r[19];c.encode(r);
    Config d;assert(d.decode(r)&&d.enabled==PH&&d.find(a)==0);
    r[10]^=1;assert(!d.decode(r)&&d.find(a)==0);r[10]^=1;
    uint32_t pause[2]={0,1100};assert(available(d,pause,100)==0);
    assert(available(d,pause,1100)==PH);
    pause[1]=0;d.enabled=BOTH;d.unlock(0);assert(d.configured==PH&&d.enabled==PH&&d.find(b)==1);
    d.unlock(1);d.encode(r);assert(c.decode(r)&&c.configured==0&&c.enabled==0);
    assert(c.lock(0,a)&&c.lock(1,b));
    assert(shouldSwitch(true,false,true,false,false,true));
    assert(!shouldSwitch(true,true,true,true,false,true));
    assert(shouldSwitch(false,false,false,false,true,true));
    assert(!shouldSwitch(false,false,false,false,true,false));
    assert(waiting(0xfffffff0U,20));assert(!waiting(21,20));
    assert(remaining(100,2100)==2);
}
