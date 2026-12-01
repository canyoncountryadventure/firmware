#include "WaterQC.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
using namespace WaterQC;
int main(){
 Engine e;auto &r=e.dm;
 const uint32_t sample=300000,window=3600000,start=10000;
 assert(!r.read(start,sample,window,12,false).count);
 r.add({start,0,1000,4,1});
 auto a=r.read(start,sample,window,12,false);assert(a.count==1&&a.distance==1000);
 for(unsigned i=1;i<12;++i)r.add({start+i*sample,0,i%2?1100u:1000u,8,2});
 a=r.read(start+11*sample,sample,window,12,false);
 assert(a.count==12&&a.distance==1050&&a.spread==8&&a.mad==2);
 e.clearWindow();assert(r.read(start+11*sample,sample,window,12,false).count==12);
 r.add({start+12*sample,0,1200,3,1});
 a=r.read(start+12*sample,sample,window,12,false);assert(a.count==12&&a.distance==1067);
 a=r.read(start+12*sample,sample,window,12,true);assert(a.count==1&&a.distance==1200);
 assert(!r.read(start+12*sample+sample+60001,sample,window,12,false).count);
 r.blocked=true;assert(!r.read(start+12*sample,sample,window,12,false).count);
 r.add({start+13*sample,0,1000,4,1});assert(r.read(start+13*sample,sample,window,12,false).count==12);
 e.reset();assert(!r.count);
 r.add({UINT32_MAX-1000,0,1000,1,1});r.add({1000,0,1100,1,1});
 a=r.read(1100,sample,window,12,false);assert(a.count==2&&a.distance==1050&&a.ageMs==100);
 r.clear();for(unsigned i=0;i<181;++i)r.add({1000+i*60000,0,1000+i,0,0});
 a=r.read(1000+180*60000,60000,10800000,180,false);assert(a.count==180&&a.distance==1091);
 r.clear();r.add({1000,0,1000,1,1});assert(!r.read(999,sample,window,12,false).count);
 puts("PASS: V10 rolling mean, partial/empty, eviction, independent AUTO clear, latest event, failure/staleness and rollover");
}
