#include "src/modules/CcaWaterQuality.h"
#include <cassert>
#include <cstring>
using namespace cca_water_quality;
int main(){
 uint8_t b[MAX_BYTES]={};b[0]='D';b[1]='Q';b[2]=1;b[3]=2;b[4]=1;b[5]=1;b[6]=42;b[8]=3;b[12]=1;b[14]=0x4a;b[15]=0x01;
 b[20]=1;b[24]=0x4a;b[25]=0x01;b[26]=50;b[28]=10;b[30]=1;
 View v;assert(parse(b,31,v));assert(v.sequence()==42&&v.state()==2&&v.suspect()&&v.missed()==3&&v.peak()==330);
 auto p=v.point(0);assert(p.utc==1&&p.distance==330&&p.spread==50&&p.mad==10&&p.quality==1);
 for(size_t n=0;n<31;n++)assert(!parse(b,n,v));
 assert(!parse(b,32,v));b[2]=2;assert(!parse(b,31,v));b[2]=1;b[30]=2;assert(!parse(b,31,v));b[30]=1;
 b[10]=1;assert(!parse(b,31,v));b[10]=0;b[28]=51;assert(!parse(b,31,v));b[28]=10;
 b[4]=0;b[12]=0;assert(parse(b,20,v)&&v.count()==0);
 b[4]=12;b[12]=12;for(int i=0;i<12;i++){b[20+i*11+4]=1;b[20+i*11+6]=10;b[20+i*11+8]=2;b[20+i*11+10]=0;}
 assert(parse(b,152,v));b[4]=13;assert(!parse(b,152,v));b[1]='S';assert(!parse(b,152,v));
}
