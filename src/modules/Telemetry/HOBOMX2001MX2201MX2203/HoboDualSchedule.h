#pragma once
#include <stdint.h>
#include <string.h>
namespace hobo_dual {
struct Slot {
    bool baseline=false;
    uint32_t pointer=0, lastTx=0, count=0, lastStatus=0, due=0;
    uint16_t interval=0;
    void reset(){*this=Slot{};}
    void observe(uint32_t p,uint16_t sec,uint32_t now){
        if(!baseline){baseline=true;pointer=p;}
        interval=sec;lastStatus=now;
        due=now+poll(sec);
    }
    static uint32_t poll(uint16_t sec){
        // Allow time for link handover; short test intervals are best effort.
        return sec && sec<60 ? uint32_t(sec)*500U : 30000U;
    }
    void sent(uint32_t p,uint32_t now){pointer=p;lastTx=now;++count;}
};
inline bool reached(uint32_t now,uint32_t due){return int32_t(now-due)>=0;}
inline bool due(const Slot &s,uint32_t now){return !s.baseline||reached(now,s.due);}
inline uint8_t checksum(const uint8_t *p,unsigned n){
    uint8_t v=0;while(n--)v^=*p++;return v;
}
inline bool validAddress(const uint8_t *p){
    bool nonzero=false,nonff=false;
    for(unsigned i=0;i<6;++i){nonzero|=p[i]!=0;nonff|=p[i]!=255;}
    return nonzero&&nonff;
}
inline bool validRecord(const uint8_t (&r)[12]){
    return memcmp(r,"HBP1",4)==0&&r[4]==1&&validAddress(r+5)&&r[11]==checksum(r,11);
}
}
