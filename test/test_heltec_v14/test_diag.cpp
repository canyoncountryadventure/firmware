#include "src/modules/CcaV14Diag.h"
#include <cassert>
#include <cstring>
#include <climits>
int main(){
 cca_v14_diag::Snapshot s{};
 s.boot=s.uptime=s.config=s.queue=s.free=s.largest=s.minimum=s.psram=s.allocations=s.fallbacks=s.failures=s.lastFailure=UINT32_MAX;
 s.reset=s.rssi=s.configHttp=s.healthHttp=s.legacyHttp=s.probeHttp=s.tlsError=s.socketError=s.lastHttp=INT_MIN;
 s.enabled=11;s.scheduled=4;std::memset(s.previous,'x',24);
 char a[201]={},b[201]={};
 assert(cca_v14_diag::page1(s,a,sizeof(a)));assert(cca_v14_diag::page2(s,b,sizeof(b)));
 assert(std::strlen(a)+35<=255&&std::strlen(b)+35<=255);
 assert(!cca_v14_diag::page1(s,a,10));
}
