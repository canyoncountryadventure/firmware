#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
namespace seeed_air {
constexpr uint8_t ADDRESS=0x38;
constexpr uint16_t DEFAULT_MINUTES=60, MIN_MINUTES=5, MAX_MINUTES=1440;
inline bool validInterval(uint16_t v){return v==0||(v>=MIN_MINUTES&&v<=MAX_MINUTES);}
inline bool due(uint32_t now,uint32_t next){return int32_t(now-next)>=0;}
inline uint8_t crc8(const uint8_t* p,size_t n){
 uint8_t c=0xff;while(n--){c^=*p++;for(int i=0;i<8;i++)c=(c&0x80)?uint8_t((c<<1)^0x31):uint8_t(c<<1);}return c;
}
struct Reading{float c=0,rh=0;};
inline bool decode(const uint8_t* p,size_t n,Reading& r){
 if(n!=7||(p[0]&0x80)||!(p[0]&0x08)||crc8(p,6)!=p[6])return false;
 uint32_t rh=(uint32_t(p[1])<<12)|(uint32_t(p[2])<<4)|(p[3]>>4);
 uint32_t t=(uint32_t(p[3]&15)<<16)|(uint32_t(p[4])<<8)|p[5];
 Reading v;v.rh=float(rh)*100.0f/1048576.0f;v.c=float(t)*200.0f/1048576.0f-50.0f;
 if(v.c < -40.0f || v.c > 85.0f || v.rh < 0.0f || v.rh >100.0f)return false;
 r=v;return true;
}
enum class Command{Ignore,Help,Read,Status,Query,Set,Invalid};
inline Command parse(const uint8_t*p,size_t n,uint16_t& interval){
 char b[40]={};if(!p||!n||n>=sizeof(b))return Command::Ignore;
 size_t k=0;bool space=false;
 for(size_t i=0;i<n;i++){
  unsigned char c=p[i];
  if(c==' '||c=='\t'||c=='\r'||c=='\n'){space=k>0;continue;}
  if(!k&&c=='/')continue;
  if(c<32||c>126)return Command::Ignore;
  if(space)b[k++]=' ';
  space=false;
  b[k++]=char(c>='a'&&c<='z'?c-32:c);
 }
 if(strcmp(b,"AIR")==0||strcmp(b,"AIR HELP")==0)return Command::Help;
 if(strcmp(b,"AIR READ")==0)return Command::Read;
 if(strcmp(b,"AIR STATUS")==0)return Command::Status;
 if(strcmp(b,"AIR AUTO")==0)return Command::Query;
 if(strncmp(b,"AIR AUTO ",9)!=0)return strncmp(b,"AIR ",4)==0?Command::Invalid:Command::Ignore;
 const char*a=b+9;
 if(strcmp(a,"OFF")==0||strcmp(a,"0")==0){interval=0;return Command::Set;}
 if(strcmp(a,"ON")==0){interval=DEFAULT_MINUTES;return Command::Set;}
 if(!*a)return Command::Invalid;
 uint32_t value=0;for(;*a;a++){if(*a<'0'||*a>'9')return Command::Invalid;value=value*10+uint32_t(*a-'0');if(value>MAX_MINUTES)return Command::Invalid;}
 if(!validInterval(uint16_t(value)))return Command::Invalid;
 interval=uint16_t(value);return Command::Set;
}
}
