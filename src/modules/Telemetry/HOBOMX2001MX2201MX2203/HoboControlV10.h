#pragma once
#include "HoboDualSchedule.h"
#include <stdint.h>
#include <string.h>
namespace hobo_v10 {
constexpr uint8_t LEVEL=1, PH=2, BOTH=3;
constexpr uint32_t VISIT_MS=45000, MANUAL_VISIT_MS=110000, RETRY_MS=60000;
struct Config {
    uint8_t configured=0, enabled=0, mac[2][6]={};
    bool valid() const {
        if ((configured & ~BOTH) || (enabled & ~configured)) return false;
        for(unsigned i=0;i<2;i++) if ((configured&(1U<<i))&&!hobo_dual::validAddress(mac[i])) return false;
        return configured!=BOTH || memcmp(mac[0],mac[1],6)!=0;
    }
    int find(const uint8_t *a) const {
        for(unsigned i=0;i<2;i++) if((configured&(1U<<i))&&memcmp(mac[i],a,6)==0)return i;
        return -1;
    }
    bool lock(unsigned slot,const uint8_t *a) {
        if(slot>1||!hobo_dual::validAddress(a))return false;
        int other=find(a);if(other>=0&&unsigned(other)!=slot)return false;
        memcpy(mac[slot],a,6);configured|=1U<<slot;enabled|=1U<<slot;return true;
    }
    void unlock(unsigned i){configured&=~(1U<<i);enabled&=~(1U<<i);memset(mac[i],0,6);}
    void encode(uint8_t (&r)[19]) const {
        memcpy(r,"HB10",4);r[4]=configured;r[5]=enabled;memcpy(r+6,mac,12);r[18]=hobo_dual::checksum(r,18);
    }
    bool decode(const uint8_t (&r)[19]){
        if(memcmp(r,"HB10",4)||r[18]!=hobo_dual::checksum(r,18))return false;
        Config c;c.configured=r[4];c.enabled=r[5];memcpy(c.mac,r+6,12);
        if(!c.valid())return false;
        *this=c;return true;
    }
};
inline int hex(char c){return c>='0'&&c<='9'?c-'0':c>='A'&&c<='F'?c-'A'+10:c>='a'&&c<='f'?c-'a'+10:-1;}
inline bool parseMac(const char *s,uint8_t (&a)[6]){
    if(strlen(s)!=17)return false;
    for(unsigned i=0;i<6;i++){int h=hex(s[i*3]),l=hex(s[i*3+1]);if(h<0||l<0||(i<5&&s[i*3+2]!=':'))return false;a[5-i]=uint8_t(h*16+l);}
    return hobo_dual::validAddress(a);
}
inline bool waiting(uint32_t now,uint32_t until){return until && !hobo_dual::reached(now,until);}
inline uint32_t remaining(uint32_t now,uint32_t until){return waiting(now,until)?(until-now+999)/1000:0;}
inline uint8_t available(const Config &c,const uint32_t (&pause)[2],uint32_t now){
    uint8_t m=c.enabled;for(unsigned i=0;i<2;i++)if(waiting(now,pause[i]))m&=~(1U<<i);return m;
}
inline unsigned first(uint8_t mask){return mask&LEVEL?0:1;}
inline bool shouldSwitch(bool ready,bool currentManual,bool otherManual,bool otherDue,bool expired,bool otherEligible){
    return otherEligible && (expired || (ready&&!currentManual&&(otherManual||otherDue)));
}
}
