#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>
namespace fishlake {
constexpr uint32_t NODE = 1222051909UL;
constexpr uint32_t SEEED = 3257761772UL;
constexpr uint32_t STATION = SEEED; // Doctor Creek station replacement
constexpr size_t STATION_INDEX = 1;
constexpr size_t NODE_COUNT=2;
constexpr uint32_t NODES[NODE_COUNT]={NODE,SEEED};
inline int nodeIndex(uint32_t n){return n==NODE?0:n==SEEED?1:-1;}
constexpr uint32_t HUB = 2454991152UL; // FSLKBSN !92543130, test gateway
constexpr size_t WIRE_BYTES = 24;
inline bool dmRoute(uint32_t from,uint32_t to,uint32_t self,uint8_t ch,bool pki){return from!=0&&from!=self&&to==self&&(pki?ch==0:ch<=1);}
inline bool alarmRoute(uint32_t from,uint32_t to,uint32_t self,uint8_t ch,bool pki){return nodeIndex(from)>=0&&to==self&&self==HUB&&ch==0&&pki;}
enum State : uint8_t { STATE_NORMAL, STATE_ALARM, STATE_UNKNOWN };
enum Reason : uint8_t { REASON_BOOT, REASON_CHANGE, REASON_HEARTBEAT, REASON_DM };
struct Alarm { State state; Reason reason; uint32_t raw, seq, up_ms, changes, lost; };
inline void put32(uint8_t *p,uint32_t v){for(unsigned i=0;i<4;++i)p[i]=uint8_t(v>>(8*i));}
inline uint32_t get32(const uint8_t *p){uint32_t v=0;for(unsigned i=0;i<4;++i)v|=uint32_t(p[i])<<(8*i);return v;}
inline bool encodeWire(const Alarm &a,uint8_t *b,size_t n){
 if(!b||n!=WIRE_BYTES||a.state>STATE_UNKNOWN||a.reason>REASON_HEARTBEAT||a.raw>1)return false;
 b[0]='F';b[1]='L';b[2]='A';b[3]=1;b[4]=uint8_t(a.state);b[5]=uint8_t(a.reason);b[6]=uint8_t(a.raw);b[7]=0;
 put32(b+8,a.seq);put32(b+12,a.up_ms);put32(b+16,a.changes);put32(b+20,a.lost);return true;
}
inline bool decodeWire(const uint8_t *b,size_t n,Alarm &a){
 if(!b||n!=WIRE_BYTES||b[0]!='F'||b[1]!='L'||b[2]!='A'||b[3]!=1||b[4]>STATE_UNKNOWN||b[5]>REASON_HEARTBEAT||b[6]>1||b[7]!=0)return false;
 a={State(b[4]),Reason(b[5]),b[6],get32(b+8),get32(b+12),get32(b+16),get32(b+20)};return true;
}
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
