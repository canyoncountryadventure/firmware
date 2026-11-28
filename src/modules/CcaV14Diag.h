#pragma once
#include <cstdint>
#include <cstdio>
#include <cstddef>
namespace cca_v14_diag {
constexpr size_t CAPACITY=201;
struct Snapshot {
    uint32_t boot,uptime,config,queue,free,largest,minimum,psram,allocations,fallbacks,failures,lastFailure;
    int reset,rssi,configHttp,healthHttp,legacyHttp,probeHttp,tlsError,socketError,lastHttp;
    bool ip,allocator;
    unsigned enabled,scheduled;
    char previous[25]={};
};
inline bool page1(const Snapshot &s,char *out,size_t n) {
    int k=std::snprintf(out,n,"DIAG 1/2 V14 b%lu up%lus reset%d\nPrev:%.24s\nIP%d RSSI%d cfg%lu HTTP c%d h%d v%d q%lu",
       (unsigned long)s.boot,(unsigned long)s.uptime,s.reset,s.previous,s.ip?1:0,s.rssi,
       (unsigned long)s.config,s.configHttp,s.healthHttp,s.legacyHttp,(unsigned long)s.queue);
    return k>=0&&size_t(k)<n&&size_t(k)<CAPACITY;
}
inline bool page2(const Snapshot &s,char *out,size_t n) {
    int k=std::snprintf(out,n,"DIAG 2/2 RAM %lu/%lu/%lu PS %lu a%d\nalloc%lu fb%lu fail%lu\nLast #%lu h%d t%d e%d\nDM%u sched%u",
       (unsigned long)s.free,(unsigned long)s.largest,(unsigned long)s.minimum,(unsigned long)s.psram,s.allocator?1:0,
       (unsigned long)s.allocations,(unsigned long)s.fallbacks,(unsigned long)s.failures,(unsigned long)s.lastFailure,
       s.lastHttp,s.tlsError,s.socketError,s.enabled,s.scheduled);
    return k>=0&&size_t(k)<n&&size_t(k)<CAPACITY;
}
}
