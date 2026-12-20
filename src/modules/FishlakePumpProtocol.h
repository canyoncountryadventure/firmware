#pragma once
#include <stdint.h>
#include <stddef.h>
#include <initializer_list>
namespace flpump {
constexpr uint32_t NA=0xffffffffUL;
// Nominal 60-minute window plus bounded scheduler/flash-write tolerance.
constexpr uint32_t MAX_INTERVAL_MS=3660000UL;
constexpr size_t METRICS=13, WIRE_BYTES=140;
enum Metric : uint8_t { CURRENT, RUNTIME, STARTS, STARTUP_PEAK, STARTUP_DURATION, RUN_AVG, RUN_MIN, RUN_MAX, LAST_CYCLE, CYCLES, CYCLE_AVG, CYCLE_MAX, RUN_SAMPLE };
struct Pump { uint8_t running=0, fault=0, quality=0; uint32_t v[METRICS]={NA,NA,NA,NA,NA,NA,NA,NA,NA,NA,NA,NA,NA}; };
struct Report { uint32_t boot=0,seq=0,start=0,end=0,age=0; uint8_t reason=0; Pump pumps[2]; };
inline uint32_t get32(const uint8_t*p){return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);}
inline void put32(uint8_t*p,uint32_t v){for(unsigned i=0;i<4;++i)p[i]=uint8_t(v>>(8*i));}
inline bool bounded(uint32_t v,uint32_t max){return v==NA||v<=max;}
inline bool valid(const Report&r){
 const uint32_t span=r.end-r.start;
 if(!r.boot||!r.seq||!span||span>MAX_INTERVAL_MS||r.reason>1||r.age==NA)return false;
 for(const auto&p:r.pumps){
  if(p.running>2||p.fault>2||(p.quality&~3u))return false;
  const auto &v=p.v;
  for(unsigned i:{CURRENT,STARTUP_PEAK,RUN_AVG,RUN_MIN,RUN_MAX})if(!bounded(v[i],1000000))return false;
  for(unsigned i:{STARTUP_DURATION,LAST_CYCLE,CYCLE_AVG,CYCLE_MAX})if(!bounded(v[i],86400000))return false;
  if(!bounded(v[CYCLES],100000)||!bounded(v[RUN_SAMPLE],span))return false;
  if(v[RUN_MIN]!=NA&&v[RUN_MAX]!=NA&&v[RUN_MIN]>v[RUN_MAX])return false;
  if(v[RUN_AVG]!=NA&&(v[RUN_SAMPLE]==NA||!v[RUN_SAMPLE]||(v[RUN_MIN]!=NA&&v[RUN_AVG]<v[RUN_MIN])||(v[RUN_MAX]!=NA&&v[RUN_AVG]>v[RUN_MAX])))return false;
  if((v[CYCLE_AVG]!=NA||v[CYCLE_MAX]!=NA)&&(v[CYCLES]==NA||!v[CYCLES]))return false;
  if(v[CYCLE_AVG]!=NA&&v[CYCLE_MAX]!=NA&&v[CYCLE_AVG]>v[CYCLE_MAX])return false;
 }
 return true;
}
inline bool decode(const uint8_t*b,size_t n,Report&out){
 if(!b||n!=WIRE_BYTES||b[0]!='F'||b[1]!='L'||b[2]!='P'||b[3]!=2||b[25]||b[26]||b[27])return false;
 Report r{};r.boot=get32(b+4);r.seq=get32(b+8);r.start=get32(b+12);r.end=get32(b+16);r.age=get32(b+20);r.reason=b[24];
 for(unsigned i=0;i<2;++i){const uint8_t*p=b+28+56*i;auto&d=r.pumps[i];d.running=p[0];d.fault=p[1];d.quality=p[2];if(p[3])return false;for(unsigned j=0;j<METRICS;++j)d.v[j]=get32(p+4+4*j);}
 if(!valid(r))return false;
 out=r;return true;
}
inline bool encode(const Report&r,uint8_t*b,size_t n){
 if(!b||n!=WIRE_BYTES||!valid(r))return false;
 b[0]='F';b[1]='L';b[2]='P';b[3]=2;put32(b+4,r.boot);put32(b+8,r.seq);put32(b+12,r.start);put32(b+16,r.end);put32(b+20,r.age);b[24]=r.reason;b[25]=b[26]=b[27]=0;
 for(unsigned i=0;i<2;++i){uint8_t*p=b+28+56*i;const auto&d=r.pumps[i];p[0]=d.running;p[1]=d.fault;p[2]=d.quality;p[3]=0;for(unsigned j=0;j<METRICS;++j)put32(p+4+4*j,d.v[j]);}
 return true;
}
}
