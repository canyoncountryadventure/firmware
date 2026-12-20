#include "FishlakePumpProtocol.h"
#include <cassert>
int main(){
 using namespace flpump;
 Report r{};r.boot=1;r.seq=2;r.start=0xfffffff0u;r.end=r.start+900000u;r.age=0;
 r.pumps[0].running=2;r.pumps[0].v[CURRENT]=17500;r.pumps[0].v[RUN_AVG]=17000;r.pumps[0].v[RUN_MIN]=16000;r.pumps[0].v[RUN_MAX]=18000;r.pumps[0].v[RUN_SAMPLE]=500000;r.pumps[0].v[CYCLES]=2;r.pumps[0].v[CYCLE_AVG]=123000;
 uint8_t b[WIRE_BYTES]={};Report out{};assert(encode(r,b,sizeof(b)));assert(decode(b,sizeof(b),out));assert(out.pumps[0].v[CURRENT]==17500&&out.pumps[1].v[CURRENT]==NA&&out.end==r.end);
 assert(!decode(b,sizeof(b)-1,out));b[27]=1;assert(!decode(b,sizeof(b),out));b[27]=0;
 r.pumps[0].v[RUN_AVG]=20000;assert(!encode(r,b,sizeof(b)));r.pumps[0].v[RUN_AVG]=17000;r.pumps[0].v[CYCLES]=0;assert(!encode(r,b,sizeof(b)));r.pumps[0].v[CYCLES]=2;r.pumps[0].v[RUN_SAMPLE]=900001;assert(!encode(r,b,sizeof(b)));
 r.pumps[0].v[RUN_SAMPLE]=3600573; r.end=r.start+3600573; assert(encode(r,b,sizeof(b))); assert(decode(b,sizeof(b),out)); assert(out.end==r.end);
 r.end=r.start+MAX_INTERVAL_MS; assert(encode(r,b,sizeof(b))); assert(decode(b,sizeof(b),out));
 r.end=r.start+MAX_INTERVAL_MS+1; assert(!encode(r,b,sizeof(b)));
}
