#pragma once
#include <cstddef>
#include <cstdint>
namespace cca_water_quality {
constexpr size_t HEADER=20, POINT=11, MAX_POINTS=12, MAX_BYTES=HEADER+POINT*MAX_POINTS;
inline uint16_t u16(const uint8_t*p){return uint16_t(p[0])|uint16_t(uint16_t(p[1])<<8);}
inline uint32_t u32(const uint8_t*p){return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);}
struct Point{uint32_t utc;uint16_t distance,spread,mad;uint8_t quality;};
struct View{
 const uint8_t *p=nullptr;
 uint8_t state()const{return p[3];}
 uint8_t count()const{return p[4];}
 bool suspect()const{return p[5]!=0;}
 uint16_t sequence()const{return u16(p+6);}
 uint16_t missed()const{return u16(p+8);}
 uint16_t offset()const{return u16(p+10);}
 uint16_t total()const{return u16(p+12);}
 uint16_t peak()const{return u16(p+14);}
 uint32_t peakUtc()const{return u32(p+16);}
 Point point(size_t i)const{const uint8_t*d=p+HEADER+i*POINT;return {u32(d),u16(d+4),u16(d+6),u16(d+8),d[10]};}
};
inline bool parse(const uint8_t*p,size_t n,View&out){
 out.p=nullptr;
 if(!p||n<HEADER||n>MAX_BYTES||p[0]!='D'||p[1]!='Q'||p[2]!=1||p[3]>3||p[4]>MAX_POINTS||p[5]>1||n!=HEADER+size_t(p[4])*POINT)return false;
 View v{p};
 if(v.total()>180||v.offset()>v.total()||v.count()>v.total()-v.offset()||
    (v.total()==0&&(v.count()!=0||v.offset()!=0))||(v.total()!=0&&v.count()==0))return false;
 for(size_t i=0;i<v.count();++i){auto a=v.point(i);if(a.quality>1||a.distance==0||a.mad>a.spread)return false;}
 out=v;return true;
}
}
