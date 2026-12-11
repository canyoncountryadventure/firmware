#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>
namespace fishlake {
constexpr uint32_t NODE = 1222051909UL;
enum State : uint8_t { STATE_NORMAL, STATE_ALARM, STATE_UNKNOWN };
enum Reason : uint8_t { REASON_BOOT, REASON_CHANGE, REASON_HEARTBEAT, REASON_DM };
struct Alarm { State state; Reason reason; uint32_t raw, seq, up_ms, changes, lost; };
inline const char *stateName(State s){return s==STATE_ALARM?"ALARM":s==STATE_NORMAL?"NORMAL":"UNKNOWN";}
inline const char *reasonName(Reason r){return r==REASON_BOOT?"BOOT":r==REASON_CHANGE?"CHANGE":r==REASON_HEARTBEAT?"HEARTBEAT":"DM";}
inline bool take(const char *&p,const char *s){size_t n=strlen(s);if(strncmp(p,s,n))return false;p+=n;return true;}
inline bool number(const char *&p,uint32_t &v){if(*p<'0'||*p>'9')return false;v=0;do{uint32_t n=uint32_t(*p-'0');if(v>(UINT32_MAX-n)/10)return false;v=v*10+n;++p;}while(*p>='0'&&*p<='9');return true;}
inline bool parse(const uint8_t *bytes,size_t n,Alarm &out){
    if(!bytes||n==0||n>=180)return false;
    char b[180]={};for(size_t i=0;i<n;i++){if(bytes[i]<32||bytes[i]>126)return false;b[i]=char(bytes[i]);}
    const char *p=b;Alarm a={};
    if(!take(p,"FLA1 state="))return false;
    if(take(p,"ALARM"))a.state=STATE_ALARM;else if(take(p,"NORMAL"))a.state=STATE_NORMAL;else if(take(p,"UNKNOWN"))a.state=STATE_UNKNOWN;else return false;
    if(!take(p," raw=")||!number(p,a.raw)||a.raw>1||!take(p," reason="))return false;
    if(take(p,"BOOT"))a.reason=REASON_BOOT;else if(take(p,"CHANGE"))a.reason=REASON_CHANGE;else if(take(p,"HEARTBEAT"))a.reason=REASON_HEARTBEAT;else if(take(p,"DM"))a.reason=REASON_DM;else return false;
    if(!take(p," seq=")||!number(p,a.seq)||!take(p," up_ms=")||!number(p,a.up_ms)||!take(p," changes=")||!number(p,a.changes)||!take(p," lost=")||!number(p,a.lost)||*p)return false;
    out=a;return true;
}
}
