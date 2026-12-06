"""Run V12 production persistence, control, command routing and scheduler with fake hardware."""

from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
source = (
    root / "src/modules/Telemetry/DistanceSensor/DistanceSensorModule.cpp"
).read_text()
header = (
    root / "src/modules/Telemetry/DistanceSensor/DistanceSensorModule.h"
).read_text()


def function(signature):
    start = source.index(signature)
    opening = source.index("{", start)
    end, depth = opening + 1, 1
    while depth:
        depth += (source[end] == "{") - (source[end] == "}")
        end += 1
    return source[start:end]


# Use the actual new command dispatch before the unchanged QC/measurement handling.
dispatch = function("ProcessMessage DistanceSensorModule::handleReceived(")
dispatch = (
    dispatch[: dispatch.index("    if(qcCommand(")]
    + "    return ProcessMessage::CONTINUE;\n}\n"
)
control_record = header[
    header.index("    struct ControlConfig") : header.index("    bool waterEnabled")
]
methods = "\n".join(
    function(signature)
    for signature in (
        "uint32_t DistanceSensorModule::controlCrc32(",
        "bool DistanceSensorModule::readControlSlot(",
        "void DistanceSensorModule::loadControl()",
        "bool DistanceSensorModule::saveControl(",
        "void DistanceSensorModule::setWaterEnabled(",
        "bool DistanceSensorModule::scheduleSample(",
        "bool DistanceSensorModule::sampleBusy()",
        "void DistanceSensorModule::cancelSample()",
        "bool DistanceSensorModule::normalizeCommand(",
        "int32_t DistanceSensorModule::runOnce()",
    )
)
program = (
    r"""
#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "WaterQC.h"
#define RAK_4631 1
#define LOG_INFO(...) ((void)0)
constexpr uint32_t CONTROL_MAGIC=0x31435457UL, BOOT_SETTLE_MS=8000, SENSOR_RETRY_MS=30000, SENSOR_POWER_SETTLE_MS=8000;
const char *CONTROL_PATHS[]={"/prefs/water_control_a.bin","/prefs/water_control_b.bin"};
constexpr int FILE_O_READ=0,FILE_O_WRITE=1;
uint32_t clockMs=10000;
uint32_t millis(){return clockMs;}
bool rail=false;
unsigned powerOns=0,uartEnds=0;
void setDistanceSensorPower(bool on){rail=on;if(on)++powerOns;}
struct Serial {void end(){++uartEnds;}} Serial1;
namespace concurrency {struct Lock {};struct LockGuard{explicit LockGuard(Lock*){}};}
concurrency::Lock storageLock;
concurrency::Lock *spiLock=&storageLock;
bool sequenceNewer(uint32_t a,uint32_t b){return static_cast<int32_t>(a-b)>0;}
struct File {
    std::vector<uint8_t>* data=nullptr;
    size_t position=0;
    bool shortWrite=false,corrupt=false;
    explicit operator bool() const{return data;}
    size_t size(){return data->size();}
    size_t read(uint8_t*out,size_t n){n=std::min(n,data->size()-position);std::memcpy(out,data->data()+position,n);position+=n;return n;}
    bool seek(size_t n){position=n;return true;}
    bool truncate(){data->resize(position);return true;}
    size_t write(const uint8_t*in,size_t n){if(shortWrite)--n;data->insert(data->end(),in,in+n);if(corrupt&&!data->empty())(*data)[0]^=1;return n;}
    void flush(){}
    void close(){}
};
struct Filesystem {
    std::map<std::string,std::vector<uint8_t>> files;
    bool failOpen=false,shortWrite=false,corrupt=false;
    File open(const char*path,int mode){
        if(failOpen||(mode==FILE_O_READ&&!files.count(path)))return {};
        return {&files[path],0,shortWrite&&mode==FILE_O_WRITE,corrupt&&mode==FILE_O_WRITE};
    }
} FSCom;
enum class DistanceSensorType:uint8_t {NONE,MB7388,DYP_A08_CONTROLLED};
enum class DistanceReadStatus {OK,NO_SENSOR};
struct DistanceReading{DistanceReadStatus status=DistanceReadStatus::OK;};
enum class ProcessMessage {CONTINUE};
constexpr int meshtastic_PortNum_TEXT_MESSAGE_APP=1;
struct Node {uint32_t getNodeNum(){return 42;}} node;
Node *nodeDB=&node;
struct meshtastic_MeshPacket {
    uint32_t from=10,to=42;uint8_t channel=3;
    struct {int portnum=1;struct {uint8_t bytes[220]={};size_t size=0;}payload;}decoded;
};
struct DistanceSensorModule {
"""
    + control_record
    + r"""
    bool waterEnabled=true,moduleInitialized=true,latestStageValid=true,reinitializeSensorPending=false,qcSuspect=false;
    int8_t controlSlot=-1;
    uint32_t controlSequence=0,lastSensorAttemptMs=0,lastReportMs=0,lastSampleMs=0,consecutiveReadErrors=0;
    uint8_t latestSampleCount=10;
    uint32_t latestSampleSpreadMm=10,qcMad=1;
    enum class SampleJob:uint8_t {NONE,SCHEDULED,STATUS,READ,RAW,VERIFY,CALIBRATE,TELEMETRY_NOW,AUTO_PROBE};
    concurrency::Lock sampleLock;
    SampleJob sampleJob=SampleJob::NONE;
    uint32_t sampleRequester=0,samplePowerOnMs=0,nextSampleMs=0;
    uint8_t sampleChannel=0,sampleCount=0,sampleAttempts=0;
    int32_t sampleStageMm=0;
    WaterQC::Gate gate;
    WaterQC::Engine qc;
    WaterQC::Settings qcConfig;
    struct {uint8_t sensorType=1,flags=3;int32_t stageReferenceMm=2345;uint32_t reportIntervalSec=3600;}cfg;
    static constexpr uint8_t FLAG_CALIBRATED=1,FLAG_CAL_LOCKED=2;
    int driver=0;
    int*activeDriver=&driver;
    DistanceSensorType activeType=DistanceSensorType::MB7388;
    DistanceReading latestReading;
    unsigned configurations=0,services=0,reports=0,completions=0,sensorReplies=0,calReplies=0;
    uint32_t wakeMs=1000;
    std::vector<std::string> replies;
    bool bootControl=false;
    uint32_t controlCrc32(const ControlConfig&)const;
    bool readControlSlot(int8_t,ControlConfig&)const;
    void loadControl();
    bool saveControl(bool);
    void setWaterEnabled(bool,uint32_t,uint8_t);
    bool scheduleSample(SampleJob,uint32_t=0,uint8_t=0,int32_t=0);
    bool sampleBusy();
    void cancelSample();
    static bool normalizeCommand(const uint8_t*,size_t,char*,size_t);
    ProcessMessage handleReceived(const meshtastic_MeshPacket&);
    int32_t runOnce();
    void setIntervalFromNow(uint32_t n){wakeMs=n;}
    void sendTextReply(uint32_t,uint8_t,const char*text){replies.emplace_back(text);}
    void replySensor(uint32_t,uint8_t){++sensorReplies;}
    void replyCalibration(uint32_t,uint8_t){++calReplies;}
    void setDefaults(){}
    void loadConfig(){}
    void loadQC(){}
    void configureSensor(DistanceSensorType,bool){++configurations;activeDriver=&driver;}
    void serviceSample(uint32_t){++services;}
    void completeQC(bool,uint32_t){++completions;}
    void reportQC(uint32_t,bool){++reports;}
};
"""
    + methods
    + dispatch
    + r"""
void command(DistanceSensorModule&m,const char*text){
    meshtastic_MeshPacket p;p.decoded.payload.size=std::strlen(text);
    std::memcpy(p.decoded.payload.bytes,text,p.decoded.payload.size);m.handleReceived(p);
}
void reset(){FSCom={};rail=false;powerOns=uartEnds=0;clockMs=10000;}
int main(){
    using M=DistanceSensorModule;using Job=M::SampleJob;
    // Old V11 installs have no new files: ON default, no writes on boot.
    reset();M fresh;fresh.loadControl();assert(fresh.waterEnabled&&fresh.controlSlot==-1&&FSCom.files.empty());
    // OFF cancels work, leaves calibration/selection unchanged, clears stale QC.
    for(auto job:{Job::NONE,Job::SCHEDULED,Job::AUTO_PROBE,Job::READ,Job::CALIBRATE}){
        reset();M m;m.sampleJob=job;m.sampleRequester=job==Job::READ||job==Job::CALIBRATE?15:0;
        m.qc.accept(m.qcConfig,{1000,0,1000,1,1},true,1345);
        m.qc.dm.add({1000,0,1000,1,1});m.reinitializeSensorPending=true;rail=true;
        command(m,"WATER OFF");
        assert(!m.waterEnabled&&!rail&&uartEnds==1&&m.sampleJob==Job::NONE&&!m.activeDriver&&!m.reinitializeSensorPending);
        assert(!m.latestStageValid&&m.latestReading.status==DistanceReadStatus::NO_SENSOR);
        assert(m.qc.count==0&&m.qc.dm.count==0&&!m.qc.baseline&&m.cfg.stageReferenceMm==2345&&m.cfg.flags==3&&m.cfg.sensorType==1);
        assert(!m.scheduleSample(Job::READ)&&!m.scheduleSample(Job::AUTO_PROBE)&&powerOns==0);
        const auto sequence=m.controlSequence;
        command(m,"WATER OFF");assert(m.controlSequence==sequence); // no repeated flash writes
        const auto files=FSCom.files;
        for(unsigned i=0;i<2000;++i){clockMs+=30000;assert(m.runOnce()==30000);}
        assert(m.configurations==0&&m.services==0&&m.reports==0&&m.completions==0&&powerOns==0&&FSCom.files==files);
        // Reboot loads OFF before any driver probing, in every scheduler mode.
        for(auto mode:{WaterQC::INSTANT,WaterQC::ADAPTIVE,WaterQC::MEDIAN15,WaterQC::MEDIAN30,WaterQC::MEDIAN60}){
            M boot;boot.moduleInitialized=false;boot.activeDriver=nullptr;boot.qcConfig.mode=mode;
            assert(boot.runOnce()==30000&&!boot.waterEnabled&&boot.configurations==0&&boot.services==0);
        }
        for(const char*text:{"WATER READ","WATER RAW","WATER VERIFY","WATER TELEMETRY NOW","WATER SENSOR RESTART","SENSOR RESTART","WATER CAL STAGE 1FT","WATER SENSOR AUTO","MODE ADAPTIVE"}){
            const auto n=m.replies.size();command(m,text);assert(m.replies.size()==n+1&&m.replies.back().find("WATER OFF")!=std::string::npos);
            assert(!m.activeDriver&&powerOns==0);
        }
        command(m,"WATER SENSOR");command(m,"WATER CAL STATUS");assert(m.sensorReplies==1&&m.calReplies==1);
        command(m,"WATER STATUS");assert(m.replies.back().find("WATER OFF")!=std::string::npos);
        // Bare logger commands pass through to HOBO with no reply from WATER.
        for(const char*text:{"READ","READ MX2501","READ ALL","LOGGER","STATUS","LOCK","HOBO BLE OFF"}){
            const auto n=m.replies.size();command(m,text);assert(m.replies.size()==n);
        }
        // ON starts a fresh schedule, retaining saved calibration and QC timings.
        command(m,"WATER ON");assert(m.waterEnabled&&m.reinitializeSensorPending&&m.wakeMs==0);
        assert(m.qc.count==0&&m.qc.dm.count==0&&m.cfg.stageReferenceMm==2345);
        m.runOnce();assert(m.configurations==1&&m.sampleJob==Job::SCHEDULED&&rail&&powerOns==1);
        M reboot;reboot.loadControl();assert(reboot.waterEnabled);
    }
    reset();M aliases;command(aliases," /water sensor off  ");assert(!aliases.waterEnabled);command(aliases,"water sensor on");assert(aliases.waterEnabled);
    for(const char*off:{"water off","Water Off","wAtEr oFf","water sensor off","WaTeR SeNsOr OfF"}){
        reset();M mixed;command(mixed,off);assert(!mixed.waterEnabled);
        for(const char*on:{"water on","Water On","wAtEr oN","water sensor on","WaTeR SeNsOr On"}){
            command(mixed,on);assert(mixed.waterEnabled);
            command(mixed,off);assert(!mixed.waterEnabled);
        }
    }
    // Reject writes before initial settings are loaded, and ignore broadcast/other node commands.
    reset();M early;early.moduleInitialized=false;command(early,"WATER OFF");assert(early.waterEnabled&&FSCom.files.empty());
    meshtastic_MeshPacket other;other.to=999;const char text[]="WATER OFF";other.decoded.payload.size=sizeof(text)-1;
    std::memcpy(other.decoded.payload.bytes,text,sizeof(text)-1);early.handleReceived(other);assert(early.waterEnabled);
    // Torn/corrupt/inaccessible writes cannot change runtime or the last valid boot state.
    for(unsigned fault=0;fault<3;++fault){
        reset();M m;command(m,"WATER OFF");
        FSCom.shortWrite=fault==0;FSCom.corrupt=fault==1;FSCom.failOpen=fault==2;
        command(m,"WATER ON");assert(!m.waterEnabled&&m.replies.back()=="WATER save failed; state unchanged");
        FSCom.shortWrite=FSCom.corrupt=FSCom.failOpen=false;M boot;boot.loadControl();assert(!boot.waterEnabled);
    }
    reset();M crc;command(crc,"WATER OFF");command(crc,"WATER ON");
    FSCom.files[CONTROL_PATHS[1]][9]^=1;M fallback;fallback.loadControl();assert(!fallback.waterEnabled);
    // Sequence rollover chooses the new record; truncated records are rejected.
    reset();M wrap;wrap.controlSequence=UINT32_MAX;assert(wrap.saveControl(false));M boot;boot.loadControl();assert(!boot.waterEnabled&&boot.controlSequence==0);
    FSCom.files[CONTROL_PATHS[0]].resize(3);boot.loadControl();assert(boot.waterEnabled&&boot.controlSlot==-1);
    // Control persistence never touches V11 calibration or HOBO files.
    for(const auto&item:FSCom.files)assert(item.first==CONTROL_PATHS[0]||item.first==CONTROL_PATHS[1]);
    puts("PASS V12 production control: default, OFF/ON, active cancellation, all modes, boot persistence, no disabled work/TX, cached data clearing, commands, write failures, CRC fallback, rollover");
}
"""
)
with tempfile.TemporaryDirectory(prefix="water-v12-") as directory:
    cpp = Path(directory) / "control.cpp"
    binary = Path(directory) / "control"
    cpp.write_text(program)
    subprocess.run(
        [
            "g++",
            "-std=c++17",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-I",
            str(root / "src/modules/Telemetry/DistanceSensor"),
            str(cpp),
            "-o",
            str(binary),
        ],
        check=True,
    )
    subprocess.run([str(binary)], check=True)

