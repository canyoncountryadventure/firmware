#include "src/modules/CcaPH1.h"
#include <cassert>
static void put(uint8_t*p,float f){uint32_t v;memcpy(&v,&f,4);p[0]=v>>24;p[1]=v>>16;p[2]=v>>8;p[3]=v;}
int main(){
 uint8_t p[23]={'P','H',1};put(p+3,4.03f);put(p+7,20.65f);put(p+11,160.44f);
 uint8_t mac[6]={0xd6,0x72,0x72,0x0f,0xfd,0x05};memcpy(p+15,mac,6);p[21]=0x12;p[22]=0x34;
 cca_ph1::Reading v;assert(cca_ph1::parse(p,23,v));assert(v.ph==4.03f&&v.temperatureC==20.65f&&v.electrodeMv==160.44f&&v.sequence==0x1234&&memcmp(v.mac,mac,6)==0);
 assert(!cca_ph1::parse(p,22,v));p[2]=2;assert(!cca_ph1::parse(p,23,v));p[2]=1;
 put(p+3,NAN);assert(!cca_ph1::parse(p,23,v));put(p+3,14.01f);assert(!cca_ph1::parse(p,23,v));put(p+3,7);
 put(p+7,61);assert(!cca_ph1::parse(p,23,v));put(p+7,20);put(p+11,513);assert(!cca_ph1::parse(p,23,v));put(p+11,-160);
 assert(cca_ph1::parse(p,23,v));memset(p+15,0,6);assert(!cca_ph1::parse(p,23,v));
}
