#include "src/mesh/SeeedPrefsJournal.h"
#include <cassert>
#include <vector>
#include <algorithm>
using namespace seeed_prefs;
struct Store {
 std::vector<uint8_t> slot[2];int failAfter=-1, unreadable=-1,writes=0;bool corruptWrite=false;
 size_t size(const char*,int i){return slot[i].size();}
 bool read(const char*,int i,uint8_t*p,size_t n){if(i==unreadable||n!=slot[i].size())return false;memcpy(p,slot[i].data(),n);return true;}
 bool replace(const char*,int i,const uint8_t*p,size_t n){
   ++writes;size_t k=failAfter<0?n:std::min(n,size_t(failAfter));
   slot[i].assign(p,p+k);if(corruptWrite&&k)slot[i].back()^=1;return k==n;
 }
};
int main(){
 const uint8_t a[]={1,2,3,4},b[]={5,6,7,8},c[]={9,10,11,12};Store s;
 assert(save(s,"cfg",a,sizeof(a),100));assert(save(s,"cfg",a,sizeof(a),100));assert(s.writes==2);
 assert(save(s,"cfg",a,sizeof(a),100)&&s.writes==2);
 assert(save(s,"cfg",b,sizeof(b),100));auto r=load(s,"cfg",100);assert(r.valid&&r.generation==3&&!memcmp(r.bytes.get(),b,4));
 // Cut power at every byte boundary during inactive-slot replacement.
 for(int k=0;k<int(HEADER+sizeof(c));++k){Store f=s;f.failAfter=k;assert(!save(f,"cfg",c,sizeof(c),100));auto v=load(f,"cfg",100);assert(v.valid&&v.generation==3&&!memcmp(v.bytes.get(),b,4));}
 Store f=s;f.corruptWrite=true;assert(!save(f,"cfg",c,sizeof(c),100));assert(load(f,"cfg",100).generation==3);
 f=s;f.slot[0].back()^=1;assert(load(f,"cfg",100).generation==2);
 f=s;f.unreadable=0;int writes=f.writes;assert(!save(f,"cfg",c,sizeof(c),100)&&f.writes==writes);
 f=s;assert(save(f,"cfg",c,sizeof(c),100));assert(load(f,"cfg",100).generation==4);
 assert(newer(0,0xffffffffu)&&!newer(0xffffffffu,0));assert(latest(false,0,false,0)==-1);
 uint8_t h[HEADER];header(h,7,a,4);assert(valid(h,a,4,4));h[4]^=1;assert(!valid(h,a,4,4));
 // Lock/unlock tombstone: latest record wins instead of resurrecting stale legacy lock.
 Store lock;uint8_t locked[]={1,2,3},unlocked[]={0,0,0};
 assert(save(lock,"lock",locked,3,3));assert(save(lock,"lock",unlocked,3,3));assert(load(lock,"lock",3).bytes[0]==0);
}
