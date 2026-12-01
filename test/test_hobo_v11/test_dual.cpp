#include "../../src/modules/Telemetry/HOBOMX2001MX2201MX2203/HoboDualSchedule.h"
#include <cassert>
int main(){
    hobo_dual::Slot s[2];
    assert(hobo_dual::due(s[0],100));
    s[0].observe(100,3600,100);
    s[1].observe(4265,20,200);
    assert(s[0].pointer==100&&s[1].pointer==4265);
    s[1].observe(4269,20,20200);
    assert(s[1].pointer==4265);
    s[1].sent(4269,20201);
    assert(s[1].count==1&&s[0].count==0);
    s[0].observe(104,3600,3600100);
    assert(s[0].pointer==100);
    s[0].sent(104,3600101);
    assert(s[0].count==1&&s[1].count==1);
    s[0].observe(104,3600,3600300);
    assert(s[0].pointer==104);
    s[1].observe(4273,20,0xfffffff0U);
    assert(!hobo_dual::due(s[1],0x00000010U));
    assert(hobo_dual::due(s[1],0x00002710U));
    uint8_t r[12]={'H','B','P','1',1,1,2,3,4,5,6,0};
    r[11]=hobo_dual::checksum(r,11);
    assert(hobo_dual::validRecord(r));r[5]^=1;assert(!hobo_dual::validRecord(r));
}
