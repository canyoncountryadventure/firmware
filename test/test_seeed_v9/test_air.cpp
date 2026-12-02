#include "src/modules/SeeedAirCodec.h"
#include <cassert>
#include <cmath>
using namespace seeed_air;
int main(){
 uint8_t b[]={8,0x80,0,0x06,0,0,0};b[6]=crc8(b,6);Reading r;
 assert(decode(b,7,r));assert(std::fabs(r.rh-50)<0.01);assert(std::fabs(r.c-25)<0.01);
 b[6]^=1;assert(!decode(b,7,r));b[0]=0x88;b[6]=crc8(b,6);assert(!decode(b,7,r));assert(!decode(b,6,r));
 uint16_t n=99;auto p=[&](const char*s){return parse((const uint8_t*)s,strlen(s),n);};
 assert(p(" /air read ")==Command::Read);assert(p("AIR STATUS")==Command::Status);
 assert(p("AIR AUTO 60")==Command::Set&&n==60);assert(p("AIR AUTO OFF")==Command::Set&&n==0);
 assert(p("AIR AUTO ON")==Command::Set&&n==60);assert(p("AIR AUTO 5")==Command::Set&&n==5);
 assert(p("AIR AUTO 1440")==Command::Set&&n==1440);assert(p("AIR AUTO 4")==Command::Invalid);
 assert(p("AIR AUTO 1441")==Command::Invalid);assert(p("AIR AUTO 999999999999999999")==Command::Invalid);
 assert(p("READ MX2001")==Command::Ignore);assert(p("DFU")==Command::Ignore);
 assert(due(5,0xfffffff0u));assert(!due(0xfffffff0u,5));return 0;
}
