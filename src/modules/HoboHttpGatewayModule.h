#pragma once

#include "configuration.h"

#if defined(ARCH_ESP32) && HAS_WIFI

#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
#include "FishlakeGatewayConfig.h"
#include "FishlakeAlarmProtocol.h"
#include "FishlakeRegistryV2.h"
#include "FishlakePumpProtocol.h"
#define HOBO_HTTP_GATEWAY_URL "https://cces-fishlake-sentinel.raspy-lake-a7f4.workers.dev/v1/alarm"
#define HOBO_HTTP_GATEWAY_INGEST_KEY fishlake::key()
#define HOBO_HTTP_GATEWAY_NAME "Fishlake Sentinel Gateway"
#elif __has_include("hobo_gateway_secrets.h")
#include "hobo_gateway_secrets.h"
#endif

#ifndef HOBO_HTTP_GATEWAY_ENABLED
#if defined(HELTEC_V4)
#define HOBO_HTTP_GATEWAY_ENABLED 1
#else
#define HOBO_HTTP_GATEWAY_ENABLED 0
#endif
#endif

#ifndef HOBO_HTTP_GATEWAY_URL
#define HOBO_HTTP_GATEWAY_URL "https://cces-watersheds.raspy-lake-a7f4.workers.dev/api/ingest"
#endif

#ifndef HOBO_HTTP_GATEWAY_INGEST_KEY
#define HOBO_HTTP_GATEWAY_INGEST_KEY ""
#endif

#ifndef HOBO_HTTP_GATEWAY_NAME
#define HOBO_HTTP_GATEWAY_NAME "Heltec Hub"
#endif

#ifndef HOBO_HTTP_GATEWAY_FAVORITES_ONLY
#define HOBO_HTTP_GATEWAY_FAVORITES_ONLY 0
#endif

#if HOBO_HTTP_GATEWAY_ENABLED

#include "concurrency/OSThread.h"
#include "mesh/MeshModule.h"
#include "mesh/TypedQueue.h"
#include "AutoFallbackPolicy.h"
#include "MissedTransmissionRescue.h"
#include "CcaV14Schedule.h"
#include "CcaV14Diag.h"
#include "CcaWaterQuality.h"
#include "CcaPH1.h"
#include "CcaAirQuality.h"

#include <cstdint>

class HoboHttpGatewayModule : public MeshModule, private concurrency::OSThread
{
  public:
    HoboHttpGatewayModule();
    String statusJson();
    // Bounded, read-only snapshot of actual local auto-DM watchdog + poll slots.
    String autoDmSnapshotJson() const;
    String compactDmStatus() const;
    String scheduledStatusText() const;
    uint32_t healthCycles() const { return healthLoopCycles; }
    uint32_t healthHttpAttempts() const { return healthPostAttempts; }
    uint32_t healthHttpAccepted() const { return uploadedJobs; }
    uint32_t healthDmRequests() const { return cc01Requests + mathesonRequests + configuredPollRequests; }
    uint32_t healthQueueUsed() {
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
        return flCount+flPumpCount;
#else
        return uploadQueue.numUsed();
#endif
    }
    void noteWifiRecovery(uint32_t now) { lastWifiRecoveryMs = now; ++wifiRecoveryCount; }
    int healthLastHttpStatus() const { return lastHttpStatus; }

    // Local BLE HOBO readers call these. Every reading is queued immediately.
    bool queueLocalEnvironment(float temperatureC, const char *loggerModel, const char *loggerMac,
                               int8_t bleRssi, uint16_t sequence);
    bool queueLocalMX2001(float waterLevelFt, float temperatureF, float temperatureC,
                          uint16_t temperatureRaw, const char *loggerMac, int8_t bleRssi,
                          uint16_t sequence);

  protected:
    bool wantPacket(const meshtastic_MeshPacket *p) override;
    ProcessMessage handleReceived(const meshtastic_MeshPacket &mp) override;
    int32_t runOnce() override;

