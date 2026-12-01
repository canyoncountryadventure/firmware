#pragma once
#include <stdint.h>
#include <stddef.h>
#include <memory>
#include <new>
#include <string.h>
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
struct Record {std::unique_ptr<uint8_t[]> bytes; size_t size=0; uint32_t generation=0; bool valid=false; bool uncertain=false;};
// Storage adapter contract: exact-size read, replacement of inactive file only,
// and complete close before readback. All operations are serialized by caller.
template<class Store> Record read(Store &s,const char*base,int slot,size_t limit){
 Record r;size_t total=s.size(base,slot);
 if(total==SIZE_MAX){r.uncertain=true;return r;}
 if(total<=HEADER||total-HEADER>limit)return r;
 std::unique_ptr<uint8_t[]> b(new(std::nothrow) uint8_t[total]);
 if(!b||!s.read(base,slot,b.get(),total)){r.uncertain=true;return r;}
 if(!valid(b.get(),b.get()+HEADER,total-HEADER,limit))return r;
 r.generation=get(b.get()+4);r.size=total-HEADER;
 memmove(b.get(),b.get()+HEADER,r.size);r.bytes=std::move(b);r.valid=true;return r;
}
template<class Store> Record load(Store&s,const char*base,size_t limit){
 auto a=read(s,base,0,limit),b=read(s,base,1,limit);
 int i=latest(a.valid,a.generation,b.valid,b.generation);
 return i==0?std::move(a):i==1?std::move(b):Record{};
}
template<class Store> bool save(Store&s,const char*base,const uint8_t*p,size_t n,size_t limit){
 if(!p||!n||n>limit)return false;
 auto a=read(s,base,0,limit),b=read(s,base,1,limit);
 if(a.uncertain||b.uncertain)return false;
 int i=latest(a.valid,a.generation,b.valid,b.generation);
 const Record &old=i==0?a:b;
 // Seed the second slot even if content is unchanged; afterward identical
 // values need no write. Never replace the sole validated slot.
 if(a.valid&&b.valid&&old.size==n&&memcmp(old.bytes.get(),p,n)==0)return true;
 uint32_t gen=i<0?1:old.generation+1;int target=i==0?1:0;
 a.bytes.reset();b.bytes.reset();
 std::unique_ptr<uint8_t[]> out(new(std::nothrow) uint8_t[HEADER+n]);
 if(!out)return false;
 header(out.get(),gen,p,n);memcpy(out.get()+HEADER,p,n);
 if(!s.replace(base,target,out.get(),HEADER+n))return false;
 out.reset();auto verified=read(s,base,target,limit);
 return verified.valid&&verified.generation==gen&&verified.size==n&&memcmp(verified.bytes.get(),p,n)==0;
}
}
