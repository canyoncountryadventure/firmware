#include "FishlakePumpMonitor.h"
#include "FishlakePumpProtocol.h"
#include <cassert>
#include <cstring>
#include <cstdint>
using namespace flpump;
int main() {
    Monitor m; m.begin(100,0x21ac5e11);assert(m.setIntervalMinutes(5));
    Calibration a{},b{};
    a.zero=0;a.milli_per_count_x1000=1000;a.on_ma=1500;a.off_ma=650;a.fault_ma=40000;
    b.zero=120;b.milli_per_count_x1000=1000;b.on_ma=2000;b.off_ma=900;
    assert(a.valid()&&b.valid());
    m.channels[0].configure(a);m.channels[1].configure(b);
    for(uint32_t t=110;t<=300110;t+=10) {
        m.sample(0,t, t<1500 ? 0 : 12000);
        m.sample(1,t, t<3500 ? 120 : 9000);
    }
    assert(m.channels[0].running==2&&m.channels[1].running==2);
    assert(m.closeDue(300110));
    assert(m.count==1);
    Report r{};assert(m.next(300410,r));
    assert(r.age==300&&r.reason==0&&r.start==100&&r.end==300110);
    assert(r.pumps[0].running==2&&r.pumps[1].running==2);
    assert(r.pumps[0].v[STARTS]==1&&r.pumps[1].v[STARTS]==1);
    assert(r.pumps[0].v[RUN_AVG]>=r.pumps[0].v[RUN_MIN]);
    assert(r.pumps[0].v[RUN_AVG]<=r.pumps[0].v[RUN_MAX]);
    assert(r.pumps[0].v[RUNTIME]>0&&r.pumps[0].v[RUN_SAMPLE]>0);
    assert(r.pumps[0].v[CYCLE_MAX]==NA); // no completed cycle
    assert(valid(r));
    uint8_t bytes[WIRE_BYTES]={};assert(encode(r,bytes,sizeof(bytes)));
    assert(bytes[0]=='F'&&bytes[1]=='L'&&bytes[2]=='P'&&bytes[3]==2);
    Report result{};assert(decode(bytes,sizeof(bytes),result));
    assert(result.boot==r.boot&&result.seq==r.seq&&result.pumps[1].v[CURRENT]==r.pumps[1].v[CURRENT]);
    m.sent();assert(m.count==0&&m.hasCompleted);
    assert(m.replay(303110,result)&&result.reason==1&&result.age==3000);
    assert(result.start==r.start&&result.end==r.end&&result.seq==r.seq);
    // Completed cycle statistics; no off inference from a single delayed sample.
    for(uint32_t t=300120;t<=600120;t+=10) {
        m.sample(0,t,0);m.sample(1,t,9000);
    }
    assert(m.channels[0].running==1);
    assert(m.closeDue(600120)&&m.next(600130,r));
    assert(r.pumps[0].v[CYCLES]==1&&r.pumps[0].v[LAST_CYCLE]!=NA);
    assert(r.pumps[0].v[CYCLE_MAX]>=r.pumps[0].v[CYCLE_AVG]);
    assert(valid(r));
    // Uncalibrated channels never invent amperage or an off state.
    Monitor u;u.begin(1,53);assert(u.setIntervalMinutes(5));
    for(uint32_t t=11;t<=300011;t+=10) { u.sample(0,t,14000);u.sample(1,t,2000); }
    assert(u.closeDue(300011)&&u.next(300016,r));
    assert(r.pumps[0].running==0 && (r.pumps[0].quality&2));
    assert(r.pumps[0].v[CURRENT]==NA && r.pumps[1].v[CURRENT]==NA);
    assert(valid(r));
    // Invalid wire formats and ranges rejected.
    bytes[0]='X'; assert(!decode(bytes,sizeof(bytes),result));
    assert(!m.setIntervalMinutes(2));assert(!encode(r,bytes,10));
    Calibration bad=b;bad.on_ma=500;assert(!bad.valid());
    return 0;
}
