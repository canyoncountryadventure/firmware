#pragma once
#include <stdint.h>
#include <stddef.h>
namespace cca_aq {
struct PM { uint16_t pm1,pm25,pm10; uint16_t counts[6]; };
inline uint16_t be(const uint8_t *p){return (uint16_t(p[0])<<8)|p[1];}
inline bool decode(const uint8_t *b, PM &p) {
    if(b[0]!=0x42||b[1]!=0x4d||be(b+2)!=28||b[29]!=0)return false;
    uint16_t sum=0;for(unsigned i=0;i<30;++i)sum+=b[i];
    if(sum!=be(b+30))return false;
    p.pm1=be(b+10);p.pm25=be(b+12);p.pm10=be(b+14);
    for(unsigned i=0;i<6;++i)p.counts[i]=be(b+16+2*i);
    return true;
}
class Parser {
    uint8_t b[32]={}; uint8_t n=0;
 public:
    bool feed(uint8_t c,PM &p) {
        if(n==0){if(c==0x42)b[n++]=c;return false;}
        if(n==1&&c!=0x4d){n=0;if(c==0x42)b[n++]=c;return false;}
        b[n++]=c;
        if(n==4&&be(b+2)!=28){n=0;return false;}
        if(n<32)return false;
        bool valid=decode(b,p);n=0;return valid;
    }
};
inline uint8_t crc(const uint8_t *b,size_t n){
    uint8_t c=0xff;while(n--){c^=*b++;for(unsigned j=0;j<8;++j)c=(c&0x80)?uint8_t((c<<1)^0x31):uint8_t(c<<1);}return c;
}
inline bool decodeAht(const uint8_t *b,float &t,float &rh){
    if((b[0]&0x80)||!(b[0]&8)||crc(b,6)!=b[6])return false;
    uint32_t h=(uint32_t(b[1])<<12)|(uint32_t(b[2])<<4)|(b[3]>>4);
    uint32_t v=(uint32_t(b[3]&15)<<16)|(uint32_t(b[4])<<8)|b[5];
    rh=h*(100.0f/1048576.0f);t=v*(200.0f/1048576.0f)-50.0f;
    return t>=-40&&t<=85&&rh>=0&&rh<=100;
}
}
