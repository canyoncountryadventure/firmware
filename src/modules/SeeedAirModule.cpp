#include "configuration.h"
#if defined(ARCH_NRF52) && defined(SEEED_AIR_V9)
#include "SeeedAirModule.h"
#include "MeshService.h"
#include "NodeDB.h"
#include "RTC.h"
#include "SPILock.h"
#include "mesh/SeeedPrefsStorage.h"
#include "mesh/generated/meshtastic/telemetry.pb.h"
#include "pb_encode.h"
#include "airtime.h"
#include "main.h"
#include <Wire.h>
#include <cstdio>
#include <cstring>
namespace {
constexpr char SETTINGS[]="/prefs/air_v9";
constexpr uint32_t RETRY_MS=300000, AIRTIME_RETRY_MS=60000;
static_assert(PIN_WIRE_SDA==D6 && PIN_WIRE_SCL==D7,"V9 AIR requires large D6/D7 pins");
static_assert(SX126X_CS!=D6&&SX126X_CS!=D7&&SX126X_RXEN!=D6&&SX126X_RXEN!=D7,"AIR/LoRa conflict");
bool writeSensor(const uint8_t* data,size_t n){
 Wire.beginTransmission(seeed_air::ADDRESS);Wire.write(data,n);return Wire.endTransmission()==0;
}
bool readSensor(uint8_t* data,uint8_t n){
 auto count=Wire.requestFrom(uint8_t(seeed_air::ADDRESS),n);
 if(count!=n){while(Wire.available())Wire.read();return false;}
 for(uint8_t i=0;i<n;i++){int v=Wire.read();if(v<0)return false;data[i]=uint8_t(v);}
 return true;
}
}
SeeedAirModule::SeeedAirModule():SinglePortModule("seeed_air",meshtastic_PortNum_TEXT_MESSAGE_APP),concurrency::OSThread("seeed_air"){
 isPromiscuous=true;setIntervalFromNow(5000);
}
bool SeeedAirModule::wantPacket(const meshtastic_MeshPacket*p){return p&&p->decoded.portnum==meshtastic_PortNum_TEXT_MESSAGE_APP;}
void SeeedAirModule::loadSettings(){
 if(settingsLoaded)return;
 settingsLoaded=true;concurrency::LockGuard guard(spiLock);
 seeed_prefs::FlashStore store;auto rec=seeed_prefs::load(store,SETTINGS,4);
 if(rec.valid&&rec.size==4&&rec.bytes[0]=='A'&&rec.bytes[1]==1){
  auto value=uint16_t(rec.bytes[2]|uint16_t(rec.bytes[3])<<8);interval=seeed_air::validInterval(value)?value:0;
 }else if(FSCom.exists(seeed_prefs::FlashStore::path(SETTINGS,0).c_str())||FSCom.exists(seeed_prefs::FlashStore::path(SETTINGS,1).c_str())){interval=0;}
 nextAuto=millis()+5000;
}
bool SeeedAirModule::saveSettings(uint16_t minutes){
 uint8_t record[4]={'A',1,uint8_t(minutes),uint8_t(minutes>>8)};
 concurrency::LockGuard guard(spiLock);seeed_prefs::FlashStore store;
 return seeed_prefs::save(store,SETTINGS,record,sizeof(record),sizeof(record));
}
bool SeeedAirModule::reply(uint32_t to,uint8_t ch,const char* text){
 if(!to||!text)return false;auto *p=allocDataPacket();if(!p)return false;
 size_t n=strlen(text);if(n>sizeof(p->decoded.payload.bytes))n=sizeof(p->decoded.payload.bytes);
 memcpy(p->decoded.payload.bytes,text,n);p->decoded.payload.size=n;p->decoded.portnum=meshtastic_PortNum_TEXT_MESSAGE_APP;
 p->decoded.want_response=false;p->to=to;p->channel=ch;p->want_ack=true;p->priority=meshtastic_MeshPacket_Priority_RELIABLE;
 service->sendToMesh(p,RX_SRC_LOCAL,true);return true;
}
ProcessMessage SeeedAirModule::handleReceived(const meshtastic_MeshPacket &mp){
 if(!nodeDB||!mp.from||mp.to!=nodeDB->getNodeNum()||mp.from==nodeDB->getNodeNum()||mp.decoded.portnum!=meshtastic_PortNum_TEXT_MESSAGE_APP)return ProcessMessage::CONTINUE;
 uint16_t value=0;auto cmd=seeed_air::parse(mp.decoded.payload.bytes,mp.decoded.payload.size,value);
 if(cmd==seeed_air::Command::Ignore)return ProcessMessage::CONTINUE;
 loadSettings();char out[180]={};
 switch(cmd){
 case seeed_air::Command::Read:
  if(manualFrom)reply(mp.from,mp.channel,"AIR READ busy; retry shortly");
  else{manualFrom=mp.from;manualChannel=mp.channel;setIntervalFromNow(10);}
  break;
 case seeed_air::Command::Status:
  if(haveGood)snprintf(out,sizeof(out),"AIR STATUS auto:%um last:%.2fC %.2fF RH:%.1f%% age:%lus tx:%lu errors:%lu",unsigned(interval),double(latest.c),double(latest.c*1.8f+32),double(latest.rh),(unsigned long)((millis()-lastGood)/1000),(unsigned long)txCount,(unsigned long)errors);
  else snprintf(out,sizeof(out),"AIR STATUS auto:%um no valid sample yet tx:%lu errors:%lu",unsigned(interval),(unsigned long)txCount,(unsigned long)errors);
  reply(mp.from,mp.channel,out);break;
 case seeed_air::Command::Query:
  snprintf(out,sizeof(out),"AIR AUTO %um (0=OFF); interval 5-1440 min",unsigned(interval));reply(mp.from,mp.channel,out);break;
 case seeed_air::Command::Set:
  if(value!=interval&&!saveSettings(value)){reply(mp.from,mp.channel,"AIR AUTO save failed; prior setting retained");break;}
  interval=value;nextAuto=millis()+5000;autoPending=false;
  snprintf(out,sizeof(out),"AIR AUTO %um (0=OFF)",unsigned(interval));reply(mp.from,mp.channel,out);setIntervalFromNow(10);break;
 default: reply(mp.from,mp.channel,"AIR READ | AIR STATUS | AIR AUTO | AIR AUTO ON/OFF | AIR AUTO 5-1440");break;
 }
 return ProcessMessage::CONTINUE;
}
bool SeeedAirModule::broadcast(const seeed_air::Reading& r){
 meshtastic_Telemetry t=meshtastic_Telemetry_init_zero;t.time=getTime();t.which_variant=meshtastic_Telemetry_environment_metrics_tag;
 auto &e=t.variant.environment_metrics;e.has_temperature=true;e.temperature=r.c;e.has_relative_humidity=true;e.relative_humidity=r.rh;
 uint8_t bytes[meshtastic_Telemetry_size];size_t n=pb_encode_to_bytes(bytes,sizeof(bytes),&meshtastic_Telemetry_msg,&t);if(!n)return false;
 auto *p=allocDataPacket();if(!p)return false;
 if(n>sizeof(p->decoded.payload.bytes)){packetPool.release(p);return false;}
 memcpy(p->decoded.payload.bytes,bytes,n);p->decoded.payload.size=n;p->decoded.portnum=meshtastic_PortNum_TELEMETRY_APP;
 p->decoded.want_response=false;p->to=NODENUM_BROADCAST;p->channel=0;p->priority=meshtastic_MeshPacket_Priority_BACKGROUND;
 service->sendToMesh(p,RX_SRC_LOCAL,true);++txCount;return true;
}
void SeeedAirModule::finish(bool ok,const seeed_air::Reading& r){
 const uint32_t now=millis();
 if(ok){latest=r;haveGood=true;lastGood=now;}else ++errors;
 if(manualFrom){
  char msg[120]={};if(ok)snprintf(msg,sizeof(msg),"AIR READ: %.2f C | %.2f F | RH %.1f%%",double(r.c),double(r.c*1.8f+32.0f),double(r.rh));
  else snprintf(msg,sizeof(msg),"AIR READ unavailable: check AHT sensor, wiring or CRC");
  reply(manualFrom,manualChannel,msg);manualFrom=0;
 }
 if(autoPending&&interval){
  bool sent=ok&&airTime&&airTime->isTxAllowedChannelUtil(true)&&airTime->isTxAllowedAirUtil()&&broadcast(r);
  nextAuto=now+(sent?uint32_t(interval)*60000UL:ok?AIRTIME_RETRY_MS:RETRY_MS);
 }
 autoPending=false;phase=Phase::Idle;initTried=false;busyPolls=0;
}
int32_t SeeedAirModule::runOnce(){
 loadSettings();const uint32_t now=millis();seeed_air::Reading r;
 if(phase==Phase::Idle){
  bool scheduled=interval&&seeed_air::due(now,nextAuto);
  if(scheduled&&(!airTime||!airTime->isTxAllowedChannelUtil(true)||!airTime->isTxAllowedAirUtil())){nextAuto=now+AIRTIME_RETRY_MS;scheduled=false;}
  if(!manualFrom&&!scheduled)return 1000;
  autoPending=scheduled;phase=Phase::Check;phaseDue=now;initTried=false;busyPolls=0;
 }
 if(!seeed_air::due(now,phaseDue))return 20;
 if(phase==Phase::Check){
  uint8_t status=0;
  if(!readSensor(&status,1)){finish(false,r);return 1000;}
  if(status&0x80){if(++busyPolls>5){finish(false,r);return 1000;}phaseDue=now+30;return 30;}
  if(!(status&0x08)){
   const uint8_t init[]={0xbe,0x08,0x00};
   if(initTried||!writeSensor(init,sizeof(init))){finish(false,r);return 1000;}
   initTried=true;phaseDue=now+30;return 30;
  }
  const uint8_t trigger[]={0xac,0x33,0x00};
  if(!writeSensor(trigger,sizeof(trigger))){finish(false,r);return 1000;}
  phase=Phase::Measure;phaseDue=now+90;busyPolls=0;return 90;
 }
 uint8_t frame[7]={};
 if(!readSensor(frame,sizeof(frame))){finish(false,r);return 1000;}
 if(frame[0]&0x80){if(++busyPolls>5){finish(false,r);return 1000;}phaseDue=now+30;return 30;}
 finish(seeed_air::decode(frame,sizeof(frame),r),r);return 1000;
}
#endif
