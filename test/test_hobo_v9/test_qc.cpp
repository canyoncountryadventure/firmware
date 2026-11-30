#include "WaterQC.h"
#include <cassert>
using namespace WaterQC;
int main(){
 Settings s;assert(valid(s));s.mode=ADAPTIVE;
 uint32_t a[20];for(int i=0;i<20;i++)a[i]=2890+i%3;auto m=median(a,20);assert(m==2891&&mad(a,20,m)==1);
 Gate g;assert(g.check(s,true,3258,367,2,true,2890,false,false)==Gate::RETRY);assert(g.check(s,true,2891,4,1,true,2890,false,false)==Gate::ACCEPT);
 Gate b;for(int i=0;i<2;i++)assert(b.check(s,true,3258,367,2,true,2890,false,false)==Gate::RETRY);assert(b.check(s,true,3258,367,2,true,2890,false,false)==Gate::REJECT);
 Gate f;assert(f.check(s,true,2700,4,1,true,2890,false,true)==Gate::RETRY);assert(f.check(s,true,2680,4,1,true,2890,false,true)==Gate::ACCEPT);
 Gate cal;assert(cal.check(s,true,2890,35,2,false,0,true,false)==Gate::RETRY);
 Engine e;assert(!e.accept(s,{1000,0,2890,4,1},false,0));assert(e.accept(s,{901000,0,2700,4,1},false,0)&&e.state==FLOOD);
 assert(e.sample(s,0)==300&&e.report(s,0)==300);e.accept(s,{1201000,0,2600,4,1},false,0);assert(e.peak==2600);
 assert(e.accept(s,{1501000,0,2885,4,1},false,0)&&e.state==RECOVERY);
 for(unsigned i=1;i<=7;i++)e.accept(s,{1501000+i*300000,0,2890,4,1},false,0);assert(e.state==NORMAL);
 e.reset();assert(e.fail(s,true)&&e.state==WATCH);assert(e.accept(s,{100,0,2890,4,1},false,0)&&e.state==NORMAL);
 e.reset();e.accept(s,{1,0,1000,0,0},false,0);e.accept(s,{2,0,1010,0,0},false,0);e.accept(s,{3,0,1100,0,0},false,0);assert(e.aggregate(false)==1010&&e.aggregate(true)==1037);
 s.sample=100;assert(valid(s));s.sample=101;assert(!valid(s));
}
