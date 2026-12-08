#pragma once
#include <cstdint>
#include <cstddef>
namespace cca_v14_schedule {
constexpr uint32_t MAGIC=0x53434814;
constexpr size_t COUNT=4;
struct Slot { uint32_t node=0; uint16_t minutes=0; uint8_t mode=0; uint8_t reserved=0; };
struct State {
    uint32_t magic=MAGIC, revision=0;
    uint8_t dirty=0, reserved[3]={};
    Slot slots[COUNT]={};
};
struct Remote { uint32_t revision=0, forceRevision=0; Slot slots[COUNT]={}; };
inline bool same(const Slot &a,const Slot &b) {return a.node==b.node&&a.minutes==b.minutes&&a.mode==b.mode;}
inline bool sameSlots(const Slot *a,const Slot *b) {
    for(size_t i=0;i<COUNT;++i) if(!same(a[i],b[i])) return false;
    return true;
}
inline bool cadence(uint16_t n) {return n==15||n==30||n==45||n==60||n==180||n==360||n==720||n==1440;}
inline uint8_t supported(uint32_t n) {
    switch(n) {
      case 1949224949UL:return 15; // Pack: level, ultrasonic, pH, battery
      case 1695962694UL:return 2; // Historical slot validation only; dispatcher refuses retired target
      case 1668198402UL:return 11; // South Cottonwood: MX2001, DYP water, battery
      case 1252758033UL:return 13; // Mill Creek: both HOBOs, no ultrasonic
      case 1683604927UL:return 29; // Castle Valley 1: MX2001, MX2501 or both
      case 1439303287UL:return 10; // Castle Valley 2: ultrasonic only
      case 647393146UL:return 29; // Castle Valley 3 Seeed: primary MX temperature/MX2001, secondary MX2501
      case 2004386937UL: case 2425602407UL: case 3044869407UL:
      case 1577197109UL: case 2650172798UL: case 4241345683UL:return 9;
      case 1222051909UL: case 3943979587UL: case 3388602087UL:return 8; // battery-only relays
      default:return 0;
    }
}
inline uint8_t mask(uint8_t mode) {return mode==0?1:mode==1?2:mode==2?3:mode==3?1:mode==4?4:mode==5?5:mode==6?7:mode==7?8:mode==8?16:0;}
inline bool valid(const Slot &s) {
    if(!s.node) return !s.minutes&&!s.mode;
    const uint8_t m=mask(s.mode);
    return cadence(s.minutes)&&m&&(supported(s.node)&m)==m && (s.mode<3 || s.mode>=7 || s.node==1949224949UL || s.node==1252758033UL || s.node==1683604927UL || s.node==647393146UL || (s.node==1668198402UL && s.mode==3));
}
inline bool validSlots(const Slot *s) {
    for(size_t i=0;i<COUNT;++i) {
        if(!valid(s[i])) return false;
        for(size_t j=0;j<i;++j)
            if(s[i].node&&s[i].node==s[j].node&&(mask(s[i].mode)&mask(s[j].mode))) return false;
    }
    return true;
}
inline bool valid(const State &s) {return s.magic==MAGIC&&s.dirty<=1&&validSlots(s.slots);}
inline bool valid(const Remote &r) {return r.revision>0&&r.forceRevision<=r.revision&&validSlots(r.slots);}
enum class Decision {None,Apply,Conflict};
inline Decision reconcile(const State &local,const Remote &cloud,State &next) {
    next=local;
    if(!valid(cloud)||cloud.revision<local.revision) return Decision::None;
    const bool same=sameSlots(local.slots,cloud.slots);
    if(local.dirty&&!same&&cloud.forceRevision<=local.revision)
        return cloud.revision==local.revision?Decision::None:Decision::Conflict;
    if(!local.dirty&&cloud.revision==local.revision) return same?Decision::None:Decision::Conflict;
    next.revision=cloud.revision;next.dirty=0;
    for(size_t i=0;i<COUNT;++i) next.slots[i]=cloud.slots[i];
    return Decision::Apply;
}
}
