#pragma once
#include <stdint.h>
namespace fishlake {
class AnalogAlarm {
public:
    static constexpr uint16_t LOW_MV=1800,HIGH_MV=2500;
    static constexpr uint8_t N=40;
    static constexpr uint32_t MAX_GAP_MS=50;
    enum Decision : uint8_t { UNRESOLVED, INACTIVE, ACTIVE };
    Decision decision=UNRESOLVED;
    uint16_t latest=0,average=0,minimum=0,maximum=0;
    uint8_t count=0;
    uint32_t lastSample=0;
    static uint16_t toMv(uint32_t code){
        if(code>1023)code=1023;
        return uint16_t((code*3600UL+512)/1024);
    }
    Decision sample(uint32_t now,uint16_t mv){
        if(count && uint32_t(now-lastSample)>MAX_GAP_MS){
            count=0;pos=0;sum=0;decision=UNRESOLVED;
        }
        lastSample=now;latest=mv;
        if(count==N)sum-=values[pos];else ++count;
        values[pos]=mv;sum+=mv;pos=(pos+1)%N;
        average=uint16_t((sum+count/2)/count);
        minimum=maximum=values[0];
        for(uint8_t i=1;i<count;++i){
            if(values[i]<minimum)minimum=values[i];
            if(values[i]>maximum)maximum=values[i];
        }
        if(count==N){
            if(average<=LOW_MV)decision=ACTIVE;
            else if(average>=HIGH_MV)decision=INACTIVE;
        }
        return decision;
    }
private:
    uint16_t values[N]={};
    uint32_t sum=0;
    uint8_t pos=0;
};
}
