#pragma once
#include "configuration.h"
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1) && defined(ARCH_ESP32) && HAS_WIFI
#include "NodeDB.h"
#include <cstring>
#include "fishlake_ca_bundle.h"
namespace fishlake {
inline const char *key(){
    // Local USB/app provisioning via the otherwise unused MQTT password setting.
    // MQTT must remain disabled. Never store any Moab key or commit this secret.
    const char *p=moduleConfig.mqtt.password;
    if(moduleConfig.mqtt.enabled||strncmp(p,"fl_",3)||strnlen(p,sizeof(moduleConfig.mqtt.password))!=30)return "";
    return p;
}
constexpr const char *HOST="https://cces-fishlake-sentinel.raspy-lake-a7f4.workers.dev";
}
#endif
