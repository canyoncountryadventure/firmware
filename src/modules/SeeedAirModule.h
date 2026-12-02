#pragma once
#include "configuration.h"
#if defined(ARCH_NRF52) && defined(SEEED_AIR_V9)
#include "concurrency/OSThread.h"
#include "mesh/SinglePortModule.h"
#include "SeeedAirCodec.h"
class SeeedAirModule : public SinglePortModule, private concurrency::OSThread {
public:
 SeeedAirModule();
protected:
 bool wantPacket(const meshtastic_MeshPacket *p) override;
 ProcessMessage handleReceived(const meshtastic_MeshPacket &mp) override;
 int32_t runOnce() override;
private:
 enum class Phase : uint8_t {Idle,Check,Measure};
 Phase phase=Phase::Idle;
 uint16_t interval=seeed_air::DEFAULT_MINUTES;
 uint32_t nextAuto=0,phaseDue=0,manualFrom=0,lastGood=0,txCount=0,errors=0;
 uint8_t manualChannel=0,busyPolls=0;
 bool initTried=false,autoPending=false,haveGood=false,settingsLoaded=false;
 seeed_air::Reading latest;
 void loadSettings();
 bool saveSettings(uint16_t minutes);
 bool reply(uint32_t to,uint8_t ch,const char* text);
 bool broadcast(const seeed_air::Reading& r);
 void finish(bool ok,const seeed_air::Reading& r);
};
#endif
