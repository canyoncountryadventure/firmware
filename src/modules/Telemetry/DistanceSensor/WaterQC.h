#pragma once
#include <algorithm>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
namespace WaterQC {
enum Mode : uint32_t { INSTANT, MEDIAN15, MEDIAN30, MEDIAN60, ADAPTIVE };
enum State : uint8_t { NORMAL, WATCH, FLOOD, RECOVERY };
struct Settings {
 uint32_t mode=INSTANT, sample=900, report=3600, floodSample=300, floodReport=300, recoverySample=300, recoveryReport=900, hold=1800;
 uint32_t spread=50,mad=10,jump=50,rise=50,sustained=100,quiet=20,mean=0,force=0,extended=0;
 int32_t high=INT32_MAX,clear=INT32_MIN;
};
inline bool valid(const Settings&s){
 auto timing=[](uint32_t a,uint32_t b){return a>=60&&b>=a&&b<=10800&&b%a==0&&b/a<=180;};
 return s.mode<=ADAPTIVE&&timing(s.sample,s.report)&&timing(s.floodSample,s.floodReport)&&timing(s.recoverySample,s.recoveryReport)&&s.hold>=300&&s.hold<=86400&&s.spread>=5&&s.spread<=2000&&s.mad>=1&&s.mad<=s.spread&&s.jump>=5&&s.jump<=2000&&s.rise>=5&&s.rise<=2000&&s.sustained>=s.rise&&s.sustained<=10000&&s.quiet<=s.rise&&s.mean<=1&&s.force<=1&&s.extended<=1&&(s.clear==INT32_MIN||s.high==INT32_MAX||s.clear<s.high);
}
// Intervals are far below half the 32-bit clock range. Reject a timestamp
// that is just ahead of now (e.g. a concurrent reset or an older clock snapshot).
// A genuine millis() rollover still produces a small positive elapsed value.
inline bool elapsedDue(uint32_t now,uint32_t since,uint32_t interval){
 const uint32_t elapsed=now-since;
 return elapsed<0x80000000UL&&elapsed>=interval;
}
inline uint32_t delta(uint32_t a,uint32_t b){return a>b?a-b:b-a;}
inline uint32_t median(uint32_t*a,size_t n){std::sort(a,a+n);return n%2?a[n/2]:uint32_t((uint64_t(a[n/2-1])+a[n/2]+1)/2);}
inline uint32_t mad(const uint32_t*a,size_t n,uint32_t m){uint32_t d[20];for(size_t i=0;i<n;i++)d[i]=delta(a[i],m);return median(d,n);}
struct Gate{
 enum Result{ACCEPT,RETRY,REJECT};uint8_t attempts=0;bool candidate=false;uint32_t prior=0;
 Result check(const Settings&s,bool enough,uint32_t m,uint32_t spread,uint32_t dev,bool baseline,uint32_t last,bool cal,bool alarm){
  ++attempts;
  bool clean=enough&&spread<=s.spread&&dev<=s.mad&&(!cal||spread<=20);
  bool abrupt=!cal&&((baseline&&delta(last,m)>s.jump)||alarm);
  if(clean&&!abrupt)return ACCEPT;
  if(clean&&abrupt&&candidate&&(delta(prior,m)<=s.jump/2||(baseline&&prior<last&&m<prior)))return ACCEPT;
  candidate=clean&&abrupt;prior=m;return attempts>=3?REJECT:RETRY;
 }
};
struct Point{uint32_t ms,utc,distance;uint16_t spread,mad;};
// DM history is independent of the AUTO window.
struct Rolling {
 Point p[180]={}; uint16_t count=0,head=0; bool blocked=false;
 void clear(){count=head=0;blocked=false;}
 void add(Point v){p[head]=v;head=(head+1)%180;if(count<180)++count;blocked=false;}
 struct Summary {uint32_t distance=0,ageMs=0;uint16_t count=0,spread=0,mad=0;};
 Summary read(uint32_t now,uint32_t sampleMs,uint32_t windowMs,uint16_t limit,bool latestOnly) const {
  Summary out{};
  if(blocked||!count||!sampleMs||!windowMs||!limit)return out;
  const uint32_t age=now-p[(head+179)%180].ms;
  if(age>=0x80000000UL||age>sampleMs+60000UL||age>=windowMs)return out;
  uint64_t sum=0;out.ageMs=age;
  for(uint16_t i=0;i<count&&out.count<limit;++i){
   const Point &v=p[(head+179-i)%180];const uint32_t a=now-v.ms;
   if(a>=0x80000000UL||a>=windowMs)break;
   sum+=v.distance;++out.count;
   out.spread=std::max(out.spread,v.spread);out.mad=std::max(out.mad,v.mad);
   if(latestOnly)break;
  }
  if(out.count)out.distance=uint32_t((sum+out.count/2)/out.count);
  return out;
 }
};
struct Engine{
 State state=NORMAL;bool baseline=false,uncertain=false,event=false,stable=false;
 uint32_t last=0,lastMs=0,pre=0,peak=0,peakUtc=0,stableMs=0;
 Rolling dm;
 Point p[180]={},history[32]={};uint16_t count=0,missed=0;uint8_t hn=0,head=0;
 void clearWindow(){count=missed=0;}
 void reset(){state=NORMAL;baseline=uncertain=event=stable=false;hn=head=0;clearWindow();dm.clear();}
 uint32_t sample(const Settings&s,uint32_t legacy)const{
  switch(s.mode){case INSTANT:return legacy;case MEDIAN15:return 300;case MEDIAN30:return 600;case MEDIAN60:return 900;default:return state==NORMAL?s.sample:state==RECOVERY?s.recoverySample:s.floodSample;}
 }
 uint32_t report(const Settings&s,uint32_t legacy)const{
  switch(s.mode){case INSTANT:return legacy;case MEDIAN15:return 900;case MEDIAN30:return 1800;case MEDIAN60:return 3600;default:return state==NORMAL?s.report:state==RECOVERY?s.recoveryReport:s.floodReport;}
 }
 bool trigger(const Settings&s,uint32_t d,uint32_t now,bool cal,int32_t stage)const{
  if(s.mode!=ADAPTIVE)return false;
  if(s.force||(cal&&stage>=s.high))return true;
  if(!baseline)return false;
  if(last>d&&last-d>=s.rise&&now-lastMs<=sample(s,0)*1000UL+120000UL)return true;
  for(uint8_t i=0;i<hn;i++)if(now-history[i].ms<=1800000UL&&history[i].distance>d&&history[i].distance-d>=s.sustained)return true;
  return false;
 }
 bool fail(const Settings&s,bool suspect){
  if(missed<65535)++missed;
  stable=false;
  if(s.mode==ADAPTIVE&&suspect){uncertain=true;if(state==NORMAL){state=WATCH;return true;}}
  return false;
 }
 bool accept(const Settings&s,Point v,bool cal,int32_t stage){
  State old=state;bool alarm=trigger(s,v.distance,v.ms,cal,stage);
  if(s.mode==ADAPTIVE){
   if(state==NORMAL||state==WATCH){
    if(alarm){state=FLOOD;event=true;pre=baseline?last:v.distance;peak=v.distance;peakUtc=v.utc;}
    else if(state==WATCH)state=NORMAL;
   }else{
    if(v.distance<peak){peak=v.distance;peakUtc=v.utc;}
    bool rise=baseline&&last>v.distance&&last-v.distance>=s.rise;
    bool high=cal&&stage>=s.high;
    bool below=cal&&s.clear!=INT32_MIN?stage<=s.clear:uint64_t(v.distance)+s.quiet>=pre;
    if(state==RECOVERY&&(rise||high||s.force||!below)){state=FLOOD;stable=false;}
    else if(state==FLOOD&&!s.force&&!rise&&!high&&below){state=RECOVERY;stable=false;}
    if(state==RECOVERY){
     if(!baseline||delta(last,v.distance)>s.quiet)stable=false;
     else if(!stable){stable=true;stableMs=v.ms;}
     else if(v.ms-stableMs>=s.hold*1000UL){state=NORMAL;stable=false;}
    }
   }
  }
  baseline=true;uncertain=false;last=v.distance;lastMs=v.ms;
  history[head]=v;head=(head+1)%32;if(hn<32)++hn;
  if(count==180){for(uint16_t i=1;i<180;i++)p[i-1]=p[i];--count;if(missed<65535)++missed;}
  p[count++]=v;return old!=state;
 }
 uint32_t aggregate(bool mean)const{if(!count)return 0;uint32_t d[180];uint64_t sum=0;for(uint16_t i=0;i<count;i++){d[i]=p[i].distance;sum+=d[i];}return mean?uint32_t((sum+count/2)/count):median(d,count);}
};
}
