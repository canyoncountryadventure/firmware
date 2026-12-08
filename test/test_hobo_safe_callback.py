"""Compile the actual connection callback admission prefix, with fake BLE hardware."""
from pathlib import Path
import subprocess, tempfile
root=Path(__file__).resolve().parents[1]
s=(root/'src/modules/Telemetry/HOBOMX2001MX2201MX2203/HOBOMX2001MX2201MX2203Telemetry.cpp').read_text()
i=s.index('void connectCallback(uint16_t connHandle)\n{')
j=s.index('    delay(SERVICE_SETTLE_MS);',i)
admission=s[i:j]+'}\n'
rak='SetupGuard' in admission
assert 'memcmp(report->peer_addr.addr, activeTarget(), 6)' in s
assert 'memcmp(candidateAddrRaw, activeTarget(), 6)' in admission
assert 'secondaryLocked' in s and 'activeSlot' in s
assert 'if (connHandle != connectionHandle)' in s[s.index('void disconnectCallback(uint16_t connHandle, uint8_t reason)\n{'):]
stub=r'''
#include <cassert>
#include <cstdint>
#include <cstring>
#include <cstdio>
bool connecting,connected,recoveryPending,setupInProgress,connectTimedOut,loggerLockEnabled;
namespace concurrency {struct Lock{};struct LockGuard{explicit LockGuard(Lock*){}};} concurrency::Lock bleLifecycleLock;
bool peerOK=true;bool peerMatchesCandidate(uint16_t){return peerOK;}
uint32_t connectAttemptStartedMs,scanRetryDueMs,disconnectedSinceMs;
bool scanRestartRequested,burst;
uint16_t connectionHandle;
uint8_t candidateAddrRaw[6],lockedAddrRaw[6],secondaryAddr[6];
bool dualSwitchPending=false,secondaryLocked=false; uint8_t activeSlot=0;
const uint8_t* activeTarget(){return secondaryLocked&&activeSlot?secondaryAddr:lockedAddrRaw;}
bool blocked=false;bool targetBlocked(const uint8_t*){return blocked;}
char lastBleFailure[80];
enum class UniversalState{IDLE}; UniversalState universalState;
constexpr uint32_t SCAN_RETRY_MS=5000;
uint32_t millis(){return 1000;}
void requestHighDutyScanBurst(){burst=true;}
void noteBleFailure(const char *s){snprintf(lastBleFailure,sizeof(lastBleFailure),"%s",s);}
struct Fake{struct {bool up;bool connected(uint16_t){return up;}} Central; unsigned drops; void disconnect(uint16_t){++drops;}} Bluefruit;
void reset(){peerOK=true;blocked=false;dualSwitchPending=false;secondaryLocked=false;activeSlot=0;connecting=true;connected=false;recoveryPending=false;setupInProgress=false;connectTimedOut=false;loggerLockEnabled=true;connectAttemptStartedMs=500;scanRetryDueMs=0;disconnectedSinceMs=0;scanRestartRequested=false;burst=false;connectionHandle=0xffff;Bluefruit.Central.up=true;Bluefruit.drops=0;memset(candidateAddrRaw,0,6);memset(lockedAddrRaw,0,6);memset(lastBleFailure,0,sizeof(lastBleFailure));}
'''
cases=r'''
int main(){
 // Each supported logger is an arbitrary MAC, not a model-specific address.
 for(uint8_t mac=1;mac<=4;++mac){reset();candidateAddrRaw[0]=lockedAddrRaw[0]=mac;connectCallback(1);assert(connected&&connectionHandle==1&&!connecting&&Bluefruit.drops==0);}
 // Old MX2001 lock must not silently admit a different MX2501.
 reset();lockedAddrRaw[0]=1;candidateAddrRaw[0]=4;connectCallback(1);assert(!connected&&!connecting&&connectAttemptStartedMs==0&&Bluefruit.drops==1&&burst);assert(lockedAddrRaw[0]==1);
 // After explicit unlock, or when correctly locked to the MX2501, it is accepted.
 reset();loggerLockEnabled=false;candidateAddrRaw[0]=4;connectCallback(1);assert(connected&&Bluefruit.drops==0);
 reset();connecting=false;connectCallback(1);assert(!connected&&Bluefruit.drops==1);
 reset();Bluefruit.Central.up=false;connectCallback(1);assert(!connected&&!connecting&&connectAttemptStartedMs==0&&burst);
 // Secondary MAC acceptance and primary MAC rejection in the secondary slot.
 reset();secondaryLocked=true;activeSlot=1;lockedAddrRaw[0]=1;secondaryAddr[0]=4;candidateAddrRaw[0]=4;connectCallback(1);assert(connected&&Bluefruit.drops==0);
 reset();secondaryLocked=true;activeSlot=1;lockedAddrRaw[0]=1;secondaryAddr[0]=4;candidateAddrRaw[0]=1;connectCallback(1);assert(!connected&&!connecting&&Bluefruit.drops==1);
 reset();dualSwitchPending=true;connectCallback(1);assert(!connected&&Bluefruit.drops==1);
 reset();blocked=true;connectCallback(1);assert(!connected&&!connecting&&Bluefruit.drops==1);
 reset();peerOK=false;connectCallback(1);assert(!connected&&connecting&&Bluefruit.drops==1&&!setupInProgress);
 // A late callback for another link cannot clear an already-adopted connection.
 reset();connected=true;connecting=false;connectionHandle=7;connectCallback(2);assert(connected&&connectionHandle==7&&Bluefruit.drops==1);connectCallback(7);assert(Bluefruit.drops==1&&connected);
}
'''
with tempfile.TemporaryDirectory() as d:
    cpp=Path(d)/'callback.cpp'; exe=Path(d)/'callback'
    cpp.write_text(stub+admission+cases)
    subprocess.run(['g++','-std=c++11','-Wall','-Wextra','-Werror',str(cpp),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('PASS: actual single-logger callback accepts four MACs, rejects mismatches, releases failed attempts, ignores stale callbacks')
