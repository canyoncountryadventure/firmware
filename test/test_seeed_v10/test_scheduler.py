"""Compile the actual managed scheduler block against a deterministic fake BLE radio."""
from pathlib import Path
import subprocess
import tempfile
root=Path(__file__).resolve().parents[2]
source=(root/"src/modules/Telemetry/HOBOMX2001MX2201MX2203/HOBOMX2001MX2201MX2203Telemetry.cpp").read_text()
i=source.index("    if(managedMode&&!manualBleRestartPending.load()){")
j=source.index("    // A good STATUS reply",i)
scheduler=source[i:j]
stub=r'''
#include "src/modules/Telemetry/HOBOMX2001MX2201MX2203/HoboControlV10.h"
#include <atomic>
#include <cassert>
#include <string>
#include <vector>
namespace concurrency{struct Lock{};struct LockGuard{explicit LockGuard(Lock*){}};}
concurrency::Lock bleLifecycleLock;
struct {std::atomic<unsigned> active{0};} gatt;
bool managedMode=true, connected=false,connecting=false,dualVisitDone=false,dualSwitchPending=false;
bool readRequestPending=false,readRequestInProgress=false,readFailureReplyPending=false,setupInProgress=false,disconnectInProgress=false,haveRejectedAddr=false;
std::atomic<bool> manualBleRestartPending{false};
uint8_t activeSlot=0,switchTarget=0,dualManualMask=0,recoveryMask=0,eligibleMask=3;
uint32_t dualVisitStart=0,dualManualDeadline=0,handoverRetryMs=0,retryUntil[2]={},dualManualRequester=7,readRequester=0;
uint8_t dualManualChannel=1,readChannel=0;
constexpr uint16_t BLE_CONN_HANDLE_INVALID=0xffff;
uint16_t connectionHandle=BLE_CONN_HANDLE_INVALID;
enum class UniversalState{IDLE,READY,WAIT_READ};
UniversalState universalState=UniversalState::IDLE;
enum class ReadPurpose{PROBE,AUTOMATIC,ON_DEMAND}; ReadPurpose readPurpose=ReadPurpose::PROBE;
enum class LoggerType{UNKNOWN,MX2001,MX2501}; LoggerType loggerType=LoggerType::UNKNOWN;
struct Evidence{uint32_t failures=0,reason=0,lastFailure=0,visits=0;} evidence[2];
hobo_dual::Slot dualSlots[2];
struct Radio{
    struct CentralT{bool linked=false;bool connected(){return linked;}} Central;
    struct ScannerT{bool running=true;void stop(){running=false;}bool isRunning(){return running;}} Scanner;
    unsigned drops=0;bool disconnect(uint16_t){++drops;return true;}
} Bluefruit;
void startClosing(uint16_t h){Bluefruit.disconnect(h);}
unsigned recoveries=0,bursts=0;
std::vector<std::string> replies;
uint8_t eligibleSlots(uint32_t){return eligibleMask;}
bool reached(uint32_t now,uint32_t deadline){return hobo_dual::reached(now,deadline);}
void sendTextReply(uint32_t,uint8_t,const char *s){replies.emplace_back(s);}
void requestHighDutyScanBurst(){++bursts;}
void triggerBleRecovery(const char*){++recoveries;connecting=false;connected=false;dualVisitDone=false;Bluefruit.Central.linked=false;}
void reset(){
    managedMode=true;connected=connecting=dualVisitDone=dualSwitchPending=false;
    readRequestPending=readRequestInProgress=readFailureReplyPending=setupInProgress=disconnectInProgress=haveRejectedAddr=false;
    manualBleRestartPending=false;activeSlot=switchTarget=dualManualMask=recoveryMask=0;eligibleMask=3;
    dualVisitStart=dualManualDeadline=handoverRetryMs=retryUntil[0]=retryUntil[1]=0;
    readRequester=0;readChannel=0;connectionHandle=BLE_CONN_HANDLE_INVALID;universalState=UniversalState::IDLE;
    readPurpose=ReadPurpose::PROBE;loggerType=LoggerType::UNKNOWN;evidence[0]=Evidence{};evidence[1]=Evidence{};
    dualSlots[0].reset();dualSlots[1].reset();Bluefruit=Radio{};recoveries=bursts=0;replies.clear();
}
void link(bool status){connected=true;Bluefruit.Central.linked=true;connectionHandle=1;universalState=UniversalState::READY;
    loggerType=activeSlot?LoggerType::MX2501:LoggerType::MX2001;dualVisitDone=status;readPurpose=ReadPurpose::AUTOMATIC;}
void drop(){connected=false;Bluefruit.Central.linked=false;connectionHandle=BLE_CONN_HANDLE_INVALID;dualVisitDone=false;universalState=UniversalState::IDLE;}
int step(uint32_t now){
'''
cases=r'''
return 0;}
int main(){
    // A healthy slot yields to a due peer, but waits for real disconnect.
    reset();link(true);step(1000);assert(dualSwitchPending&&Bluefruit.drops==1&&activeSlot==0);
    step(1500);assert(Bluefruit.drops==1);step(3000);assert(Bluefruit.drops==2);
    drop();step(3100);assert(activeSlot==1&&!dualSwitchPending&&evidence[1].visits==1);
    // Missing level logger cannot starve healthy pH.
    reset();step(46000);assert(activeSlot==1&&retryUntil[0]==106000&&evidence[0].failures==1);
    // Missing pH cannot starve level either.
    reset();activeSlot=1;step(46000);assert(activeSlot==0&&retryUntil[1]==106000);
    // A direct pH poll preempts unsuccessful level discovery immediately.
    reset();dualManualMask=2;dualManualDeadline=120000;step(1000);assert(activeSlot==1&&dualManualMask==2);
    link(false);step(1500);assert(readRequestPending&&readRequester==7&&dualManualMask==0);
    // A verified level model is readable without a STATUS baseline.
    reset();dualManualMask=1;dualManualDeadline=120000;link(false);step(111000);
    assert(readRequestPending&&!dualSwitchPending&&replies.empty());
    // READ ALL: one missed logger does not discard the second request.
    reset();dualManualMask=3;dualManualDeadline=240000;step(111000);
    assert(activeSlot==1&&dualManualMask==2&&replies.size()==1);
    link(false);step(112000);assert(readRequestPending&&dualManualMask==0);
    // Paused/disabled slot cannot be selected, even if it is the current slot.
    reset();eligibleMask=2;step(1000);assert(activeSlot==1);
    reset();eligibleMask=0;assert(step(1000)==500&&!Bluefruit.Scanner.running);
    // Pause changed while disconnect was pending: select the remaining slot.
    reset();dualSwitchPending=true;switchTarget=1;eligibleMask=1;step(1000);assert(activeSlot==0&&!dualSwitchPending);
    // A one-slot installation cannot count the same failure every worker tick.
    reset();eligibleMask=1;step(46000);assert(recoveries==1&&evidence[0].failures==1);
    step(46100);assert(recoveries==1&&evidence[0].failures==1);
    // Do not sit on a cooling target while its peer is eligible.
    eligibleMask=3;step(47000);assert(activeSlot==1);
    // A read already in progress is not interrupted by a due peer.
    reset();link(true);readRequestInProgress=true;step(1000);assert(!dualSwitchPending&&Bluefruit.drops==0);
    // A global manual deadline must expire and release its mask.
    reset();dualManualMask=1;dualManualDeadline=120000;step(120000);assert(!dualManualMask&&!replies.empty());
}
'''
with tempfile.TemporaryDirectory() as d:
    cpp=Path(d)/"scheduler.cpp";exe=Path(d)/"scheduler"
    cpp.write_text(stub+scheduler+cases)
    subprocess.run(["g++","-std=c++11","-Wall","-Wextra","-Werror","-I",str(root),str(cpp),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("PASS: actual V10 scheduler: 12 simulated handover, timeout, pause, and recovery cases")
