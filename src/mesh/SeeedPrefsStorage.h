#pragma once
#include "FSCommon.h"
#include "SeeedPrefsJournal.h"
#include <power/PowerHAL.h>
#if defined(SEEED_PREFS_V7)
namespace seeed_prefs {
struct FlashStore {
 static String path(const char*base,int slot){return String(base)+(slot==0?".a":".b");}
 size_t size(const char*base,int slot){auto f=FSCom.open(path(base,slot).c_str(),FILE_O_READ);if(!f)return FSCom.exists(path(base,slot).c_str())?SIZE_MAX:0;size_t n=f.size();f.close();return n;}
 bool read(const char*base,int slot,uint8_t*p,size_t n){auto f=FSCom.open(path(base,slot).c_str(),FILE_O_READ);if(!f)return false;bool ok=f.size()==n&&f.read(p,n)==n;f.close();return ok;}
 bool replace(const char*base,int slot,const uint8_t*p,size_t n){
   if(!powerHAL_isPowerLevelSafe())return false;
   String name=path(base,slot);
   if(FSCom.exists(name.c_str())&&!FSCom.remove(name.c_str()))return false;
   auto f=FSCom.open(name.c_str(),FILE_O_WRITE);if(!f)return false;
   bool ok=f.write(static_cast<const uint8_t*>(p),n)==n;
   f.flush();f.close();return ok;
 }
 bool erase(const char*base){
   bool ok=true;for(int i=0;i<2;++i){String name=path(base,i);if(FSCom.exists(name.c_str()))ok=FSCom.remove(name.c_str())&&ok;}return ok;
 }
};
}
#endif
