#pragma once
#include "configuration.h"
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1) && defined(ARCH_ESP32) && HAS_WIFI
#include <Preferences.h>
#include <cstring>
#include "fishlake_ca_bundle.h"
namespace fishlake {
inline bool validKey(const char *p,size_t capacity){
    if(!p||capacity<31||strnlen(p,capacity)!=30||strncmp(p,"fl_",3))return false;
    for(size_t i=3;i<30;i++){
        char c=p[i];
        if(!((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'||c=='-'))return false;
    }
    return true;
}
inline char *keyCache(){static char buf[31]={};return buf;}
inline bool &keyLoaded(){static bool loaded=false;return loaded;}
inline const char *key(){
    if(!keyLoaded()){
        Preferences p;
        if(p.begin("fl_gateway_key",true)){
            String s=p.getString("token","");
            p.end();
            if(s.length()==30&&validKey(s.c_str(),31))memcpy(keyCache(),s.c_str(),31);
        }
        keyLoaded()=true;
    }
    return keyCache();
}
inline bool setKey(const char *p,size_t capacity){
    if(!validKey(p,capacity))return false;
    Preferences pref;if(!pref.begin("fl_gateway_key",false))return false;
    bool ok=pref.putString("token",p)==30;
    if(ok)ok=pref.getString("token","")==p;
    pref.end();
    if(ok){memcpy(keyCache(),p,31);keyLoaded()=true;}
    return ok;
}
constexpr const char *HOST="https://cces-fishlake-sentinel.raspy-lake-a7f4.workers.dev";
}
#endif
