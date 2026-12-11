#pragma once
// Alternating, checksummed flash records for Fishlake RAK V3 calibration and totals.
// Different filenames from V2 alarm settings; never modify /fishlake-v2-*.
#include "FishlakePumpMonitor.h"
#include "FSCommon.h"
#include "SafeFile.h"
#include "SPILock.h"
#include "concurrency/LockGuard.h"
#include <stdint.h>

namespace flpumpstore {
struct State {
    flpump::Calibration config[2];
    uint64_t runtimeMs[2] = {0,0};
    uint32_t starts[2] = {0,0};
    uint32_t minutes = 15;
};
static constexpr uint32_t MAGIC = 0x33504c46UL;
static constexpr unsigned WORDS = 20;
static constexpr const char *PATHS[2] = {"/fishlake-pump-v3-a","/fishlake-pump-v3-b"};
inline uint32_t hash(const uint32_t *w) {
    uint32_t h=2166136261u;
    for(unsigned i=0;i<WORDS-1;++i)for(unsigned b=0;b<4;++b){h^=(w[i]>>(8*b))&255u;h*=16777619u;}
    return h;
}
inline bool valid(const State &s) {
    if(!s.config[0].valid() || !s.config[1].valid())return false;
    return s.minutes==5||s.minutes==10||s.minutes==15||s.minutes==30||s.minutes==60;
}
inline void pack(uint32_t *w,const State &s,uint32_t rev) {
    for(unsigned i=0;i<WORDS;++i)w[i]=0;
    w[0]=MAGIC;w[1]=rev;w[2]=s.minutes;
    for(unsigned i=0;i<2;++i){
        const unsigned b=3+5*i;const auto &c=s.config[i];
        w[b]=c.zero;w[b+1]=c.milli_per_count_x1000;w[b+2]=c.on_ma;
        w[b+3]=c.off_ma;w[b+4]=c.fault_ma;
        const unsigned r=13+3*i;
        w[r]=uint32_t(s.runtimeMs[i]);w[r+1]=uint32_t(s.runtimeMs[i]>>32);w[r+2]=s.starts[i];
    }
    w[WORDS-1]=hash(w);
}
inline bool unpack(const uint32_t *w,State &s,uint32_t &rev) {
    if(w[0]!=MAGIC||!w[1]||hash(w)!=w[WORDS-1])return false;
    State t{};t.minutes=w[2];
    for(unsigned i=0;i<2;++i){
        unsigned b=3+5*i;auto &c=t.config[i];
        c.zero=w[b];c.milli_per_count_x1000=w[b+1];
        c.on_ma=w[b+2];c.off_ma=w[b+3];c.fault_ma=w[b+4];
        unsigned r=13+3*i;t.runtimeMs[i]=uint64_t(w[r])|(uint64_t(w[r+1])<<32);t.starts[i]=w[r+2];
    }
    if(!valid(t))return false;
    s=t;rev=w[1];return true;
}
class Storage {
public:
    int slot=-1;
    uint32_t revision=0;
    bool error=false;
    bool read(unsigned i,State &s,uint32_t &rev) {
        concurrency::LockGuard guard(spiLock);
        auto f=FSCom.open(PATHS[i],FILE_O_READ);
        if(!f)return false;
        uint32_t w[WORDS]={};
        for(unsigned k=0;k<WORDS;++k)for(unsigned j=0;j<4;++j){
            int c=f.read();if(c<0){f.close();return false;}
            w[k]|=uint32_t(c)<<(8*j);
        }
        bool exact=f.read()<0;f.close();
        return exact&&unpack(w,s,rev);
    }
    State load() {
        State a{},b{};uint32_t ra=0,rb=0;
        const bool va=read(0,a,ra),vb=read(1,b,rb);
        if(vb&&(!va||int32_t(rb-ra)>0)){slot=1;revision=rb;return b;}
        if(va){slot=0;revision=ra;return a;}
        {concurrency::LockGuard guard(spiLock);error=FSCom.exists(PATHS[0])||FSCom.exists(PATHS[1]);}
        return State{};
    }
    bool save(const State &s) {
        if(!valid(s))return false;
        const unsigned next=slot==0?1:0;
        uint32_t w[WORDS];pack(w,s,revision+1);
        uint8_t bytes[WORDS*4];
        for(unsigned i=0;i<WORDS;++i)for(unsigned b=0;b<4;++b)bytes[4*i+b]=uint8_t(w[i]>>(8*b));
        SafeFile f(PATHS[next]);
        const size_t written=f.write(bytes,sizeof(bytes));const bool closed=f.close();
        State confirm{};uint32_t r=0;
        if(written!=sizeof(bytes)||!closed||!read(next,confirm,r)||r!=revision+1) {
            error=true;return false;
        }
        slot=int(next);revision=r;error=false;return true;
    }
};
} // namespace flpumpstore
