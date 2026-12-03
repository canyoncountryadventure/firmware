#include "src/modules/CcaAirQuality.h"
#include <cassert>
int main(){
    uint8_t b[32]={0x42,0x4d,0,28};b[11]=4;b[13]=8;b[15]=12;b[17]=42;
    unsigned sum=0;for(unsigned i=0;i<30;++i)sum+=b[i];b[30]=sum>>8;b[31]=sum;
    cca_aq::PM p={};cca_aq::Parser parser;
    assert(!parser.feed(0x99,p));for(unsigned i=0;i<31;++i)assert(!parser.feed(b[i],p));
    assert(parser.feed(b[31],p));assert(p.pm1==4&&p.pm25==8&&p.pm10==12&&p.counts[0]==42);
    b[13]^=1;assert(!cca_aq::decode(b,p));
    uint8_t a[7]={8,0x80,0,0x06,0,0};a[6]=cca_aq::crc(a,6);float t=0,rh=0;
    assert(cca_aq::decodeAht(a,t,rh));assert(t==25&&rh==50);
    a[6]^=1;assert(!cca_aq::decodeAht(a,t,rh));
}
