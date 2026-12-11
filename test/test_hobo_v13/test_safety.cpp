#include "src/modules/Telemetry/HOBOMX2001MX2201MX2203/HoboV13Safety.h"
#include <cassert>
int main(){using namespace hobo_v13;RetainedSafe r{};assert(!r.active());r.set();assert(r.active());r.inverse^=1;assert(!r.active());r.set();r.clear();assert(!r.active());assert(!expired(false,100,100000,60000));assert(!expired(true,100,60099,60000));assert(expired(true,100,60100,60000));assert(expired(true,0xfffffff0u,0x20u,48u));}
