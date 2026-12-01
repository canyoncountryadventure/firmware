#pragma once
#include <stdint.h>
#include <stddef.h>
namespace seeed_prefs {
constexpr uint32_t MAGIC=0x37504653u; // SFP7
constexpr size_t HEADER=16;
inline uint32_t get(const uint8_t*p){return uint32_t(p[0])|uint32_t(p[1])<<8|uint32_t(p[2])<<16|uint32_t(p[3])<<24;}
inline void put(uint8_t*p,uint32_t v){for(unsigned i=0;i<4;++i)p[i]=uint8_t(v>>(8*i));}
inline uint32_t crc(uint32_t c,const uint8_t*p,size_t n){while(n--){c^=*p++;for(unsigned i=0;i<8;++i)c=(c>>1)^((0u-(c&1u))&0xedb88320u);}return c;}
inline uint32_t checksum(const uint8_t*h,const uint8_t*p,size_t n){return ~crc(crc(0xffffffffu,h,12),p,n);}
inline void header(uint8_t*h,uint32_t generation,const uint8_t*p,size_t n){put(h,MAGIC);put(h+4,generation);put(h+8,uint32_t(n));put(h+12,checksum(h,p,n));}
inline bool valid(const uint8_t*h,const uint8_t*p,size_t n,size_t maximum){return n>0&&n<=maximum&&get(h)==MAGIC&&get(h+8)==n&&get(h+12)==checksum(h,p,n);}
inline bool newer(uint32_t a,uint32_t b){return a!=b&&uint32_t(a-b)<0x80000000u;}
inline int latest(bool a,uint32_t ga,bool b,uint32_t gb){return a&&(!b||!newer(gb,ga))?0:b?1:-1;}
}
