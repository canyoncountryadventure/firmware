#pragma once
#include <stdint.h>
#include <stddef.h>
namespace flv2 {
constexpr size_t MAX_NODES=4;
constexpr uint32_t HUB=2454991152UL;
struct Entry { uint32_t node=0; uint16_t minutes=5; uint8_t enabled=0; uint8_t reserved=0; uint16_t pumpMinutes=15; uint8_t pumpEnabled=0; uint8_t reserved2=0; };
struct Registry {
 uint32_t magic=0x324c4643UL, revision=0, count=0;
 Entry entries[MAX_NODES]={};
 uint32_t checksum=0;
};
inline bool validNode(uint32_t n){return n>=4 && n!=0xffffffffUL && n!=HUB;}
inline bool validMinutes(uint16_t n){return n==5||n==10||n==15||n==30||n==60;}
inline bool valid(const Registry &r){
 if(r.magic!=0x324c4643UL||r.count>MAX_NODES)return false;
 for(size_t i=0;i<r.count;++i){
  const auto &e=r.entries[i];
  if(!validNode(e.node)||!validMinutes(e.minutes)||e.enabled>1||e.reserved||!validMinutes(e.pumpMinutes)||e.pumpEnabled>1||e.reserved2)return false;
  for(size_t j=0;j<i;++j)if(r.entries[j].node==e.node)return false;
 }
 return true;
}
inline uint32_t hash(const Registry &r){
 uint32_t h=2166136261u;
 const uint8_t *p=reinterpret_cast<const uint8_t*>(&r);
 for(size_t i=0;i<offsetof(Registry,checksum);++i){h^=p[i];h*=16777619u;}
 return h;
}
inline void seal(Registry &r){r.checksum=hash(r);}
inline bool stored(const Registry &r){return r.revision!=0&&valid(r)&&r.checksum==hash(r);}
inline bool contains(const Registry &r,uint32_t n){for(size_t i=0;i<r.count;++i)if(r.entries[i].node==n)return true;return false;}
inline bool same(const Registry &a,const Registry &b){
 if(a.revision!=b.revision||a.count!=b.count)return false;
 for(size_t i=0;i<a.count;++i)if(a.entries[i].node!=b.entries[i].node||a.entries[i].minutes!=b.entries[i].minutes||a.entries[i].enabled!=b.entries[i].enabled||a.entries[i].pumpMinutes!=b.entries[i].pumpMinutes||a.entries[i].pumpEnabled!=b.entries[i].pumpEnabled)return false;
 return true;
}
inline bool route(const Registry&r,uint32_t from,uint32_t to,uint32_t self,uint8_t channel,bool pki){
 return contains(r,from)&&to==self&&self==HUB&&channel==0&&pki;
}
}
