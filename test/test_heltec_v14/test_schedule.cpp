#include "src/modules/CcaV14Schedule.h"
#include <cassert>
using namespace cca_v14_schedule;
int main(){
 State local,next; Remote cloud; cloud.revision=1;
 assert(valid(local)&&valid(cloud)); assert(reconcile(local,cloud,next)==Decision::Apply);
 local=next; local.slots[0]={1949224949UL,180,2,0};local.dirty=1;
 assert(valid(local));assert(reconcile(local,cloud,next)==Decision::None);
 cloud.revision=2;assert(reconcile(local,cloud,next)==Decision::Conflict);
 cloud.slots[0]=local.slots[0];assert(reconcile(local,cloud,next)==Decision::Apply&&!next.dirty);
 local=next;local.dirty=1;local.slots[0]={};cloud.revision=3;cloud.forceRevision=3;
 assert(reconcile(local,cloud,next)==Decision::Apply&&same(next.slots[0],cloud.slots[0]));
 cloud.slots[1]={1949224949UL,15,1,0};assert(!valid(cloud));
 cloud.slots[1]={1695962694UL,60,0,0};assert(!valid(cloud));
 cloud.slots[1]={1695962694UL,60,1,0};assert(valid(cloud));
 cloud.slots[2]={1683604927UL,16,0,0};assert(!valid(cloud));
 assert(valid(Slot{1252758033UL,15,5,0}));
 assert(valid(Slot{1683604927UL,60,0,0}));
 assert(valid(Slot{1683604927UL,60,3,0}));
 assert(valid(Slot{1683604927UL,60,4,0}));
 assert(valid(Slot{1683604927UL,60,5,0}));
 assert(valid(Slot{647393146UL,60,0,0})); // MX temperature or primary HOBO
 assert(valid(Slot{647393146UL,60,3,0})); // MX2001
 assert(valid(Slot{647393146UL,60,4,0})); // MX2501
 assert(valid(Slot{647393146UL,60,5,0})); // both HOBO slots
 assert(!valid(Slot{647393146UL,60,1,0})); // no ultrasonic
 assert(!valid(Slot{647393146UL,60,6,0}));
 assert(valid(Slot{1439303287UL,60,1,0}));
 assert(!valid(Slot{1439303287UL,60,0,0}));
 assert(!valid(Slot{1252758033UL,15,1,0}));
 assert(!valid(Slot{1683604927UL,15,6,0}));
 assert(!valid(Slot{1683604927UL,15,1,0}));
 assert(valid(Slot{1949224949UL,15,6,0}));
 assert(!valid(Slot{1695962694UL,15,4,0}));
 cloud.slots[0]={1949224949UL,15,6,0};cloud.slots[1]={1949224949UL,15,4,0};cloud.slots[2]={};assert(!valid(cloud));
}
