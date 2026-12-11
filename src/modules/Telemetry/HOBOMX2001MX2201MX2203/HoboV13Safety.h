#pragma once
#include <stdint.h>
namespace hobo_v13 {
constexpr uint32_t MAGIC=0x48313353u;
struct RetainedSafe {uint32_t magic,inverse;bool active()const{return magic==MAGIC&&inverse==~MAGIC;}void set(){inverse=~MAGIC;magic=MAGIC;}void clear(){magic=0;inverse=0;}};
inline bool expired(bool active,uint32_t started,uint32_t now,uint32_t limit){return active&&started&&uint32_t(now-started)>=limit;}
}
