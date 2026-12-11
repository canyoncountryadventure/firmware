#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>
namespace fishlake {
constexpr uint32_t NODE = 1222051909UL;
enum State : uint8_t { NORMAL, ALARM, UNKNOWN };
enum Reason : uint8_t { BOOT, CHANGE, HEARTBEAT, DM };
struct Alarm { State state; Reason reason; uint32_t raw, seq, up_ms, changes, lost; };
inline const char *stateName(State s){return s==ALARM?"ALARM":s==NORMAL?"NORMAL":"UNKNOWN";}
inline const char *reasonName(Reason r){return r==BOOT?"BOOT":r==CHANGE?"CHANGE":r==HEARTBEAT?"HEARTBEAT":"DM";}
inline bool take(const char *&p,const char *s){size_t n=strlen(s);if(strncmp(p,s,n))return false;p+=n;return true;}
inline bool number(const char *&p,uint32_t &v){if(*p<'0'||*p>'9')return false;v=0;do{uint32_t n=uint32_t(*p-'0');if(v>(UINT32_MAX-n)/10)return false;v=v*10+n;++p;}while(*p>='0'&&*p<='9');return true;}
inline bool parse(const uint8_t *bytes,size_t n,Alarm &out){
    if(!bytes||n==0||n>=180)return false;
    char b[180]={};for(size_t i=0;i<n;i++){if(bytes[i]<32||bytes[i]>126)return false;b[i]=char(bytes[i]);}
    const char *p=b;Alarm a={};
    if(!take(p,"FLA1 state="))return false;
    if(take(p,"ALARM"))a.state=ALARM;else if(take(p,"NORMAL"))a.state=NORMAL;else if(take(p,"UNKNOWN"))a.state=UNKNOWN;else return false;
    if(!take(p," raw=")||!number(p,a.raw)||a.raw>1||!take(p," reason="))return false;
    if(take(p,"BOOT"))a.reason=BOOT;else if(take(p,"CHANGE"))a.reason=CHANGE;else if(take(p,"HEARTBEAT"))a.reason=HEARTBEAT;else if(take(p,"DM"))a.reason=DM;else return false;
    if(!take(p," seq=")||!number(p,a.seq)||!take(p," up_ms=")||!number(p,a.up_ms)||!take(p," changes=")||!number(p,a.changes)||!take(p," lost=")||!number(p,a.lost)||*p)return false;
    out=a;return true;
}
}
