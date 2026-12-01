#pragma once
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include <string.h>

namespace mx2501 {
struct Reading {
    float temperatureC, ph, electrodeMv;
    uint32_t temperatureRaw, fourthRaw;
};
inline uint32_t be32(const uint8_t *p) {
    return (uint32_t(p[0])<<24)|(uint32_t(p[1])<<16)|(uint32_t(p[2])<<8)|p[3];
}
inline bool first(const uint8_t *p, size_t n) {
    static const uint8_t prefix[]={1,2,4,4,0,4,4};
    return p && n==20 && memcmp(p,prefix,sizeof(prefix))==0;
}
inline bool second(const uint8_t *p, size_t n) {
    return p && n==20 && p[0]==2 && p[1]==4;
}
inline bool decode(const uint8_t *a,size_t na,const uint8_t *b,size_t nb,Reading &out) {
    if (!first(a,na)||!second(b,nb)) return false;
    uint32_t t=be32(a+7), mv=be32(a+11), bits=be32(a+15);
    if(t>=4094 || mv==0 || mv>=65535) return false;
    float ph;
    static_assert(sizeof(ph)==4,"float32 required");
    memcpy(&ph,&bits,4);
    if(!isfinite(ph)||ph<0.0f||ph>14.0f) return false;
    const double x=t+0.5, l=log10(10000.0*x/(4096.0-x));
    const double c=560.112+l*(-267.344+l*(51.576+l*(-5.539+l*0.24814)));
    if(!isfinite(c)||c< -20.0||c>60.0) return false;
    Reading value={float(c),ph,float((double(mv)-32768.0)*512.0/32767.0),t,be32(b+2)};
    out=value;
    return true;
}
// A pair is scoped to one NEWREAD64 request. The state machine resets this
// collector before every request and on disconnect. Reject late fragments
// rather than combining two different readings (captures arrive 1–2 ms apart).
struct FragmentPair {
    uint8_t data[20] = {};
    uint32_t firstMs = 0;
    bool pending = false;
    void reset() { pending=false; firstMs=0; }
    bool feed(const uint8_t *p,size_t n,uint32_t now,Reading &out) {
        if(first(p,n)) { memcpy(data,p,20);firstMs=now;pending=true;return false; }
        const bool valid=pending && uint32_t(now-firstMs)<=2000UL && second(p,n);
        pending=false;
        return valid && decode(data,20,p,n,out);
    }
};
inline void put32(uint8_t *p,uint32_t v) {
    p[0]=uint8_t(v>>24);p[1]=uint8_t(v>>16);p[2]=uint8_t(v>>8);p[3]=uint8_t(v);
}
inline void putFloat(uint8_t *p,float f) {
    uint32_t v;memcpy(&v,&f,4);put32(p,v);
}
// PH1: 23 bytes; pH, deg C, mV, human-order MAC, sequence BE.
inline void encode(uint8_t (&p)[23],const Reading &r,const uint8_t mac[6],uint16_t seq) {
    p[0]='P';p[1]='H';p[2]=1;
    putFloat(p+3,r.ph);putFloat(p+7,r.temperatureC);putFloat(p+11,r.electrodeMv);
    memcpy(p+15,mac,6);p[21]=uint8_t(seq>>8);p[22]=uint8_t(seq);
}
}