  private:
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
    struct FlJob { fishlake::Alarm alarm; uint32_t node, packet, at, receivedUtc; int16_t rssi; float snr; };
    struct FlStation {
        uint32_t node=0,addedAt=0;
        uint32_t lastPump=0,lastPumpRequest=0,lastPumpReply=0;
        bool havePump=false,pumpRequested=false,havePumpReply=false,pumpPolling=false;
        uint16_t pumpMinutes=15;
        uint32_t lastAuto=0,lastReply=0,lastAny=0,lastRequest=0;
        uint32_t seenId[64]={},seenAt[64]={};
        uint8_t seenPos=0,attempts=0;
        bool haveAuto=false,haveAny=false,haveReply=false,requestSent=false,polling=false;
        uint16_t minutes=5;
        fishlake::Alarm last={fishlake::STATE_UNKNOWN,fishlake::REASON_BOOT,1,0,0,0,0};
    };
    static constexpr uint16_t FL_CAPACITY=128;
    FlJob flQueue[FL_CAPACITY]={};
    struct FlPumpJob { flpump::Report report; uint32_t node,packet,at,receivedUtc; int16_t rssi; float snr; };
    static constexpr uint16_t FL_PUMP_CAPACITY=32;
    FlPumpJob flPumpQueue[FL_PUMP_CAPACITY]={};
    // Compact standard Meshtastic device metrics for separately approved relays.
    struct FlRadioJob {
        uint32_t node=0,packet=0,uptime=0;
        float voltage=0,battery=0,channel=0,air=0,snr=0;
        int16_t rssi=0;
        bool hasVoltage=false,hasBattery=false,hasUptime=false,hasChannel=false,hasAir=false;
    };
    static constexpr uint8_t FL_RADIO_CAPACITY=16;
    FlRadioJob flRadioQueue[FL_RADIO_CAPACITY]={};
    uint8_t flRadioHead=0,flRadioCount=0;
    uint32_t flRadioDropped=0,flRadioNext=0,flRadioRetry=5000;
    uint16_t flPumpHead=0,flPumpCount=0;
    uint32_t flPumpDropped=0,flPumpNext=0,flPumpRetry=5000;
    FlStation flStations[flv2::MAX_NODES]={};
    uint32_t flAppliedRevision=0;
    uint32_t flForceNode=0;
    void flReconcile();
    int flIndex(uint32_t node) const;
    int flFirst() const;
    uint16_t flHead=0,flCount=0;
    uint32_t flDropped=0,flBoot=0,flNextUpload=0,flLastControl=0,flRetry=5000,flLastRemote=0,flLastPollTx=0;
    uint32_t flForceRevision=0,flForceSent=0;
    uint8_t flForceStatus=0;
    bool flControlSeen=false,flPollTxSeen=false;
    bool flPoll(size_t index,uint32_t now);
    bool flWant(const meshtastic_MeshPacket *p);
    ProcessMessage flReceive(const meshtastic_MeshPacket &p);
    int32_t flRun();
    bool flSend(uint32_t to,uint8_t channel,const char *text,bool stationPki=false);
    bool flPollPump(size_t index,uint32_t now);
    bool flUploadPump(const FlPumpJob &job);
    bool flUploadRadio(const FlRadioJob &job);
    bool flUpload(const FlJob &job);
    String flStatus() const;
    String flStationStatus(size_t index) const;
#endif
    enum class JobType : uint8_t {
        MX2001 = 0,
        MOISTURE_PIR = 1,
        ENVIRONMENT = 2,
        DEVICE = 3,
        SOIL = 4,
        WATER_DISTANCE = 5,
        WATER_QUALITY = 6,
        MX2501 = 7,
        AIR_QUALITY = 8,
    };

    struct UploadJob {
        JobType type;
        uint8_t retries;
        uint32_t nextAttemptMs;
        bool cloudOnly;
        uint8_t channel;
        uint8_t hopStart;
        uint8_t hopLimit;
        uint8_t relayNode;
        int8_t bleRssi;
        int16_t rssi;
        float snr;
        uint32_t packetId;
        uint32_t from;
        uint32_t timestamp;

        bool dmPollResult; // CC01 DM reply, not a PRIVATE_APP telemetry packet
        // DQ1 and legacy sensor data are mutually exclusive; overlay to avoid duplicating queue RAM.
        union {
        struct {
        uint16_t sequence;
        uint16_t temperatureRaw;
        float waterLevelFt;
        float temperatureF;
        float temperatureC;
        char loggerMac[18];
        char loggerModel[12];
        bool localBleSensor;

