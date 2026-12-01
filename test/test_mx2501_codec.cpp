#include "../src/modules/Telemetry/HOBOMX2001MX2201MX2203/MX2501Codec.h"
#include <cassert>
#include <cmath>
int main(){
    uint8_t a[20]={1,2,4,4,0,4,4,0,0,8,0xe2,0,0,0xa8,0x63,0x40,0x7f,0xc4,0x8d,0};
    uint8_t b[20]={2,4,0,0,0,0xd8};
    mx2501::Reading r{};
    assert(mx2501::decode(a,20,b,20,r));
    assert(std::abs(r.ph-3.9963715)<0.00001);
    assert(std::abs(r.temperatureC-19.55537888)<0.0001);
    assert(std::abs(r.electrodeMv-161.551805)<0.001);
    assert(r.fourthRaw==216);
    a[10]=0x94;a[14]=0x2e;a[16]=0x80;a[17]=0xfb;a[18]=0x50;b[4]=1;
    assert(mx2501::decode(a,20,b,20,r));
    assert(std::abs(r.ph-4.030677795)<0.00001);
    assert(std::abs(r.temperatureC-21.4134457)<0.0001);
    assert(std::abs(r.electrodeMv-160.7236549)<0.001);
    assert(r.fourthRaw==472);
    uint8_t packet[23],mac[6]={1,2,3,4,5,6};
    mx2501::encode(packet,r,mac,0x1234);
    assert(packet[0]=='P'&&packet[1]=='H'&&packet[2]==1);
    assert(mx2501::be32(packet+3)==0x4080fb50);
    assert(memcmp(packet+15,mac,6)==0&&packet[21]==0x12&&packet[22]==0x34);
    // Captured second sample: orphan, malformed, duplicate, reset,
    // expired and wraparound fragments must not generate false readings.
    mx2501::FragmentPair pair;
    assert(!pair.feed(b,20,100,r));
    assert(!pair.feed(a,20,100,r));
    assert(pair.feed(b,20,102,r));
    assert(!pair.feed(b,20,103,r));
    assert(!pair.feed(a,20,200,r));
    assert(!pair.feed(b,20,2201,r));
    assert(!pair.feed(a,20,300,r));
    pair.reset();
    assert(!pair.feed(b,20,301,r));
    assert(!pair.feed(a,20,400,r));
    assert(!pair.feed(b,6,401,r));
    assert(!pair.feed(b,20,402,r));
    assert(!pair.feed(a,20,UINT32_MAX-1,r));
    assert(pair.feed(b,20,1,r));
    assert(!mx2501::decode(a,19,b,20,r));
    assert(!mx2501::decode(a,20,b,6,r));
    b[1]=0x0e;assert(!mx2501::decode(a,20,b,20,r));b[1]=4;
    a[15]=0x7f;a[16]=0xc0;assert(!mx2501::decode(a,20,b,20,r));
    a[15]=0x40;a[16]=0x80;a[3]=5;assert(!mx2501::decode(a,20,b,20,r));
    a[3]=4;a[1]=1;assert(!mx2501::decode(a,20,b,20,r));
}
