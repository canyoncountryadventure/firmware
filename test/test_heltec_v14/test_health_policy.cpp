#include "src/modules/CcaV14HealthPolicy.h"
#include <cassert>
int main() {
  CcaV14HealthPolicy p;
  assert(p.due(20000, 5, false) && p.fullDue(20000,5,false,false));
  p.begin(20000); p.finish(21000,true,true,5);
  assert(!p.due(920000,5,false)); assert(p.due(921000,5,false));
  assert(!p.fullDue(921000,5,false,false));
  p.begin(921000); p.finish(922000,true,false,5);
  assert(p.due(981000,6,false)); assert(p.fullDue(981000,6,false,false));
  p.begin(981000); p.finish(982000,false,true,6);
  assert(!p.due(1020000,6,false)); assert(p.due(1041000,6,false));
  assert(p.acknowledgedFailure==5);
  p.begin(1041000); p.finish(1042000,true,true,6);
  assert(!p.due(1102000,6,false)); assert(p.due(1102000,6,true));
  assert(p.fullDue(1102000,6,true,false));
  assert(p.fullDue(4642000,6,false,false));
  CcaV14HealthPolicy wrap; wrap.begin(UINT32_MAX-100); wrap.finish(UINT32_MAX-90,true,true,1);
  assert(!wrap.due(500,1,false)); assert(wrap.due(900000,1,false));
}