# Preserve the audited V11 logger implementation and sensor algorithms byte for byte.
import hashlib

preserved = {
    "src/modules/Telemetry/DistanceSensor/DistanceSensorDrivers.cpp": "41dedb37717e21570b1b04c0ddc3b55f15ebcef222cc5c33394fd0f9bbc3d455",
    "src/modules/Telemetry/DistanceSensor/DistanceSensorDrivers.h": "22f2f5b4d1f906dc374e5107663fae15ef81c7b60efa613e6f0e6d5a6b40b040",
    "src/modules/Telemetry/DistanceSensor/WaterQC.h": "96a904ef2bca8afa089b399e578f4c43e457ab6370d8824722dfab9b3fedf655",
    "src/modules/Telemetry/HOBOMX2001MX2201MX2203/HOBOMX2001MX2201MX2203Telemetry.cpp": "1e9be7dbda22272aa8a0995224bb64b082e5e2040c8a47243215ad0ef6ab0db9",
    "src/modules/Telemetry/HOBOMX2001MX2201MX2203/HOBOMX2001MX2201MX2203Telemetry.h": "71962ca74b2d773ac9fe72519fe8d5d00844e623673fbfdccc3e614e2b5ed8cb",
    "src/modules/Telemetry/HOBOMX2001MX2201MX2203/HOBOMX2001MX2201MX2203TelemetryRAK.cpp": "a598dd3ce98c93b6778344e234815590e3c2ce01728359a70697681b9847ac9c",
    "src/modules/Telemetry/HOBOMX2001MX2201MX2203/HoboDualSchedule.h": "194bf11b36aa0a4473895259e3af53aeedace45ced02316e7a430fab37d66e9d",
    "src/modules/Telemetry/HOBOMX2001MX2201MX2203/MX2501Codec.h": "f56c18a2c1da568c191d02bc263d8491c349cef5522fbcda3b63720f20529c5d",
    "src/modules/Telemetry/HOBOMX2001MX2201MX2203/ONSETSDK.md": "7e54c990b84314ae48ce8a7f797be3e1a66b45867d52b01ea8a981bfece23b95",
    "src/modules/Telemetry/HOBOMX2001MX2201MX2203/README.md": "884096f14da99c641033b22783ca030137ad71855fe84324b69608fd7406914f",
}
for path, expected in preserved.items():
    assert hashlib.sha256((root / path).read_bytes()).hexdigest() == expected, path
print(
    "PASS: V11 dual-HOBO implementation, ultrasonic drivers and QC algorithms preserved"
)
