#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
namespace cca_ph1 {
struct Reading {float ph,temperatureC,electrodeMv;uint8_t mac[6];uint16_t sequence;};
inline float f32(const uint8_t*p){
 uint32_t bits=(uint32_t(p[0])<<24)|(uint32_t(p[1])<<16)|(uint32_t(p[2])<<8)|p[3];
 float v;static_assert(sizeof(v)==4,"float32 required");memcpy(&v,&bits,4);return v;
}
inline bool parse(const uint8_t*p,size_t n,Reading &out){
 if(!p||n!=23||p[0]!='P'||p[1]!='H'||p[2]!=1)return false;
 Reading v={};v.ph=f32(p+3);v.temperatureC=f32(p+7);v.electrodeMv=f32(p+11);
 if(!isfinite(v.ph)||v.ph<0||v.ph>14||!isfinite(v.temperatureC)||v.temperatureC< -20||v.temperatureC>60||!isfinite(v.electrodeMv)||v.electrodeMv< -512||v.electrodeMv>512)return false;
 bool nonzero=false,nonff=false;for(unsigned i=0;i<6;i++){v.mac[i]=p[15+i];nonzero|=v.mac[i]!=0;nonff|=v.mac[i]!=255;}
 if(!nonzero||!nonff)return false;
 v.sequence=(uint16_t(p[21])<<8)|p[22];out=v;return true;
}
}
