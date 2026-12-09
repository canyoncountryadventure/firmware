#include "src/modules/CcaV14Schedule.h"
#include "src/modules/CcaCc01DmParser.h"
#include "src/modules/MissedTransmissionRescue.h"
#include <cassert>
#include <cmath>
#include <cstring>
#include <initializer_list>
#include "src/modules/CcaV21PollCommands.h"
int main(){
 using cca_v21_commands::primaryRead;
 for(unsigned attempt=0;attempt<3;++attempt){
   assert(std::strcmp(primaryRead(1668198402,attempt),"READ")==0);
   assert(std::strcmp(primaryRead(2004386937,attempt),"READ")==0);
   for(uint32_t node : {2425602407UL,3044869407UL,1577197109UL,2650172798UL,4241345683UL})
     assert(std::strcmp(primaryRead(node,attempt),"READ")==0);
   for(uint32_t node : {1949224949UL,1252758033UL,1683604927UL,647393146UL})
     assert(std::strcmp(primaryRead(node,attempt),attempt==1?"READ":"READ MX2001")==0);
 }

 using namespace cca_v14_schedule;
 assert(valid(Slot{647393146,60,5}));
 assert(valid(Slot{647393146,60,7}));
 assert(valid(Slot{647393146,60,8}));
 assert(!valid(Slot{647393146,60,1}));
 assert(valid(Slot{1668198402,60,1}));
 assert(!valid(Slot{1668198402,60,4}));
 assert(valid(Slot{1668198402,60,3}));assert(valid(Slot{1668198402,60,2}));
 assert(valid(Slot{3943979587,60,7}));
 assert(!valid(Slot{3943979587,60,0}));
 Slot slots[4]={{647393146,60,5},{647393146,60,4},{},{}};
 assert(!validSlots(slots));slots[1].mode=7;assert(validSlots(slots));
 using namespace cca_auto_fallback;
 Policy south;south.setOnlyNode(1668198402);south.setNodeIntervalMinutes(1668198402,60);south.armNode(1668198402,0);
 assert(south.watches.size()==18&&south.isEnabled(2)&&south.isEnabled(17));
 assert(south.nodeSettingsMatch(1668198402,true,60));south.pausedMask|=1U<<17;assert(!south.nodeSettingsMatch(1668198402,true,60));south.setNodeEnabled(1668198402,true);
 assert(south.receivedAuto(1668198402,Kind::Water,3600000));assert(!south.due(2,3600000)&&south.due(17,3600000));
 MissedTransmissionRescue sc;assert(sc.observe(3600000,south));assert(sc.takeNext(south,3600000)==17);
 assert(south.receivedAuto(1668198402,Kind::Mx2001,3600000));assert(!south.due(17,3600000));
 Policy p;p.setOnlyNode(1683604927);p.armNode(1683604927,0);
 assert(p.isEnabled(16));assert(p.due(16,3600000));
 assert(p.receivedAuto(1683604927,Kind::Mx2001,3600000));
 assert(!p.due(11,3600000)&&p.due(16,3600000));
 MissedTransmissionRescue r;assert(r.observe(3600000,p));assert(r.pendingMask()==(1U<<16));assert(r.takeNext(p,3600000)==16);
 p.setOnlyNode(647393146);p.armNode(647393146,0);
 assert(!p.receivedAuto(647393146,Kind::Temperature,3600000));assert(p.due(8,3600000)&&p.due(14,3600000));
 using namespace cca_cc01_dm;
 HoboTemperatureReading t;assert(parseHoboTemperatureRead("MX2201\nLogger: E3:1A:98:DC:FB:C2\nBLE: -76 dBm\nTemp: 55.7 F",t));
 assert(parseHoboTemperatureRead("MX2203\nLogger: E3:1A:98:DC:FB:C2\nBLE: -76 dBm\nTemp: 55.7 F",t));
 AirReading a;assert(parseAirRead("AIR READ: 20.00 C | 68.00 F | RH 45.0%",a));assert(!parseAirRead("AIR READ: 20 C | 68 F | RH 101%",a));
 WaterReading w;assert(parseRawDypRead("WATER READ\nRaw: 0.879 ft (268mm)\nStage: NOT CALIBRATED\nSamples:10",w));
 assert(!parseRawDypRead("WATER READ\nRaw: 0.879 ft (268mm)\nStage: 0.5 ft\nSamples:10",w));
 assert(parseWaterRead("WATER READ\nRaw: 0.879 ft (268mm)\nStage: 0.5 ft\nSamples:10",w));
}