        uint16_t moistureAdc;
        uint16_t moistureSensorMv;
        uint32_t motionCount;
        uint16_t batteryMv;
        uint8_t batteryPercent;
        bool motionDetected;
        uint8_t soilMoisturePercent;
        uint32_t distanceMm;
        int32_t stageMm;
        bool distanceValid;
        bool stageCalibrated;
        uint8_t distanceSensorType;
        uint32_t sensorTimestamp;

        bool hasDeviceBatteryLevel;
        bool hasDeviceVoltage;
        bool hasChannelUtilization;
        bool hasAirUtilTx;
        bool hasUptimeSeconds;
        uint32_t deviceBatteryLevel;
        float deviceVoltage;
        float channelUtilization;
        float airUtilTx;
        uint32_t uptimeSeconds;
        };
        struct { uint8_t qualitySize; uint8_t qualityBytes[cca_water_quality::MAX_BYTES]; };
        cca_ph1::Reading phReading;
        struct { cca_aq::PM aqPm; float aqTemp, aqHumidity; uint8_t aqMask; };
        };

        char stationName[40];
    };

    struct SeenPacket {
        uint32_t from;
        uint32_t id;
    };

    static constexpr uint8_t UPLOAD_QUEUE_SIZE = 32;
    static constexpr uint8_t SEEN_PACKET_SLOTS = 64;
    static constexpr uint8_t MAX_RETRIES = 6;
    static constexpr uint8_t HTTPS_TRANSPORT_RECOVERY_FAILURES = 2;

    TypedQueue<UploadJob> uploadQueue;
    TypedQueue<UploadJob> cloudQueue; // 32 independent Cloudflare jobs; legacy Vercel has priority
    SeenPacket seenPackets[SEEN_PACKET_SLOTS] = {};
    uint8_t seenPacketIndex = 0;
    uint32_t localPacketCounter = 0;

    // Ordered CC01 sensor cycle: water first, HOBO second, each at most 3 attempts.
    // All times are monotonic millis; a sensor fault never schedules a reboot.
    enum class Cc01Phase : uint8_t { Idle, Water, Hobo, Done };
    enum class MathesonPhase : uint8_t { Idle, Hobo, Done };
    // A small persistent table is intentionally used instead of an unbounded
    // command queue: it keeps the gateway's RAM and LoRa duty cycle bounded.
    enum class ConfiguredPollMode : uint8_t { Read = 0, Water = 1, Both = 2, Mx2001 = 3, Mx2501 = 4, AllHobo = 5, AllSensors = 6 };
    enum class ConfiguredPollPhase : uint8_t { Idle, Water, Read, Done, Ph };
    struct ConfiguredPoll {
        uint32_t node = 0;
        uint32_t lastPollMs = 0;
        uint32_t requestMs = 0;
        uint32_t lastReplyMs = 0;
        bool hasReply = false;
        uint8_t result = 0; // 0 never, 1 requested, 2 reply queued, 3 timeout/unavailable, 4 coalesced
        uint8_t successMask = 0;
        uint8_t finishedMask = 0;
        uint16_t intervalMinutes = 0;
        uint8_t attempts = 0;
        ConfiguredPollMode mode = ConfiguredPollMode::Read;
        ConfiguredPollPhase phase = ConfiguredPollPhase::Idle;
        bool started = false;
        bool oneShot = false;
    };
    Cc01Phase cc01Phase = Cc01Phase::Idle;
    bool cc01PollStarted = false;
    bool cc01WaterPending = false;
    bool cc01HoboPending = false;
    bool cc01HasDmSent = false;
    bool cc01WaterEnabled = false;
    bool cc01HoboEnabled = false;
    bool cc01FastMode = false;
    bool cc01HaveStage = false;
    float cc01LastStageFt = 0.0f;
    uint32_t cc01LastStageMs = 0;
    uint32_t cc01AdminNode = 0;
    uint32_t cc01ConfigVersion = 0;
    uint32_t cc01LastPollMs = 0;
    uint32_t cc01WaterRequestMs = 0;
    uint32_t cc01HoboRequestMs = 0;
    uint32_t cc01LastDmSendMs = 0;
    uint32_t cc01NextConfigMs = 0;
    uint16_t cc01IntervalOverrideMinutes = 0;
    uint8_t cc01WaterAttempts = 0;
    uint8_t cc01HoboAttempts = 0;
    static constexpr uint32_t CC01_NORMAL_INTERVAL_MS = 60UL * 60UL * 1000UL;
    static constexpr uint32_t CC01_FAST_INTERVAL_MS = 15UL * 60UL * 1000UL;
    static constexpr uint32_t CC01_REPLY_TIMEOUT_MS = 30UL * 1000UL;
    static constexpr uint32_t CC01_DM_SPACING_MS = 3000UL;
    static constexpr uint8_t CC01_ATTEMPT_LIMIT = 3;
    static constexpr uint8_t CC01_LONGFAST_CHANNEL = 1;

    MathesonPhase mathesonPhase = MathesonPhase::Idle;
    bool mathesonPollStarted = false;
    bool mathesonHoboPending = false;
    uint16_t mathesonIntervalMinutes = 60;
    uint32_t mathesonLastPollMs = 0;
    uint32_t mathesonHoboRequestMs = 0;
    uint8_t mathesonHoboAttempts = 0;
    static constexpr uint32_t MATHESON_REPLY_TIMEOUT_MS = 30UL * 1000UL;
    static constexpr uint8_t MATHESON_ATTEMPT_LIMIT = 3;

    // Four recurring targets, plus a non-persistent fifth slot for a manual
    // `POLL <name>` command. The scheduler sends to only one target at a time.
    static constexpr uint8_t CONFIGURED_POLL_PERSISTENT_SLOTS = 4;
    static constexpr uint8_t AUTO_FALLBACK_POLL_SLOT = CONFIGURED_POLL_PERSISTENT_SLOTS + 1;
    static constexpr uint8_t CONFIGURED_POLL_SLOTS = CONFIGURED_POLL_PERSISTENT_SLOTS + 2;
    ConfiguredPoll configuredPolls[CONFIGURED_POLL_SLOTS] = {};
    int8_t configuredPollActive = -1;
    cca_v14_schedule::State scheduleState;
    cca_v14_schedule::State pendingSchedule;
    bool scheduleLoaded = false, scheduleEditQueued = false, scheduleConflict = false, scheduleStorageError = false;
    uint32_t recentDmMs[cca_auto_fallback::Policy::WATCH_COUNT] = {};
    bool recentDmValid[cca_auto_fallback::Policy::WATCH_COUNT] = {};
    uint32_t scheduleLastSaveFail=0;
    uint32_t diagTarget=0, diagQueuedMs=0, lastDiagMs=0;
    uint8_t diagChannel=0, diagNext=0, diagCount=0;
    bool diagRequested=false;
    char diagPages[2][cca_v14_diag::CAPACITY]={};
    void serviceGatewayDiag();
    bool queueGatewayDiag(uint32_t to,uint8_t channel,const cca_v14_diag::Snapshot &snapshot,uint8_t page);
    bool sendGatewayReply(uint32_t to,uint8_t channel,const char *text);
    cca_v14_diag::Snapshot diagnosticSnapshot() const;
    void serviceScheduledConfig();
    bool queueScheduleEdit(uint8_t slot, const cca_v14_schedule::Slot &value);
    bool saveSchedule(const cca_v14_schedule::State &state);
    bool recentDm(uint32_t node, bool water, uint32_t now) const;
    void recordRecentDm(uint32_t node, bool water, uint32_t now);
    cca_auto_fallback::Policy autoFallback;
    cca_auto_fallback::MissedTransmissionRescue missingAutoRescue;
    uint32_t autoFallbackQueued = 0;
    uint32_t autoFallbackReplies = 0;
    uint32_t configuredPollRequests = 0;
    uint32_t configuredPollReplies = 0;
    uint32_t configuredPollParsed = 0;
    uint32_t configuredPollQueued = 0;
    uint32_t configuredPollRejected = 0;
    uint32_t manualDmReceived = 0;
    uint32_t manualDmQueued = 0;
    uint32_t manualDmRejected = 0;
    uint32_t cc01WaterRetries = 0;
    uint32_t cc01HoboRetries = 0;
    uint32_t cc01Requests = 0;
    uint32_t cc01Replies = 0;
    uint32_t cc01Parsed = 0;
    uint32_t cc01Queued = 0;
    uint32_t cc01Rejected = 0;
    uint32_t cc01Filtered = 0;
    uint32_t cc01Duplicates = 0;
    uint32_t cc01Dropped = 0;
    uint32_t cc01QueueFull = 0;
    uint32_t cc01LastReplyMs = 0;
    uint32_t cc01LastReplyPacket = 0;
    uint32_t cc01Uploaded = 0;
    uint32_t cc01UploadAttempts = 0;
    int cc01LastHttpStatus = 0;
    uint32_t cc01LastUploadPacket = 0;
    uint32_t cc01LastUploadMs = 0;
    uint32_t mathesonRequests = 0;
    uint32_t mathesonReplies = 0;
    uint32_t mathesonParsed = 0;
    uint32_t mathesonQueued = 0;
    uint32_t mathesonRejected = 0;
    uint32_t mathesonLastReplyMs = 0;
    int lastHttpStatus = 0;
    char lastHttpError[48] = {};
    uint32_t lastHttpAttemptMs = 0;
    uint32_t lastWifiRecoveryMs = 0;
    uint32_t wifiRecoveryCount = 0;
    uint8_t consecutiveHttpTransportFailures = 0;
    uint32_t uploadedJobs = 0;
    uint32_t healthLoopCycles = 0;
    uint32_t healthPostAttempts = 0;

#if defined(HELTEC_V4_OLED)
    cca_aq::Parser aqParser;
    cca_aq::PM aqLast={};
    bool aqStarted=false,aqUart=false,aqPmValid=false,aqAhtValid=false,aqPending=false;
    uint32_t aqBootMs=0,aqPmMs=0,aqAhtMs=0,aqNextAht=0,aqLastReport=0,aqFrames=0;
    uint8_t aqInterval=0;
    float aqTemp=0,aqHumidity=0;
    void serviceAirQuality();
    bool queueAirQuality();
    bool handleAirQualityDm(const String &text,uint32_t sender,uint8_t channel);
#endif
    void pollCc01();
    void pollMatheson();
    void pollConfiguredStations();
    void pollMissingAutomatic();
    void noteAutomaticSensor(uint32_t node, cca_auto_fallback::Kind kind);
    bool sendCc01Dm(const char *command);
    void handleCc01Reply(const meshtastic_MeshPacket &mp);
    void handleMathesonReply(const meshtastic_MeshPacket &mp);
    void handleConfiguredPollReply(const meshtastic_MeshPacket &mp);
    void handleManualSensorReply(const meshtastic_MeshPacket &mp);
    void handleCc01ControlDm(const meshtastic_MeshPacket &mp);
    void persistCc01Settings();
    bool isConfiguredPollReply(uint32_t from) const;
    bool sendCc01Text(uint32_t to, const char *command);

    bool isDuplicate(const meshtastic_MeshPacket &mp);
    bool enqueueMX2001(const meshtastic_MeshPacket &mp);
    bool enqueueMoisturePir(const meshtastic_MeshPacket &mp);
    bool enqueueSoil(const meshtastic_MeshPacket &mp);
    bool enqueueWaterDistance(const meshtastic_MeshPacket &mp);
    bool enqueueWaterQuality(const meshtastic_MeshPacket &mp);
    bool enqueueMX2501(const meshtastic_MeshPacket &mp);
    bool queuePhDm(const meshtastic_MeshPacket &mp,const char *reply);
    bool enqueueEnvironment(const meshtastic_MeshPacket &mp);
    bool enqueueDevice(const meshtastic_MeshPacket &mp);
    void fillCommon(UploadJob &job, const meshtastic_MeshPacket &mp);
    void fillLocalCommon(UploadJob &job, uint16_t sequence);
    void fillStationName(char *dest, size_t destSize, uint32_t from);
    String serializeJob(const UploadJob &job) const;
    bool upload(const UploadJob &job);
};

extern HoboHttpGatewayModule *hoboHttpGatewayModule;

#endif // HOBO_HTTP_GATEWAY_ENABLED
#endif // ARCH_ESP32 && HAS_WIFI
