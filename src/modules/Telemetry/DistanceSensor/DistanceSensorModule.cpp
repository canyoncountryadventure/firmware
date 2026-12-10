#include "configuration.h"

#if defined(DISTANCE_SENSOR_NODE) && defined(ARCH_NRF52)

#include "DistanceSensorModule.h"
#include "../WaterHubTarget.h"
#include "concurrency/LockGuard.h"

#include "FSCommon.h"
#include "MeshService.h"
#include "NodeDB.h"
#include "SPILock.h"
#include "gps/RTC.h"
#include "main.h"

#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#if defined(RAK_4631)
#include <nrf.h>
#endif

namespace
{
static constexpr uint32_t CONFIG_MAGIC = 0x32525457UL; // "WTR2" little-endian
static constexpr uint8_t CONFIG_VERSION = 2;
static constexpr char CONFIG_PATH_A[] = "/prefs/water_distance_a.bin";
static constexpr char CONFIG_PATH_B[] = "/prefs/water_distance_b.bin";
static constexpr char LEGACY_CONFIG_PATH[] = "/prefs/distance_sensor.bin";
static constexpr uint32_t LEGACY_CONFIG_MAGIC = 0x31545344UL; // "DST1"
static constexpr uint8_t LEGACY_CONFIG_VERSION = 1;

static constexpr uint32_t BOOT_SETTLE_MS = 8000UL;
static constexpr uint32_t SENSOR_RETRY_MS = 30000UL;
static constexpr uint32_t DEFAULT_REPORT_INTERVAL_SEC = 3600UL;
static constexpr uint8_t DISTANCE_PACKET_VERSION = 1;
static constexpr uint8_t WATER_MODE_VALUE = 1;
static constexpr uint32_t CONTROL_MAGIC = 0x31435457UL;
static constexpr const char *CONTROL_PATHS[] = {"/prefs/water_control_a.bin", "/prefs/water_control_b.bin"};

// RAK19007 IO1 is Arduino GPIO 17.  It drives the Pololu 2810 ON input.
// The 2810 physical slide switch must remain OFF for firmware control.
#if defined(RAK_4631)
static constexpr uint8_t SENSOR_POWER_PIN = 17;
static constexpr uint32_t SENSOR_POWER_SETTLE_MS = 8000UL;
#endif

struct LegacyPersistentConfig {
    uint32_t magic;
    uint8_t version;
    uint8_t sensorType;
    uint8_t mode;
    uint8_t flags;
    int32_t stageReferenceMm;
    uint32_t trailBaselineMm;
    uint16_t triggerDeltaMm;
    uint16_t clearDeltaMm;
    uint32_t reportIntervalSec;
    uint32_t dailyCount;
    uint32_t lifetimeCount;
    uint32_t dayKey;
    uint8_t checksum;
} __attribute__((packed));

uint8_t legacyChecksum(const LegacyPersistentConfig &record)
{
    const uint8_t *bytes = reinterpret_cast<const uint8_t *>(&record);
    uint8_t checksum = 0;
    for (size_t i = 0; i < sizeof(LegacyPersistentConfig) - 1; ++i)
        checksum ^= bytes[i];
    return checksum;
}

void putLE16(uint8_t *p, uint16_t value)
{
    p[0] = static_cast<uint8_t>(value & 0xFFU);
    p[1] = static_cast<uint8_t>((value >> 8) & 0xFFU);
}

void putLE32(uint8_t *p, uint32_t value)
{
    p[0] = static_cast<uint8_t>(value & 0xFFU);
    p[1] = static_cast<uint8_t>((value >> 8) & 0xFFU);
    p[2] = static_cast<uint8_t>((value >> 16) & 0xFFU);
    p[3] = static_cast<uint8_t>((value >> 24) & 0xFFU);
}

const char *platformName()
{
#if defined(RAK_4631)
    return "RAK4631/RAK19007";
#else
    return "SEEED-XIAO";
#endif
}

bool sequenceNewer(uint32_t a, uint32_t b)
{
    return static_cast<int32_t>(a - b) > 0;
}

void setDistanceSensorPower(bool enabled)
{
#if defined(RAK_4631)
    // Drive the actual nRF52840 P0.17 line used by WisBlock IO1 directly.
    // This bypasses Arduino pin translation and reasserts output direction every
    // time.
    constexpr uint32_t mask = (1UL << SENSOR_POWER_PIN);
    NRF_P0->DIRSET = mask;
    if (enabled)
        NRF_P0->OUTSET = mask;
    else
        NRF_P0->OUTCLR = mask;
#else
    (void)enabled;
#endif
}
} // namespace

DistanceSensorModule::DistanceSensorModule()
    : SinglePortModule("distance_sensor", meshtastic_PortNum_TEXT_MESSAGE_APP), concurrency::OSThread("distance_sensor"),
      uartDriver(DistanceSensorType::UART_GENERIC)
{
    isPromiscuous = true;
    setDefaults();
    setDistanceSensorPower(false);
    setIntervalFromNow(1000);
}

void DistanceSensorModule::setDefaults()
{
    memset(&cfg, 0, sizeof(cfg));
    cfg.magic = CONFIG_MAGIC;
    cfg.version = CONFIG_VERSION;
#if defined(V5_DEFAULT_SENSOR_SEN0313)
    cfg.sensorType = static_cast<uint8_t>(DistanceSensorType::SEN0313_A01NYUB);
#else
    cfg.sensorType = static_cast<uint8_t>(DistanceSensorType::MB7388);
#endif
    cfg.reportIntervalSec = DEFAULT_REPORT_INTERVAL_SEC;
}

uint32_t DistanceSensorModule::configCrc32(const PersistentConfig &record) const
{
    const uint8_t *bytes = reinterpret_cast<const uint8_t *>(&record);
    uint32_t crc = 0xFFFFFFFFUL;
    for (size_t i = 0; i < offsetof(PersistentConfig, crc32); ++i) {
        crc ^= bytes[i];
        for (uint8_t bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ (0xEDB88320UL & (0U - (crc & 1U)));
    }
    return ~crc;
}

bool DistanceSensorModule::configValid(const PersistentConfig &record) const
{
    if (record.magic != CONFIG_MAGIC || record.version != CONFIG_VERSION)
        return false;
    if (record.sensorType > static_cast<uint8_t>(DistanceSensorType::DYP_A08_CONTROLLED))
        return false;
    if ((record.flags & static_cast<uint8_t>(~(FLAG_CALIBRATED | FLAG_CAL_LOCKED))) != 0)
        return false;
    if (record.reportIntervalSec < 5UL || record.reportIntervalSec > 86400UL)
        return false;
    if (record.reserved0 != 0 && (record.reserved0 < 3 || record.reserved0 > 20))
        return false;
    return record.crc32 == configCrc32(record);
}

bool DistanceSensorModule::readConfigSlot(const char *path, PersistentConfig &out) const
{
    if (path == nullptr)
        return false;

    size_t readLength = 0;
    {
        concurrency::LockGuard g(spiLock);
        File file = FSCom.open(path, FILE_O_READ);
        if (!file)
            return false;
        if (file.size() != sizeof(out)) {
            file.close();
            return false;
        }
        readLength = file.read(reinterpret_cast<uint8_t *>(&out), sizeof(out));
        file.close();
    }
    return readLength == sizeof(out) && configValid(out);
}

bool DistanceSensorModule::saveConfig()
{
    PersistentConfig candidate = cfg;
    candidate.magic = CONFIG_MAGIC;
    candidate.version = CONFIG_VERSION;
    // Preserve V6 sample count (0 in previous saved records means default 10).
    candidate.sequence = cfg.sequence + 1U;
    candidate.crc32 = 0;
    candidate.crc32 = configCrc32(candidate);

    const int8_t targetSlot = activeConfigSlot == 0 ? 1 : 0;
    const char *targetPath = targetSlot == 0 ? CONFIG_PATH_A : CONFIG_PATH_B;

    size_t written = 0;
    {
        concurrency::LockGuard g(spiLock);
        File file = FSCom.open(targetPath, FILE_O_WRITE);
        if (!file) {
            LOG_WARN("WaterDistance: failed to open config slot %c", targetSlot == 0 ? 'A' : 'B');
            return false;
        }

        // Adafruit LittleFS FILE_O_WRITE opens at EOF rather than truncating.
        // This is the inactive A/B slot, so reset it to exactly one record before
        // writing. The currently active slot remains untouched until this new
        // record verifies.
        if (!file.seek(0) || !file.truncate()) {
            LOG_WARN("WaterDistance: failed to truncate config slot %c", targetSlot == 0 ? 'A' : 'B');
            file.close();
            return false;
        }

        written = file.write(reinterpret_cast<const uint8_t *>(&candidate), sizeof(candidate));
        file.flush();
        file.close();
    }

    if (written != sizeof(candidate)) {
        LOG_WARN("WaterDistance: short config write to slot %c", targetSlot == 0 ? 'A' : 'B');
        return false;
    }

    PersistentConfig verified = {};
    if (!readConfigSlot(targetPath, verified) || verified.sequence != candidate.sequence) {
        LOG_WARN("WaterDistance: config verification failed for slot %c", targetSlot == 0 ? 'A' : 'B');
        return false;
    }

    cfg = verified;
    activeConfigSlot = targetSlot;
    LOG_INFO("WaterDistance: config saved slot=%c seq=%lu", activeConfigSlot == 0 ? 'A' : 'B',
             static_cast<unsigned long>(cfg.sequence));
    return true;
}

bool DistanceSensorModule::migrateLegacyConfig()
{
    LegacyPersistentConfig legacy = {};
    size_t readLength = 0;
    {
        concurrency::LockGuard g(spiLock);
        File file = FSCom.open(LEGACY_CONFIG_PATH, FILE_O_READ);
        if (!file)
            return false;
        readLength = file.read(reinterpret_cast<uint8_t *>(&legacy), sizeof(legacy));
        file.close();
    }

    if (readLength != sizeof(legacy) || legacy.magic != LEGACY_CONFIG_MAGIC || legacy.version != LEGACY_CONFIG_VERSION ||
        legacy.sensorType > static_cast<uint8_t>(DistanceSensorType::UART_GENERIC) || legacy.reportIntervalSec < 5UL ||
        legacy.reportIntervalSec > 86400UL || legacy.checksum != legacyChecksum(legacy))
        return false;

    setDefaults();
    cfg.sensorType = legacy.sensorType;
    cfg.reportIntervalSec = legacy.reportIntervalSec;
    if ((legacy.flags & 0x01U) != 0) {
        cfg.flags = FLAG_CALIBRATED | FLAG_CAL_LOCKED;
        cfg.stageReferenceMm = legacy.stageReferenceMm;
    }

    if (!saveConfig())
        return false;

    LOG_INFO("WaterDistance: migrated valid legacy config; calibration=%s", (cfg.flags & FLAG_CALIBRATED) ? "YES" : "NO");
    return true;
}

bool DistanceSensorModule::loadConfig()
{
    PersistentConfig slotA = {};
    PersistentConfig slotB = {};
    const bool validA = readConfigSlot(CONFIG_PATH_A, slotA);
    const bool validB = readConfigSlot(CONFIG_PATH_B, slotB);

    if (validA || validB) {
        if (validA && validB) {
            if (sequenceNewer(slotB.sequence, slotA.sequence)) {
                cfg = slotB;
                activeConfigSlot = 1;
            } else {
                cfg = slotA;
                activeConfigSlot = 0;
            }
        } else if (validA) {
            cfg = slotA;
            activeConfigSlot = 0;
        } else {
            cfg = slotB;
            activeConfigSlot = 1;
        }

        LOG_INFO("WaterDistance: restored slot=%c seq=%lu sensor=%s interval=%lus "
                 "calibrated=%s locked=%s",
                 activeConfigSlot == 0 ? 'A' : 'B', static_cast<unsigned long>(cfg.sequence),
                 distanceSensorTypeName(static_cast<DistanceSensorType>(cfg.sensorType)),
                 static_cast<unsigned long>(cfg.reportIntervalSec), (cfg.flags & FLAG_CALIBRATED) ? "YES" : "NO",
                 (cfg.flags & FLAG_CAL_LOCKED) ? "YES" : "NO");
        return true;
    }

    setDefaults();
    activeConfigSlot = -1;
    if (migrateLegacyConfig())
        return true;

    LOG_INFO("WaterDistance v5: no valid config; creating defaults (sensor=%u, 1 "
             "hour, uncalibrated)",
             cfg.sensorType);
    saveConfig();
    return false;
}

uint32_t DistanceSensorModule::controlCrc32(const ControlConfig &record) const
{
    const auto *bytes = reinterpret_cast<const uint8_t *>(&record);
    uint32_t crc = 0xFFFFFFFFUL;
    for (size_t i = 0; i < offsetof(ControlConfig, crc32); ++i) {
        crc ^= bytes[i];
        for (uint8_t bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ (0xEDB88320UL & (0U - (crc & 1U)));
    }
    return ~crc;
}

bool DistanceSensorModule::readControlSlot(int8_t slot, ControlConfig &record) const
{
    concurrency::LockGuard guard(spiLock);
    File file = FSCom.open(CONTROL_PATHS[slot], FILE_O_READ);
    if (!file)
        return false;
    const size_t length = file.size() == sizeof(record) ? file.read(reinterpret_cast<uint8_t *>(&record), sizeof(record)) : 0;
    file.close();
    return length == sizeof(record) && record.magic == CONTROL_MAGIC && record.version == 1 && record.enabled <= 1 &&
           record.reserved == 0 && record.crc32 == controlCrc32(record);
}

void DistanceSensorModule::loadControl()
{
    ControlConfig a = {}, b = {};
    const bool av = readControlSlot(0, a), bv = readControlSlot(1, b);
    waterEnabled = true;
    controlSlot = -1;
    controlSequence = 0;
    if (av || bv) {
        controlSlot = av && (!bv || sequenceNewer(a.sequence, b.sequence)) ? 0 : 1;
        const auto &record = controlSlot == 0 ? a : b;
        waterEnabled = record.enabled != 0;
        controlSequence = record.sequence;
    }
}

bool DistanceSensorModule::saveControl(bool enabled)
{
    ControlConfig candidate = {};
    candidate.magic = CONTROL_MAGIC;
    candidate.sequence = controlSequence + 1;
    candidate.version = 1;
    candidate.enabled = enabled ? 1 : 0;
    candidate.crc32 = controlCrc32(candidate);
    const int8_t slot = controlSlot == 0 ? 1 : 0;
    size_t written = 0;
    {
        concurrency::LockGuard guard(spiLock);
        File file = FSCom.open(CONTROL_PATHS[slot], FILE_O_WRITE);
        if (!file)
            return false;
        if (!file.seek(0) || !file.truncate()) {
            file.close();
            return false;
        }
        written = file.write(reinterpret_cast<const uint8_t *>(&candidate), sizeof(candidate));
        file.flush();
        file.close();
    }
    ControlConfig verified = {};
    if (written != sizeof(candidate) || !readControlSlot(slot, verified) || memcmp(&candidate, &verified, sizeof(candidate)) != 0)
        return false;
    controlSlot = slot;
    controlSequence = verified.sequence;
    return true;
}

void DistanceSensorModule::setWaterEnabled(bool enabled, uint32_t requester, uint8_t channel)
{
    concurrency::LockGuard guard(&sampleLock);
    if (!moduleInitialized) {
        sendTextReply(requester, channel, "WATER starting; retry shortly");
        return;
    }
    if (enabled == waterEnabled) {
        sendTextReply(requester, channel, enabled ? "WATER already ON" : "WATER already OFF; HOBO polling remains active");
        return;
    }
    if (!saveControl(enabled)) {
        sendTextReply(requester, channel, "WATER save failed; state unchanged");
        return;
    }
    const auto pendingJob = sampleJob;
    const uint32_t pendingRequester = sampleRequester;
    const uint8_t pendingChannel = sampleChannel;
    waterEnabled = enabled;
    sampleJob = SampleJob::NONE;
    // Keep the UART idle because the nRF52 core can wait forever in end().
    setDistanceSensorPower(false);
    activeDriver = nullptr;
    activeType = DistanceSensorType::NONE;
    reinitializeSensorPending = enabled;
    consecutiveReadErrors = 0;
    latestReading = {};
    latestReading.status = DistanceReadStatus::NO_SENSOR;
    latestStageValid = false;
    latestSampleCount = 0;
    latestSampleSpreadMm = qcMad = 0;
    qcSuspect = false;
    qc.reset();
    lastSensorAttemptMs = lastReportMs = millis();
    lastSampleMs = millis() - qc.sample(qcConfig, cfg.reportIntervalSec) * 1000UL;
    setIntervalFromNow(enabled ? 0 : 30000);
    if (pendingRequester && pendingJob != SampleJob::NONE && pendingJob != SampleJob::SCHEDULED &&
        pendingJob != SampleJob::AUTO_PROBE)
        sendTextReply(pendingRequester, pendingChannel, "WATER OFF: pending measurement cancelled");
    sendTextReply(requester, channel,
                  enabled ? "WATER ON saved; fresh sampling resumes; calibration retained"
                          : "WATER OFF saved; ultrasonic work stopped; HOBO polling "
                            "remains active");
}

bool DistanceSensorModule::autoDetectSensor()
{
    activeDriver = nullptr;
    activeType = DistanceSensorType::NONE;
    if (sen0590.probe() && sen0590.begin()) {
        activeDriver = &sen0590;
        activeType = DistanceSensorType::SEN0590;
        LOG_INFO("WaterDistance: AUTO detected SEN0590");
        return true;
    }

    // UART probe runs after a nonblocking Pololu warm-up. Do not probe a
    // powered-off MB7388, and do not delay the mesh/HOBO scheduler here.
    mb7388Driver.begin();
    activeDriver = &mb7388Driver;
    activeType = DistanceSensorType::MB7388;
    if (scheduleSample(SampleJob::AUTO_PROBE))
        return true;
    activeDriver = nullptr;
    activeType = DistanceSensorType::NONE;
    return false;
}

bool DistanceSensorModule::configureSensor(DistanceSensorType requested, bool persistSelection)
{
    if (!waterEnabled)
        return false;
    { concurrency::LockGuard guard(&sampleLock); qc.dm.clear(); }
    lastSensorAttemptMs = millis();
    activeDriver = nullptr;
    activeType = DistanceSensorType::NONE;

    if (persistSelection) {
        const uint8_t previous = cfg.sensorType;
        cfg.sensorType = static_cast<uint8_t>(requested);
        if (!saveConfig()) {
            cfg.sensorType = previous;
            return false;
        }
    }

    if (requested == DistanceSensorType::AUTO)
        return autoDetectSensor();

    if (requested == DistanceSensorType::SEN0590) {
        if (!sen0590.begin())
            return false;
        activeDriver = &sen0590;
        activeType = requested;
        return true;
    }

    if (requested == DistanceSensorType::MB7388) {
        if (!mb7388Driver.begin())
            return false;
        activeDriver = &mb7388Driver;
        activeType = requested;
        return true;
    }

    if (requested == DistanceSensorType::DYP_A08_CONTROLLED) {
        // Controlled A08: wired directly to 3.3 V, no Pololu switching.
        if (!a08Driver.begin())
            return false;
        activeDriver = &a08Driver;
        activeType = requested;
        setDistanceSensorPower(false);
        return true;
    }

    if (requested == DistanceSensorType::SEN0311_A02YYUW || requested == DistanceSensorType::SEN0313_A01NYUB ||
        requested == DistanceSensorType::UART_GENERIC) {
        uartDriver.setType(requested);
        if (!uartDriver.begin())
            return false;
        activeDriver = &uartDriver;
        activeType = requested;
        return true;
    }

    return false;
}

DistanceReading DistanceSensorModule::readDistance()
{
    if (activeDriver == nullptr) {
        DistanceReading missing;
        missing.status = DistanceReadStatus::NO_SENSOR;
        missing.measuredAtMs = millis();
        latestReading = missing;
        latestStageValid = false;
        sensorReadErrors++;
        consecutiveReadErrors++;
        return missing;
    }

    // V7 streaming sensors get their eight-second Pololu warm-up.
    // The DYP controlled sensor stays powered directly from the RAK supply
    // and receives a fresh measurement trigger inside its read() method.
    // A single UART/I2C read remains bounded by the sensor driver timeout.
    latestReading = activeDriver->read();

    // Sensor changes require WATER SENSOR; failed reads must preserve
    // calibration.

    if (latestReading.valid()) {
        sensorReadSuccesses++;
        consecutiveReadErrors = 0;
    } else {
        sensorReadErrors++;
        consecutiveReadErrors++;
    }

    latestStageValid = false;
    if (latestReading.valid() && (cfg.flags & FLAG_CALIBRATED) != 0) {
        latestStageMm = cfg.stageReferenceMm - static_cast<int32_t>(latestReading.distanceMm);
        latestStageValid = true;
    }

    if (!latestReading.valid() && consecutiveReadErrors >= 3U && (millis() - lastSensorAttemptMs) >= 1000UL) {
        LOG_WARN("WaterDistance: 3 consecutive sensor errors; reinitializing %s",
                 distanceSensorTypeName(static_cast<DistanceSensorType>(cfg.sensorType)));
        // Reinitialize only AFTER this job releases the sample mutex, to
        // avoid reentering AUTO detection from an in-flight sensor read.
        reinitializeSensorPending = true;
        consecutiveReadErrors = 0;
    }

    return latestReading;
}

bool DistanceSensorModule::scheduleSample(SampleJob job, uint32_t requester, uint8_t channel, int32_t knownStageMm)
{
    concurrency::LockGuard guard(&sampleLock);
    if (!waterEnabled || sampleJob != SampleJob::NONE || activeDriver == nullptr)
        return false;
    sampleJob = job;
    sampleRequester = requester;
    sampleChannel = channel;
    sampleStageMm = knownStageMm;
    sampleCount = 0;
    sampleAttempts = 0;
    gate=WaterQC::Gate{};qcSuspect=false;
    samplePowerOnMs = millis();
    const bool alwaysPoweredControlled = activeType == DistanceSensorType::DYP_A08_CONTROLLED;
#if defined(RAK_4631)
    nextSampleMs = alwaysPoweredControlled ? samplePowerOnMs : samplePowerOnMs + SENSOR_POWER_SETTLE_MS;
#else
    nextSampleMs = samplePowerOnMs;
#endif
    // Only V7 automatic-stream sensors use the IO1 Pololu sensor rail.
    // DYP-A08 Controlled is permanently connected to regulated 3.3 V and
    // spends the interval in its own standby state; do not energize IO1.
    if (!alwaysPoweredControlled)
        setDistanceSensorPower(true);
    return true;
}

bool DistanceSensorModule::sampleBusy()
{
    concurrency::LockGuard guard(&sampleLock);
    return sampleJob != SampleJob::NONE;
}

void DistanceSensorModule::cancelSample()
{
    concurrency::LockGuard guard(&sampleLock);
    sampleJob = SampleJob::NONE;
    setDistanceSensorPower(false);
}

void DistanceSensorModule::serviceSample(uint32_t now)
{
    concurrency::LockGuard guard(&sampleLock);
    if (!waterEnabled || sampleJob == SampleJob::NONE)
        return;

    // On the MB7388, discard warm-up frames before the first fresh read.
    // This work is quick; the eight-second deadline does not sleep this thread.
    if (static_cast<int32_t>(now - nextSampleMs) < 0) {
        if (activeType == DistanceSensorType::MB7388) {
            for (int pending = Serial1.available(); pending > 0; --pending)
                Serial1.read();
        }
        return;
    }

    const SampleJob completed = sampleJob;
    const uint32_t requester = sampleRequester;
    const uint8_t channel = sampleChannel;
    const int32_t knownStage = sampleStageMm;

    if (completed == SampleJob::AUTO_PROBE) {
        DistanceReading probe = mb7388Driver.read();
        if (probe.valid()) {
            activeDriver = &mb7388Driver;
            activeType = DistanceSensorType::MB7388;
            latestReading = probe;
            LOG_INFO("WaterDistance: AUTO detected MB7388");
        } else {
            uartDriver.setType(DistanceSensorType::UART_GENERIC);
            uartDriver.begin();
            probe = uartDriver.read();
            if (probe.valid()) {
                activeDriver = &uartDriver;
                activeType = DistanceSensorType::UART_GENERIC;
                latestReading = probe;
                LOG_INFO("WaterDistance: AUTO detected DFRobot UART ultrasonic");
            } else {
                activeDriver = nullptr;
                activeType = DistanceSensorType::NONE;
                LOG_WARN("WaterDistance: AUTO found no supported UART sensor");
            }
        }
        setDistanceSensorPower(false);
        sampleJob = SampleJob::NONE;
        return;
    }

    const DistanceReading reading = readDistance();
    ++sampleAttempts;
    const uint8_t requiredSamples = targetSamples();
    if (reading.valid() && sampleCount < requiredSamples)
        sampleValues[sampleCount++] = reading.distanceMm;
    if (sampleCount < requiredSamples && sampleAttempts < requiredSamples * 2U)
    {
        // A08A UART Controlled requires >100 ms between triggers.
        // Leave V7 sensor cadence unchanged.
        nextSampleMs = millis() + (activeType == DistanceSensorType::DYP_A08_CONTROLLED ? 200UL : 80UL);
        return;
    }

    bool enough=sampleCount>=requiredSamples;
    uint32_t mid=0,spread=0;qcMad=0;
    if(enough){mid=WaterQC::median(sampleValues,sampleCount);spread=sampleValues[sampleCount-1]-sampleValues[0];qcMad=WaterQC::mad(sampleValues,sampleCount,mid);}
    bool scheduled=completed==SampleJob::SCHEDULED;
    bool cal=(cfg.flags&FLAG_CALIBRATED)!=0;
    bool alarm=enough&&scheduled&&qc.trigger(qcConfig,mid,now,cal,cfg.stageReferenceMm-static_cast<int32_t>(mid));
    qcSuspect=qcSuspect||alarm||(scheduled&&qcConfig.mode==WaterQC::ADAPTIVE&&qc.baseline&&enough&&mid<qc.last&&qc.last-mid>=qcConfig.rise);
    auto result=gate.check(qcConfig,enough,mid,spread,qcMad,qc.baseline,qc.last,completed==SampleJob::CALIBRATE,alarm);
    if(result==WaterQC::Gate::RETRY){++qcRetries;sampleAttempts=sampleCount=0;nextSampleMs=millis()+5000UL;return;}
    bool rejected=result==WaterQC::Gate::REJECT;
    if(rejected)++qcRejects;else ++qcPasses;
    setDistanceSensorPower(false);
    sampleJob = SampleJob::NONE;
    latestSampleCount = sampleCount;
    latestSampleSpreadMm = spread;
    if (sampleCount < requiredSamples || rejected)
    {
        if (latestReading.valid())
            latestReading.status = DistanceReadStatus::TIMEOUT;
        latestReading.distanceMm = 0;
        latestStageValid = false;
        LOG_WARN("WaterDistance: burst failed: %u/%u valid samples in %u attempts", sampleCount, requiredSamples, sampleAttempts);
        if (completed == SampleJob::CALIBRATE || completed == SampleJob::VERIFY)
        {
            sendTextReply(requester, channel,
                          completed == SampleJob::CALIBRATE ? "CAL failed: QA/QC rejected measurement. Check "
                                                              "sensor/wiring."
                                                            : "VERIFY failed: QA/QC rejected measurement");
            return;
        }
    }
    else
    {
        std::sort(sampleValues, sampleValues + sampleCount);
        // The packet stores whole millimeters; round the even median to the
        // nearest millimeter.
        const uint8_t center = requiredSamples / 2U;
        const uint32_t median = (requiredSamples & 1U) ? sampleValues[center]
            : static_cast<uint32_t>((static_cast<uint64_t>(sampleValues[center - 1]) + sampleValues[center] + 1U) / 2U);
        const uint32_t low = sampleValues[0];
        const uint32_t high = sampleValues[requiredSamples - 1];
        latestSampleSpreadMm = high - low;
        latestReading.status = DistanceReadStatus::OK;
        latestReading.distanceMm = median;
        latestReading.measuredAtMs = millis();
        latestStageValid = (cfg.flags & FLAG_CALIBRATED) != 0;
        if (latestStageValid)
            latestStageMm = cfg.stageReferenceMm - static_cast<int32_t>(median);
        LOG_INFO("WaterDistance: median of %u=%lumm spread=%lumm attempts=%u", requiredSamples, static_cast<unsigned long>(median),
                 static_cast<unsigned long>(latestSampleSpreadMm), sampleAttempts);
        if (completed == SampleJob::CALIBRATE)
        {
            finishCalibration(knownStage, requester, channel, median, low, high);
            return;
        }
        if (completed == SampleJob::VERIFY)
        {
            replyVerify(requester, channel, median, low, high);
            return;
        }
    }
    switch (completed)
    {
    case SampleJob::SCHEDULED:
        completeQC(!rejected&&enough,millis());
        break;
    case SampleJob::STATUS:
        replyStatus(requester, channel, false);
        break;
    case SampleJob::READ:
        // Fresh fallback seeds only DM history, never the AUTO window.
        if (!rejected && enough)
            qc.dm.add({millis(), 0, latestReading.distanceMm, uint16_t(latestSampleSpreadMm), uint16_t(qcMad)});
        else
            qc.dm.blocked=true;
        replyRead(requester, channel, false);
        break;
    case SampleJob::RAW:
        replyRead(requester, channel, completed == SampleJob::RAW);
        break;
    case SampleJob::TELEMETRY_NOW:
        sendTextReply(requester, channel, sendDistanceTelemetry()
                          ? "TELEMETRY NOW: packet queued" : "TELEMETRY NOW: allocation failed");
        break;
    default:
        break;
    }
}

bool DistanceSensorModule::sendDistanceTelemetry()
{
    if (!waterEnabled)
        return false;
    meshtastic_MeshPacket *packet = allocDataPacket();
    if (packet == nullptr) {
        LOG_WARN("WaterDistance: telemetry packet allocation failed");
        return false;
    }

    telemetrySequence++;
    uint8_t *payload = packet->decoded.payload.bytes;
    memset(payload, 0, 24);
    payload[0] = 'D';
    payload[1] = 'S';
    payload[2] = DISTANCE_PACKET_VERSION;
    payload[3] = WATER_MODE_VALUE;
    payload[4] = static_cast<uint8_t>(activeType);

    const uint32_t validTime = getValidTime(RTCQualityDevice);
    uint8_t flags = 0;
    if (latestReading.valid())
        flags |= 0x01;
    if ((cfg.flags & FLAG_CALIBRATED) != 0)
        flags |= 0x02;
    if (validTime != 0)
        flags |= 0x08;
    payload[5] = flags;

    putLE16(&payload[6], telemetrySequence);
    putLE32(&payload[8], latestReading.valid() ? latestReading.distanceMm : 0U);
    putLE32(&payload[12], static_cast<uint32_t>(latestStageValid ? latestStageMm : INT32_MIN));
    putLE32(&payload[16], static_cast<uint32_t>((cfg.flags & FLAG_CALIBRATED) ? cfg.stageReferenceMm : 0));
    putLE32(&payload[20], validTime);

    packet->decoded.payload.size = 24;
    packet->decoded.portnum = meshtastic_PortNum_PRIVATE_APP;
    packet->decoded.want_response = false;
    packet->to = waterHubDestination();
    packet->want_ack = packet->to != NODENUM_BROADCAST;
    packet->channel = 0;
    packet->priority = meshtastic_MeshPacket_Priority_RELIABLE;
    service->sendToMesh(packet, RX_SRC_LOCAL, true);

    LOG_INFO("WaterDistance TX sensor=%s raw=%lumm stage=%ldmm valid=%s seq=%u", distanceSensorTypeName(activeType),
             static_cast<unsigned long>(latestReading.distanceMm), static_cast<long>(latestStageMm),
             latestStageValid ? "YES" : "NO", telemetrySequence);
    return true;
}

bool DistanceSensorModule::sendTextReply(uint32_t destination, uint8_t channel, const char *text)
{
    if (text == nullptr || destination == 0)
        return false;

    meshtastic_MeshPacket *packet = allocDataPacket();
    if (packet == nullptr)
        return false;

    size_t len = strlen(text);
    if (len > sizeof(packet->decoded.payload.bytes))
        len = sizeof(packet->decoded.payload.bytes);
    memcpy(packet->decoded.payload.bytes, text, len);
    packet->decoded.payload.size = len;
    packet->decoded.portnum = meshtastic_PortNum_TEXT_MESSAGE_APP;
    packet->decoded.want_response = false;
    packet->to = destination;
    packet->channel = channel;
    packet->want_ack = true;
    packet->priority = meshtastic_MeshPacket_Priority_RELIABLE;
    service->sendToMesh(packet, RX_SRC_LOCAL, true);
    return true;
}

bool DistanceSensorModule::calibrateStage(int32_t knownStageMm, uint32_t requester, uint8_t channel)
{
    if ((cfg.flags & FLAG_CAL_LOCKED) != 0) {
        sendTextReply(requester, channel, "CAL LOCKED. To change it: CAL UNLOCK CONFIRM");
        return false;
    }
    if (activeDriver == nullptr) {
        sendTextReply(requester, channel, "CAL failed: no active sensor");
        return false;
    }

    if (!scheduleSample(SampleJob::CALIBRATE, requester, channel, knownStageMm)) {
        sendTextReply(requester, channel, "WATER BUSY: sensor unavailable or measurement in progress");
        return false;
    }
    return true;
}

bool DistanceSensorModule::finishCalibration(int32_t knownStageMm, uint32_t requester, uint8_t channel,
                                             uint32_t median, uint32_t minMm, uint32_t maxMm)
{
    const int64_t reference = static_cast<int64_t>(median) + static_cast<int64_t>(knownStageMm);
    if (reference < INT32_MIN || reference > INT32_MAX) {
        sendTextReply(requester, channel, "CAL failed: reference is outside supported range");
        return false;
    }

    const PersistentConfig previous = cfg;
    cfg.stageReferenceMm = static_cast<int32_t>(reference);
    cfg.calibrationRawMm = median;
    cfg.calibrationStageMm = knownStageMm;
    cfg.calibrationUnix = getValidTime(RTCQualityDevice);
    cfg.flags |= FLAG_CALIBRATED | FLAG_CAL_LOCKED;

    if (!saveConfig()) {
        cfg = previous;
        sendTextReply(requester, channel, "CAL failed: could not verify persistent save");
        return false;
    }

    latestReading.status = DistanceReadStatus::OK;
    latestReading.distanceMm = median;
    latestReading.measuredAtMs = millis();
    latestStageMm = knownStageMm;
    latestStageValid = true;
    qc.reset();lastSampleMs=lastReportMs=millis();

    char reply[230] = {};
    snprintf(reply, sizeof(reply),
             "CAL SAVED + LOCKED\nRaw median: %.3f ft (%lumm)\nKnown stage: %.3f "
             "ft\nReference: %.3f ft\nSamples:%u\nSample spread: %lumm",
             median / 304.8f, static_cast<unsigned long>(median), knownStageMm / 304.8f, cfg.stageReferenceMm / 304.8f,
             latestSampleCount, static_cast<unsigned long>(maxMm - minMm));
    sendTextReply(requester, channel, reply);
    return true;
}

void DistanceSensorModule::replyStatus(uint32_t requester, uint8_t channel, bool refreshReading)
{
    // A refreshed reading is queued by handleReceived; never stall this reply.
    (void)refreshReading;

    const bool calibrated = (cfg.flags & FLAG_CALIBRATED) != 0;
    const bool locked = (cfg.flags & FLAG_CAL_LOCKED) != 0;
    const bool ready = calibrated && locked && latestReading.valid() && activeDriver != nullptr;

    char reply[230] = {};
    if (latestStageValid) {
        snprintf(reply, sizeof(reply),
                 "WATER NODE %s\nReady:%s Sensor:%s\nCal:%s %s "
                 "Interval:%lus\nLast:%s %lumm Stage:%.3fft\nReads OK/ERR:%lu/%lu",
                 platformName(), ready ? "YES" : "NO", distanceSensorTypeName(activeType), calibrated ? "VALID" : "NOT SET",
                 locked ? "LOCKED" : "UNLOCKED", static_cast<unsigned long>(cfg.reportIntervalSec),
                 distanceReadStatusName(latestReading.status), static_cast<unsigned long>(latestReading.distanceMm),
                 latestStageMm / 304.8f, static_cast<unsigned long>(sensorReadSuccesses),
                 static_cast<unsigned long>(sensorReadErrors));
    } else {
        snprintf(reply, sizeof(reply),
                 "WATER NODE %s\nReady:%s Sensor:%s\nCal:%s %s "
                 "Interval:%lus\nLast:%s %lumm Stage:N/A\nReads OK/ERR:%lu/%lu",
                 platformName(), ready ? "YES" : "NO", distanceSensorTypeName(activeType), calibrated ? "VALID" : "NOT SET",
                 locked ? "LOCKED" : "UNLOCKED", static_cast<unsigned long>(cfg.reportIntervalSec),
                 distanceReadStatusName(latestReading.status), static_cast<unsigned long>(latestReading.distanceMm),
                 static_cast<unsigned long>(sensorReadSuccesses), static_cast<unsigned long>(sensorReadErrors));
    }
    sendTextReply(requester, channel, reply);
}

void DistanceSensorModule::replyRead(uint32_t requester, uint8_t channel, bool rawOnly)
{
    const DistanceReading r = latestReading;
    if (!r.valid()) {
        char reply[120] = {};
        snprintf(reply, sizeof(reply), "READ failed: %s", distanceReadStatusName(r.status));
        sendTextReply(requester, channel, reply);
        return;
    }

    char reply[210] = {};
    if (rawOnly) {
        snprintf(reply, sizeof(reply), "RAW: %lumm = %.2f cm = %.3f ft", static_cast<unsigned long>(r.distanceMm),
                 r.distanceMm / 10.0f, r.distanceMm / 304.8f);
    } else if (latestStageValid) {
        snprintf(reply, sizeof(reply), "WATER READ\nRaw: %.3f ft (%lumm)\nStage: %.3f ft (%.1f cm)", r.distanceMm / 304.8f,
                 static_cast<unsigned long>(r.distanceMm), latestStageMm / 304.8f, latestStageMm / 10.0f);
    } else {
        snprintf(reply, sizeof(reply),
                 "WATER READ\nRaw: %.3f ft (%lumm)\nStage: NOT CALIBRATED\nUse "
                 "WATER CAL STAGE 1.42FT",
                 r.distanceMm / 304.8f,
                 static_cast<unsigned long>(r.distanceMm));
    }
    const size_t used = strlen(reply);
    snprintf(reply + used, sizeof(reply) - used, "\nSamples:%u Spread:%lumm MAD:%lumm QC:%s", latestSampleCount,
             static_cast<unsigned long>(latestSampleSpreadMm), static_cast<unsigned long>(qcMad), r.valid()?(latestSampleSpreadMm<=20?"GOOD":"QUESTIONABLE"):"INVALID");
    if (!rawOnly) {
        const size_t n=strlen(reply);
        snprintf(reply+n,sizeof(reply)-n,"\nBursts:1 Fresh");
    }
    sendTextReply(requester, channel, reply);
}

bool DistanceSensorModule::replyRolling(uint32_t requester, uint8_t channel)
{
    concurrency::LockGuard guard(&sampleLock);
    if (!waterEnabled || !qcReady || !moduleInitialized || !activeDriver || qc.uncertain)
        return false;
    const uint32_t sample=qc.sample(qcConfig,cfg.reportIntervalSec);
    const uint32_t report=qc.report(qcConfig,cfg.reportIntervalSec);
    if(!sample || !report)return false;
    const bool latestOnly=qcConfig.mode==WaterQC::INSTANT||qc.state!=WaterQC::NORMAL||qcConfig.force;
    const auto v=qc.dm.read(millis(),sample*1000UL,report*1000UL,
                            uint16_t(std::min<uint32_t>(180,report/sample)),latestOnly);
    if(!v.count)return false;
    // Preserve the existing Heltec text-parser contract and leave AUTO state alone.
    char reply[210]={};
    if(cfg.flags&FLAG_CALIBRATED){
        const int32_t stage=cfg.stageReferenceMm-static_cast<int32_t>(v.distance);
        snprintf(reply,sizeof(reply),"WATER READ\nRaw: %.3f ft (%lumm)\nStage: %.3f ft (%.1f cm)",
                 v.distance/304.8f,(unsigned long)v.distance,stage/304.8f,stage/10.0f);
    }else{
        snprintf(reply,sizeof(reply),"WATER READ\nRaw: %.3f ft (%lumm)\nStage: NOT CALIBRATED",
                 v.distance/304.8f,(unsigned long)v.distance);
    }
    const size_t n=strlen(reply);
    snprintf(reply+n,sizeof(reply)-n,
             "\nSamples:%u Spread:%umm MAD:%umm QC:%s\nBursts:%u %s Age:%lus",
             unsigned(targetSamples()),unsigned(v.spread),unsigned(v.mad),v.spread<=20?"GOOD":"QUESTIONABLE",
             unsigned(v.count),latestOnly?"Latest":"Mean",(unsigned long)(v.ageMs/1000UL));
    sendTextReply(requester,channel,reply);
    return true;
}

void DistanceSensorModule::replySensor(uint32_t requester, uint8_t channel)
{
    char reply[200] = {};
    snprintf(reply, sizeof(reply), "SENSOR\nWater:%s\nConfigured:%s\nActive:%s\nInterface:%s\nLast:%s",
             waterEnabled ? "ON" : "OFF", distanceSensorTypeName(static_cast<DistanceSensorType>(cfg.sensorType)),
             distanceSensorTypeName(activeType), activeDriver ? activeDriver->interfaceName() : "NONE",
             distanceReadStatusName(latestReading.status));
    sendTextReply(requester, channel, reply);
}

void DistanceSensorModule::replyCalibration(uint32_t requester, uint8_t channel)
{
    const bool calibrated = (cfg.flags & FLAG_CALIBRATED) != 0;
    const bool locked = (cfg.flags & FLAG_CAL_LOCKED) != 0;
    char reply[220] = {};

    if (!calibrated) {
        snprintf(reply, sizeof(reply), "CAL STATUS\nCalibration:NOT SET\nLock:%s\nUse WATER CAL STAGE 1.42FT",
                 locked ? "LOCKED" : "UNLOCKED");
    } else if (cfg.calibrationRawMm != 0) {
        snprintf(reply, sizeof(reply),
                 "CAL STATUS\nCalibration:VALID %s\nReference:%.3fft\nAt cal: raw "
                 "%.3fft, stage %.3fft\nSaved seq:%lu",
                 locked ? "LOCKED" : "UNLOCKED", cfg.stageReferenceMm / 304.8f, cfg.calibrationRawMm / 304.8f,
                 cfg.calibrationStageMm / 304.8f, static_cast<unsigned long>(cfg.sequence));
    } else {
        snprintf(reply, sizeof(reply),
                 "CAL STATUS\nCalibration:VALID %s\nReference:%.3fft\nMigrated "
                 "legacy calibration\nSaved seq:%lu",
                 locked ? "LOCKED" : "UNLOCKED", cfg.stageReferenceMm / 304.8f, static_cast<unsigned long>(cfg.sequence));
    }
    sendTextReply(requester, channel, reply);
}

void DistanceSensorModule::replyVerify(uint32_t requester, uint8_t channel, uint32_t median, uint32_t minMm,
                                       uint32_t maxMm)
{

    latestReading.status = DistanceReadStatus::OK;
    latestReading.distanceMm = median;
    latestReading.measuredAtMs = millis();
    latestStageValid = (cfg.flags & FLAG_CALIBRATED) != 0;
    if (latestStageValid)
        latestStageMm = cfg.stageReferenceMm - static_cast<int32_t>(median);

    char reply[220] = {};
    if (latestStageValid) {
        snprintf(reply, sizeof(reply),
                 "VERIFY OK\nMedian:%lumm (%.3fft)\nRange:%lu-%lumm "
                 "Spread:%lumm\nStage:%.3fft",
                 static_cast<unsigned long>(median), median / 304.8f, static_cast<unsigned long>(minMm),
                 static_cast<unsigned long>(maxMm), static_cast<unsigned long>(maxMm - minMm), latestStageMm / 304.8f);
    } else {
        snprintf(reply, sizeof(reply),
                 "VERIFY OK\nMedian:%lumm (%.3fft)\nRange:%lu-%lumm "
                 "Spread:%lumm\nStage:NOT CALIBRATED",
                 static_cast<unsigned long>(median), median / 304.8f, static_cast<unsigned long>(minMm),
                 static_cast<unsigned long>(maxMm), static_cast<unsigned long>(maxMm - minMm));
    }
    sendTextReply(requester, channel, reply);
}

bool DistanceSensorModule::normalizeCommand(const uint8_t *bytes, size_t size, char *out, size_t outSize)
{
    if (bytes == nullptr || out == nullptr || outSize < 2 || size == 0)
        return false;

    size_t n = size;
    if (n >= outSize)
        n = outSize - 1;
    memcpy(out, bytes, n);
    out[n] = '\0';

    char *start = out;
    while (*start && std::isspace(static_cast<unsigned char>(*start)))
        ++start;
    if (*start == '/')
        ++start;
    if (start != out)
        memmove(out, start, strlen(start) + 1);

    size_t len = strlen(out);
    while (len > 0 && std::isspace(static_cast<unsigned char>(out[len - 1])))
        out[--len] = '\0';
    for (size_t i = 0; i < len; ++i)
        out[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[i])));

    // Combined Water + HOBO firmware: only explicitly prefixed WATER commands
    // belong to this module. Bare READ/STATUS/etc. are reserved for HOBO and
    // other command modules, preventing command collisions and reply loops.
    if (strncmp(out, "WATER ", 6) == 0) {
        memmove(out, out + 6, strlen(out + 6) + 1);
    } else if (strcmp(out, "WATER") == 0) {
        strcpy(out, "HELP");
    } else if (strncmp(out, "SAMPLES", 7) != 0 && strcmp(out, "SENSOR RESTART") != 0 && strncmp(out,"MODE",4)!=0 && strncmp(out,"QC ",3)!=0 && strncmp(out,"ADAPT ",6)!=0 && strncmp(out,"FLOOD ",6)!=0 && strncmp(out,"RECOVERY ",9)!=0 && strncmp(out,"BUFFER ",7)!=0 && strncmp(out,"AGG ",4)!=0) {
        return false;
    }

    return out[0] != '\0';
}

bool DistanceSensorModule::parseDistanceMm(const char *text, int32_t &valueMm)
{
    if (text == nullptr)
        return false;
    while (*text == ' ' || *text == '\t')
        ++text;

    char *end = nullptr;
    const float value = strtof(text, &end);
    if (end == text || !std::isfinite(value))
        return false;
    while (*end == ' ' || *end == '\t')
        ++end;

    float multiplier = 0.0f;
    if (strcmp(end, "MM") == 0)
        multiplier = 1.0f;
    else if (strcmp(end, "CM") == 0)
        multiplier = 10.0f;
    else if (strcmp(end, "M") == 0)
        multiplier = 1000.0f;
    else if (strcmp(end, "IN") == 0)
        multiplier = 25.4f;
    else if (strcmp(end, "FT") == 0)
        multiplier = 304.8f;
    else
        return false;

    const double mm = static_cast<double>(value) * multiplier;
    if (mm < static_cast<double>(INT32_MIN) || mm > static_cast<double>(INT32_MAX))
        return false;
    valueMm = static_cast<int32_t>(lround(mm));
    return true;
}

bool DistanceSensorModule::parseIntervalSeconds(const char *text, uint32_t &seconds)
{
    if (text == nullptr)
        return false;
    while (*text == ' ' || *text == '\t')
        ++text;

    char *end = nullptr;
    const float value = strtof(text, &end);
    if (end == text || !std::isfinite(value) || value <= 0)
        return false;
    while (*end == ' ' || *end == '\t')
        ++end;

    float multiplier = 0.0f;
    if (strcmp(end, "S") == 0 || strcmp(end, "SEC") == 0 || strcmp(end, "SECS") == 0)
        multiplier = 1.0f;
    else if (strcmp(end, "M") == 0 || strcmp(end, "MIN") == 0 || strcmp(end, "MINS") == 0)
        multiplier = 60.0f;
    else if (strcmp(end, "H") == 0 || strcmp(end, "HR") == 0 || strcmp(end, "HRS") == 0)
        multiplier = 3600.0f;
    else
        return false;

    const double total = static_cast<double>(value) * multiplier;
    if (total < 5.0 || total > 86400.0)
        return false;
    seconds = static_cast<uint32_t>(lround(total));
    return true;
}

bool DistanceSensorModule::wantPacket(const meshtastic_MeshPacket *p)
{
    return p != nullptr && p->decoded.portnum == meshtastic_PortNum_TEXT_MESSAGE_APP;
}

ProcessMessage DistanceSensorModule::handleReceived(const meshtastic_MeshPacket &mp)
{
    if (nodeDB == nullptr || mp.decoded.portnum != meshtastic_PortNum_TEXT_MESSAGE_APP)
        return ProcessMessage::CONTINUE;

    const uint32_t ourNode = nodeDB->getNodeNum();
    if (mp.to != ourNode || mp.from == ourNode)
        return ProcessMessage::CONTINUE;

    char command[110] = {};
    if (!normalizeCommand(mp.decoded.payload.bytes, mp.decoded.payload.size, command, sizeof(command)))
        return ProcessMessage::CONTINUE;

    if (strcmp(command, "ON") == 0 || strcmp(command, "SENSOR ON") == 0 || strcmp(command, "OFF") == 0 ||
        strcmp(command, "SENSOR OFF") == 0) {
        setWaterEnabled(strcmp(command, "ON") == 0 || strcmp(command, "SENSOR ON") == 0, mp.from, mp.channel);
        return ProcessMessage::CONTINUE;
    }

    if (!moduleInitialized) {
        sendTextReply(mp.from, mp.channel, "WATER starting; retry shortly");
        return ProcessMessage::CONTINUE;
    }

    if (!waterEnabled) {
        if (strcmp(command, "SENSOR") == 0)
            replySensor(mp.from, mp.channel);
        else if (strcmp(command, "CAL STATUS") == 0)
            replyCalibration(mp.from, mp.channel);
        else if (strcmp(command, "HELP") == 0)
            sendTextReply(mp.from, mp.channel,
                          "WATER OFF | WATER ON | WATER STATUS | WATER SENSOR "
                          "| WATER CAL STATUS; HOBO remains active");
        else
            sendTextReply(mp.from, mp.channel,
                          "WATER OFF; saved across reboot. Use WATER ON to "
                          "resume; HOBO polling remains active");
        return ProcessMessage::CONTINUE;
    }

    if(qcCommand(command,mp.from,mp.channel))return ProcessMessage::CONTINUE;

    // Prevent CAL RESET/LOCK/UNLOCK from racing an in-progress median
    // calibration. CAL STATUS remains safe to inspect at any time.
    if (sampleBusy() && strncmp(command, "CAL ", 4) == 0 && strcmp(command, "CAL STATUS") != 0 &&
        strncmp(command, "CAL STAGE ", 10) != 0) {
        sendTextReply(mp.from, mp.channel, "WATER BUSY: retry calibration setting after current read");
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "SENSOR RESTART") == 0) {
        if (sampleBusy()) {
            sendTextReply(mp.from, mp.channel, "SENSOR RESTART busy; retry after current reading");
        } else {
            reinitializeSensorPending = true;
            setIntervalFromNow(0);
            sendTextReply(mp.from, mp.channel,
                          "SENSOR RESTART queued: driver reinitializes; selection/calibration preserved");
        }
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "SAMPLES") == 0 || strncmp(command, "SAMPLES ", 8) == 0) {
        if (strcmp(command, "SAMPLES") == 0) {
            char reply[90] = {};
            snprintf(reply, sizeof(reply), "WATER SAMPLES: %u fresh readings (max %u attempts). Saved across reboot.",
                     targetSamples(), targetSamples() * 2U);
            sendTextReply(mp.from, mp.channel, reply);
            return ProcessMessage::CONTINUE;
        }
        if (sampleBusy()) {
            sendTextReply(mp.from, mp.channel, "SAMPLES busy; retry after current reading");
            return ProcessMessage::CONTINUE;
        }
        const char *arg = command + 8;
        char *end = nullptr;
        const long requested = strtol(arg, &end, 10);
        if (!arg[0] || !end || *end != '\0' || requested < 3 || requested > 20) {
            sendTextReply(mp.from, mp.channel, "SAMPLES range: 3-20. Example: SAMPLES 10");
            return ProcessMessage::CONTINUE;
        }
        const uint8_t previous = cfg.reserved0;
        cfg.reserved0 = static_cast<uint8_t>(requested);
        if (!saveConfig()) {
            cfg.reserved0 = previous;
            sendTextReply(mp.from, mp.channel, "SAMPLES failed to save; unchanged");
        } else {
            qc.dm.clear();
            char reply[90] = {};
            snprintf(reply, sizeof(reply), "SAMPLES SAVED: %ld fresh readings, max %ld attempts; survives reboot",
                     requested, requested * 2L);
            sendTextReply(mp.from, mp.channel, reply);
        }
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "HELP") == 0) {
        sendTextReply(mp.from, mp.channel,
                      "V12 CONTROL: WATER OFF | WATER ON | WATER SENSOR "
                      "ON/OFF; saved across reboot; HOBO unaffected");
        // Split the complete water command reference into LoRa-safe messages so
        // every command is explicit.
        sendTextReply(mp.from, mp.channel,
                      "WATER HELP 1/5 CORE: WATER | WATER HELP | WATER STATUS | WATER CHECK "
                      "| WATER INSTALL | WATER READ | WATER RAW | WATER VERIFY");
        sendTextReply(mp.from, mp.channel,
                      "WATER HELP 2/5 SENSOR: WATER SENSOR | WATER SENSOR MB7388 | WATER "
                      "SENSOR AUTO | WATER SENSOR SEN0590 | WATER SENSOR SEN0311 | WATER "
                      "SENSOR A02YYUW | WATER SENSOR SEN0313 | WATER SENSOR A01NYUB | WATER SENSOR DYP-A08");
        sendTextReply(mp.from, mp.channel,
                      "WATER HELP 3/5 CAL: WATER CAL STATUS | WATER CAL STAGE "
                      "1.42FT | WATER CAL LOCK | WATER CAL UNLOCK | WATER CAL "
                      "UNLOCK CONFIRM | WATER CAL RESET | WATER CAL RESET CONFIRM");
        sendTextReply(mp.from, mp.channel,
                      "WATER HELP 4/5 CONFIG: WATER INTERVAL 1H | WATER RESET WATER | WATER "
                      "RESET WATER CONFIRM | WATER TELEMETRY NOW | WATER SAMPLES 20 | WATER MODE");
        sendTextReply(mp.from,mp.channel,"WATER HELP 5/5: MODE ADAPTIVE | ADAPT HELP | QC STATUS | FLOOD STATUS | BUFFER STATUS");
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "STATUS") == 0 || strcmp(command, "CHECK") == 0 || strcmp(command, "INSTALL") == 0) {
        if (!scheduleSample(SampleJob::STATUS, mp.from, mp.channel))
            sendTextReply(mp.from, mp.channel, "WATER BUSY: sensor unavailable or measurement in progress");
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "SENSOR") == 0) {
        replySensor(mp.from, mp.channel);
        return ProcessMessage::CONTINUE;
    }

    if (strncmp(command, "SENSOR ", 7) == 0) {
        if (sampleBusy()) {
            sendTextReply(mp.from, mp.channel, "WATER BUSY: finish current sensor read before changing sensor");
            return ProcessMessage::CONTINUE;
        }
        DistanceSensorType requested = DistanceSensorType::NONE;
        const char *arg = command + 7;
        if (strcmp(arg, "AUTO") == 0)
            requested = DistanceSensorType::AUTO;
        else if (strcmp(arg, "SEN0590") == 0)
            requested = DistanceSensorType::SEN0590;
        else if (strcmp(arg, "SEN0311") == 0 || strcmp(arg, "A02YYUW") == 0)
            requested = DistanceSensorType::SEN0311_A02YYUW;
        else if (strcmp(arg, "SEN0313") == 0 || strcmp(arg, "A01NYUB") == 0)
            requested = DistanceSensorType::SEN0313_A01NYUB;
        else if (strcmp(arg, "MB7388") == 0 || strcmp(arg, "MAXBOTIX") == 0)
            requested = DistanceSensorType::MB7388;
        else if (strcmp(arg, "DYP-A08") == 0 || strcmp(arg, "A08") == 0 ||
                 strcmp(arg, "A08-CONTROLLED") == 0 || strcmp(arg, "DYP-A08-CONTROLLED") == 0)
            requested = DistanceSensorType::DYP_A08_CONTROLLED;

        if (requested == DistanceSensorType::NONE) {
            sendTextReply(mp.from, mp.channel, "SENSOR options: MB7388, A01NYUB, A02YYUW, DYP-A08, SEN0590, AUTO");
            return ProcessMessage::CONTINUE;
        }

        const DistanceSensorType current = static_cast<DistanceSensorType>(cfg.sensorType);
        if (requested != current && (cfg.flags & FLAG_CAL_LOCKED) != 0) {
            sendTextReply(mp.from, mp.channel,
                          "SENSOR change blocked: calibration is LOCKED. Use CAL "
                          "UNLOCK CONFIRM or CAL RESET CONFIRM.");
            return ProcessMessage::CONTINUE;
        }

        if (requested != current && (cfg.flags & FLAG_CALIBRATED) != 0) {
            cfg.flags &= static_cast<uint8_t>(~FLAG_CALIBRATED);
            cfg.stageReferenceMm = 0;
            cfg.calibrationRawMm = 0;
            cfg.calibrationStageMm = 0;
            cfg.calibrationUnix = 0;
        }

        const bool online = configureSensor(requested, true);
        qc.reset();lastSampleMs=lastReportMs=millis();
        char reply[150] = {};
        snprintf(reply, sizeof(reply), "SENSOR saved:%s\nActive:%s", distanceSensorTypeName(requested),
                 online ? (requested == DistanceSensorType::AUTO && sampleBusy() ? "PROBING (8 sec warmup)" : distanceSensorTypeName(activeType))
                        : "NOT DETECTED (will retry)");
        sendTextReply(mp.from, mp.channel, reply);
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "READ") == 0) {
        if (replyRolling(mp.from, mp.channel))
            return ProcessMessage::CONTINUE;
        if (!scheduleSample(SampleJob::READ, mp.from, mp.channel))
            sendTextReply(mp.from, mp.channel, "WATER BUSY: sensor unavailable or measurement in progress");
        return ProcessMessage::CONTINUE;
    }
    if (strcmp(command, "RAW") == 0) {
        if (!scheduleSample(SampleJob::RAW, mp.from, mp.channel))
            sendTextReply(mp.from, mp.channel, "WATER BUSY: sensor unavailable or measurement in progress");
        return ProcessMessage::CONTINUE;
    }
    if (strcmp(command, "VERIFY") == 0) {
        if (!scheduleSample(SampleJob::VERIFY, mp.from, mp.channel))
            sendTextReply(mp.from, mp.channel, "WATER BUSY: sensor unavailable or measurement in progress");
        return ProcessMessage::CONTINUE;
    }

    if (strncmp(command, "INTERVAL ", 9) == 0) {
        uint32_t seconds = 0;
        if (!parseIntervalSeconds(command + 9, seconds)) {
            sendTextReply(mp.from, mp.channel, "INTERVAL examples: 15MIN, 1HR, 6H (allowed 5 sec to 24 hr)");
        } else {
            const uint32_t previous = cfg.reportIntervalSec;
            cfg.reportIntervalSec = seconds;
            if (!saveConfig()) {
                cfg.reportIntervalSec = previous;
                sendTextReply(mp.from, mp.channel, "INTERVAL failed: persistent save verification failed");
            } else {
                if(qcConfig.mode==WaterQC::INSTANT){qc.dm.clear();lastSampleMs=lastReportMs=millis();}
                char reply[100] = {};
                snprintf(reply, sizeof(reply), "INTERVAL saved:%lu sec", static_cast<unsigned long>(seconds));
                sendTextReply(mp.from, mp.channel, reply);
            }
        }
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "CAL STATUS") == 0) {
        replyCalibration(mp.from, mp.channel);
        return ProcessMessage::CONTINUE;
    }

    if (strncmp(command, "CAL STAGE ", 10) == 0) {
        int32_t mm = 0;
        if (!parseDistanceMm(command + 10, mm))
            sendTextReply(mp.from, mp.channel, "Use WATER CAL STAGE 1.42FT or WATER CAL STAGE 43CM");
        else
            calibrateStage(mm, mp.from, mp.channel);
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "CAL LOCK") == 0) {
        if ((cfg.flags & FLAG_CALIBRATED) == 0) {
            sendTextReply(mp.from, mp.channel, "CAL LOCK failed: no calibration exists");
        } else {
            const uint8_t previous = cfg.flags;
            cfg.flags |= FLAG_CAL_LOCKED;
            if (!saveConfig()) {
                cfg.flags = previous;
                sendTextReply(mp.from, mp.channel, "CAL LOCK failed: persistent save verification failed");
            } else {
                sendTextReply(mp.from, mp.channel, "CAL LOCKED");
            }
        }
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "CAL UNLOCK CONFIRM") == 0) {
        const uint8_t previous = cfg.flags;
        cfg.flags &= static_cast<uint8_t>(~FLAG_CAL_LOCKED);
        if (!saveConfig()) {
            cfg.flags = previous;
            sendTextReply(mp.from, mp.channel, "CAL UNLOCK failed: persistent save verification failed");
        } else {
            sendTextReply(mp.from, mp.channel,
                          "CAL UNLOCKED. Existing calibration remains active until "
                          "replaced/reset.");
        }
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "CAL UNLOCK") == 0) {
        sendTextReply(mp.from, mp.channel, "Safety check: send CAL UNLOCK CONFIRM");
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "CAL RESET CONFIRM") == 0) {
        const PersistentConfig previous = cfg;
        cfg.flags &= static_cast<uint8_t>(~(FLAG_CALIBRATED | FLAG_CAL_LOCKED));
        cfg.stageReferenceMm = 0;
        cfg.calibrationRawMm = 0;
        cfg.calibrationStageMm = 0;
        cfg.calibrationUnix = 0;
        latestStageValid = false;
        if (!saveConfig()) {
            cfg = previous;
            sendTextReply(mp.from, mp.channel, "CAL RESET failed: persistent save verification failed");
        } else {
            qc.dm.clear();
            sendTextReply(mp.from, mp.channel,
                          "CAL RESET complete. Sensor/interval preserved; "
                          "calibration cleared.");
        }
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "CAL RESET") == 0) {
        sendTextReply(mp.from, mp.channel, "Safety check: send CAL RESET CONFIRM");
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "RESET WATER CONFIRM") == 0) {
        if (sampleBusy()) {
            sendTextReply(mp.from, mp.channel, "WATER BUSY: retry reset after measurement");
            return ProcessMessage::CONTINUE;
        }
        const PersistentConfig previous = cfg;
        const uint32_t previousSequence = cfg.sequence;
        setDefaults();
        cfg.sequence = previousSequence;
        if (!saveConfig()) {
            cfg = previous;
            sendTextReply(mp.from, mp.channel, "RESET WATER failed: persistent save verification failed");
        } else {
            configureSensor(static_cast<DistanceSensorType>(cfg.sensorType), false);
            latestStageValid = false;
            qc.reset();lastSampleMs=lastReportMs=millis();
            sendTextReply(mp.from, mp.channel,
                          "WATER RESET complete: sensor build default, 1HR, uncalibrated. "
                          "Meshtastic identity/channels/keys untouched.");
        }
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "RESET WATER") == 0) {
        sendTextReply(mp.from, mp.channel, "Safety check: send RESET WATER CONFIRM");
        return ProcessMessage::CONTINUE;
    }

    if (strcmp(command, "TELEMETRY NOW") == 0) {
        if (!scheduleSample(SampleJob::TELEMETRY_NOW, mp.from, mp.channel))
            sendTextReply(mp.from, mp.channel, "WATER BUSY: sensor unavailable or measurement in progress");
        return ProcessMessage::CONTINUE;
    }

    if (strncmp(command, "MODE", 4) == 0) {
        sendTextReply(mp.from, mp.channel,
                      "This firmware is WATER-ONLY. WATER mode is permanent; no "
                      "MODE command is needed.");
        return ProcessMessage::CONTINUE;
    }

    return ProcessMessage::CONTINUE;
}


namespace {
struct QCRecord{uint32_t magic,sequence;WaterQC::Settings settings;uint32_t crc;};
constexpr uint32_t QC_MAGIC=0x31514457;
const char*const qcPaths[]={"/prefs/water_qc_a.bin","/prefs/water_qc_b.bin"};
uint32_t qcCrc(const QCRecord&r){uint32_t crc=0xffffffffUL;auto b=reinterpret_cast<const uint8_t*>(&r);for(size_t i=0;i<offsetof(QCRecord,crc);i++){crc^=b[i];for(unsigned j=0;j<8;j++)crc=(crc>>1)^(0xedb88320UL&(0U-(crc&1U)));}return ~crc;}
bool readQC(int slot,QCRecord&r){concurrency::LockGuard g(spiLock);File f=FSCom.open(qcPaths[slot],FILE_O_READ);if(!f)return false;bool ok=f.size()==sizeof(r)&&f.read(reinterpret_cast<uint8_t*>(&r),sizeof(r))==sizeof(r);f.close();return ok&&r.magic==QC_MAGIC&&r.crc==qcCrc(r)&&WaterQC::valid(r.settings);}
const char* modeText(uint32_t m){const char*n[]={"INSTANT","MEDIAN15","MEDIAN30","MEDIAN60","ADAPTIVE"};return m<=4?n[m]:"UNKNOWN";}
const char* stateText(uint8_t s){const char*n[]={"NORMAL","WATCH","FLOOD","RECOVERY"};return s<=3?n[s]:"UNKNOWN";}
}
bool DistanceSensorModule::loadQC(){QCRecord a{},b{};bool av=readQC(0,a),bv=readQC(1,b);if(av||bv){qcSlot=av&&(!bv||sequenceNewer(a.sequence,b.sequence))?0:1;const auto&r=qcSlot==0?a:b;qcConfig=r.settings;qcSequence=r.sequence;}qcReady=true;return av||bv;}
bool DistanceSensorModule::saveQC(){QCRecord r{};r.magic=QC_MAGIC;r.sequence=qcSequence+1;r.settings=qcConfig;r.crc=qcCrc(r);int slot=qcSlot==0?1:0;size_t written=0;{concurrency::LockGuard g(spiLock);File f=FSCom.open(qcPaths[slot],FILE_O_WRITE);if(!f)return false;if(!f.seek(0)||!f.truncate()){f.close();return false;}written=f.write(reinterpret_cast<const uint8_t*>(&r),sizeof(r));f.flush();f.close();}QCRecord check{};if(written!=sizeof(r)||!readQC(slot,check)||check.sequence!=r.sequence)return false;qcSlot=slot;qcSequence=r.sequence;return true;}
bool DistanceSensorModule::qcCommand(const char*c,uint32_t to,uint8_t ch){
 if(strncmp(c,"MODE",4)&&strncmp(c,"ADAPT ",6)&&strncmp(c,"FLOOD ",6)&&strncmp(c,"QC ",3)&&strncmp(c,"RECOVERY ",9)&&strncmp(c,"BUFFER ",7)&&strncmp(c,"AGG ",4))return false;
 concurrency::LockGuard guard(&sampleLock);
 if(!qcReady){sendTextReply(to,ch,"Starting; retry shortly");return true;}
 char b[220]={};
 if(!strcmp(c,"MODE")||!strcmp(c,"ADAPT STATUS")||!strcmp(c,"FLOOD STATUS")){
 snprintf(b,sizeof(b),"MODE %s %s %s\nNormal %lu/%lus Flood %lu/%lus\nRecovery %lu/%lus Hold %lus\nRise %lumm Sustained %lumm",modeText(qcConfig.mode),stateText(qc.state),qcConfig.force?"FORCED":"AUTO",(unsigned long)qcConfig.sample,(unsigned long)qcConfig.report,(unsigned long)qcConfig.floodSample,(unsigned long)qcConfig.floodReport,(unsigned long)qcConfig.recoverySample,(unsigned long)qcConfig.recoveryReport,(unsigned long)qcConfig.hold,(unsigned long)qcConfig.rise,(unsigned long)qcConfig.sustained);sendTextReply(to,ch,b);return true;}
 if(!strcmp(c,"QC STATUS")){snprintf(b,sizeof(b),"QC spread:%lumm MAD:%lumm limits:%lu/%lu\nPass:%lu Reject:%lu Retry:%lu\nSamples:%u Jump:%lumm",(unsigned long)latestSampleSpreadMm,(unsigned long)qcMad,(unsigned long)qcConfig.spread,(unsigned long)qcConfig.mad,(unsigned long)qcPasses,(unsigned long)qcRejects,(unsigned long)qcRetries,targetSamples(),(unsigned long)qcConfig.jump);sendTextReply(to,ch,b);return true;}
 if(!strcmp(c,"BUFFER STATUS")){snprintf(b,sizeof(b),"BUFFER %u valid %u missed\nMedian:%lumm Mean:%lumm\nEvent peak distance:%lumm UTC:%lu\nExtended:%s",qc.count,qc.missed,(unsigned long)qc.aggregate(false),(unsigned long)qc.aggregate(true),(unsigned long)(qc.event?qc.peak:0),(unsigned long)(qc.event?qc.peakUtc:0),qcConfig.extended?"ON":"OFF");sendTextReply(to,ch,b);return true;}
 if(!strcmp(c,"ADAPT HELP")){sendTextReply(to,ch,"MODE INSTANT/MEDIAN15/MEDIAN30/MEDIAN60/ADAPTIVE | ADAPT SAMPLE/REPORT 15MIN | FLOOD SAMPLE/REPORT 5MIN | RECOVERY SAMPLE/REPORT/HOLD 30MIN");sendTextReply(to,ch,"QC SPREAD/MAD/JUMP 50MM | FLOOD TRIGGER/SUSTAINED/HIGH/CLEAR/QUIET | FLOOD ON/AUTO | AGG MEAN/MEDIAN | ADAPT EXTENDED ON/OFF | ADAPT DEFAULTS");return true;}
 if(sampleJob!=SampleJob::NONE){sendTextReply(to,ch,"WATER BUSY: retry after sampling");return true;}
 auto old=qcConfig;bool found=true,reset=false;uint32_t sec=0;int32_t mm=0;
 if(!strncmp(c,"MODE ",5)){found=false;for(uint32_t i=0;i<=4;i++)if(!strcmp(c+5,modeText(i))){qcConfig.mode=i;found=true;}qcConfig.force=0;reset=true;}
 else if(!strcmp(c,"ADAPT DEFAULTS")){qcConfig=WaterQC::Settings{};qcConfig.mode=old.mode;reset=true;}
 else if(!strcmp(c,"AGG MEAN"))qcConfig.mean=1;
 else if(!strcmp(c,"AGG MEDIAN"))qcConfig.mean=0;
 else if(!strcmp(c,"ADAPT EXTENDED ON"))qcConfig.extended=1;
 else if(!strcmp(c,"ADAPT EXTENDED OFF"))qcConfig.extended=0;
 else if(!strcmp(c,"FLOOD ON")){qcConfig.mode=WaterQC::ADAPTIVE;qcConfig.force=1;}
 else if(!strcmp(c,"FLOOD AUTO"))qcConfig.force=0;
 else{
  struct Field{const char*name;uint32_t WaterQC::Settings::*member;};
  const Field times[]={{"ADAPT SAMPLE ",&WaterQC::Settings::sample},{"ADAPT REPORT ",&WaterQC::Settings::report},{"FLOOD SAMPLE ",&WaterQC::Settings::floodSample},{"FLOOD REPORT ",&WaterQC::Settings::floodReport},{"RECOVERY SAMPLE ",&WaterQC::Settings::recoverySample},{"RECOVERY REPORT ",&WaterQC::Settings::recoveryReport},{"RECOVERY HOLD ",&WaterQC::Settings::hold}};
  const Field limits[]={{"QC SPREAD ",&WaterQC::Settings::spread},{"QC MAD ",&WaterQC::Settings::mad},{"QC JUMP ",&WaterQC::Settings::jump},{"FLOOD TRIGGER ",&WaterQC::Settings::rise},{"FLOOD SUSTAINED ",&WaterQC::Settings::sustained},{"FLOOD QUIET ",&WaterQC::Settings::quiet}};
  found=false;
  for(const auto&f:times)if(!strncmp(c,f.name,strlen(f.name))){found=parseIntervalSeconds(c+strlen(f.name),sec);if(found)qcConfig.*(f.member)=sec;break;}
  for(const auto&f:limits)if(!strncmp(c,f.name,strlen(f.name))){found=parseDistanceMm(c+strlen(f.name),mm)&&mm>=0;if(found)qcConfig.*(f.member)=uint32_t(mm);break;}
  if(!strncmp(c,"FLOOD HIGH ",11)){found=!strcmp(c+11,"OFF")||parseDistanceMm(c+11,mm);if(found)qcConfig.high=!strcmp(c+11,"OFF")?INT32_MAX:mm;}
  if(!strncmp(c,"FLOOD CLEAR ",12)){found=!strcmp(c+12,"AUTO")||parseDistanceMm(c+12,mm);if(found)qcConfig.clear=!strcmp(c+12,"AUTO")?INT32_MIN:mm;}
 }
 if(!found||!WaterQC::valid(qcConfig)){qcConfig=old;sendTextReply(to,ch,"Invalid setting: sample >=60s; report exact multiple of sample <=3h; ADAPT HELP");return true;}
 if(!saveQC()){qcConfig=old;sendTextReply(to,ch,"Save failed; unchanged");return true;}
 if(strcmp(c,"AGG MEAN")&&strcmp(c,"AGG MEDIAN")&&strcmp(c,"ADAPT EXTENDED ON")&&strcmp(c,"ADAPT EXTENDED OFF"))qc.dm.clear();
 if(reset){qc.reset();lastSampleMs=lastReportMs=millis();}
 if(qcConfig.force)lastSampleMs=millis()-qc.sample(qcConfig,cfg.reportIntervalSec)*1000UL;
 sendTextReply(to,ch,"Setting saved; calibration unchanged. ADAPT STATUS");return true;
}
void DistanceSensorModule::completeQC(bool ok,uint32_t now){
 if(qcConfig.mode==WaterQC::INSTANT){
  if(ok){qc.baseline=true;qc.last=latestReading.distanceMm;qc.lastMs=now;qc.dm.add({now,getValidTime(RTCQualityDevice),latestReading.distanceMm,uint16_t(latestSampleSpreadMm),uint16_t(qcMad)});}
  else qc.dm.blocked=true;
  sendDistanceTelemetry();lastReportMs=now;return;
 }
 bool changed=false;
 if(ok){WaterQC::Point p{now,getValidTime(RTCQualityDevice),latestReading.distanceMm,uint16_t(std::min<uint32_t>(latestSampleSpreadMm,65535)),uint16_t(std::min<uint32_t>(qcMad,65535))};changed=qc.accept(qcConfig,p,latestStageValid,latestStageMm);if(changed)qc.dm.clear();qc.dm.add(p);}
 else {qc.dm.blocked=true;changed=qc.fail(qcConfig,qcSuspect||qc.state==WaterQC::FLOOD||qc.state==WaterQC::WATCH);if(changed){qc.dm.clear();qc.dm.blocked=true;}}
 if(changed||(!ok&&qc.uncertain)||WaterQC::elapsedDue(now,lastReportMs,qc.report(qcConfig,cfg.reportIntervalSec)*1000UL))reportQC(now,changed||!ok);
}
bool DistanceSensorModule::reportQC(uint32_t now,bool immediate){
 // A cleared window is not a failed measurement. A real failed burst
 // increments missed, including WATCH/FLOOD uncertainty, and still reports.
 if(qc.count==0&&qc.missed==0)return false;
 auto saved=latestReading;auto stage=latestStageMm;auto validStage=latestStageValid;
 uint32_t expected=qc.report(qcConfig,cfg.reportIntervalSec)/qc.sample(qcConfig,cfg.reportIntervalSec);
 if(qc.count&&!qc.uncertain&&(immediate||qc.count*2U>=expected)){
  latestReading.status=DistanceReadStatus::OK;latestReading.distanceMm=(qc.state==WaterQC::NORMAL&&!immediate)?qc.aggregate(qcConfig.mean!=0):qc.p[qc.count-1].distance;
  latestStageValid=(cfg.flags&FLAG_CALIBRATED)!=0;latestStageMm=cfg.stageReferenceMm-static_cast<int32_t>(latestReading.distanceMm);
 }else{latestReading.status=DistanceReadStatus::TIMEOUT;latestStageValid=false;}
 bool sent=sendDistanceTelemetry();latestReading=saved;latestStageMm=stage;latestStageValid=validStage;
 if(sent){if(qcConfig.extended)sendQCDetails();qc.clearWindow();lastReportMs=now;}
 else lastReportMs=now-qc.report(qcConfig,cfg.reportIntervalSec)*1000UL+5000UL;
 return sent;
}
bool DistanceSensorModule::sendQCDetails(){
 uint16_t off=0;do{
 auto*p=allocDataPacket();if(!p)return false;auto*b=p->decoded.payload.bytes;
 uint8_t n=uint8_t(std::min<uint16_t>(12,qc.count-off));
 b[0]='D';b[1]='Q';b[2]=1;b[3]=uint8_t(qc.state);b[4]=n;b[5]=qc.uncertain?1:0;
 putLE16(b+6,telemetrySequence);putLE16(b+8,qc.missed);putLE16(b+10,off);putLE16(b+12,qc.count);putLE16(b+14,qc.event?uint16_t(std::min<uint32_t>(qc.peak,65535)):65535);putLE32(b+16,qc.event?qc.peakUtc:0);
 for(uint8_t i=0;i<n;i++){const auto&v=qc.p[off+i];auto*d=b+20+i*11;putLE32(d,v.utc);putLE16(d+4,uint16_t(v.distance));putLE16(d+6,v.spread);putLE16(d+8,v.mad);d[10]=v.spread>20?1:0;}
 p->decoded.payload.size=20+n*11;p->decoded.portnum=meshtastic_PortNum_PRIVATE_APP;p->decoded.want_response=false;p->to=waterHubDestination();p->want_ack=p->to!=NODENUM_BROADCAST;p->channel=0;p->priority=meshtastic_MeshPacket_Priority_RELIABLE;service->sendToMesh(p,RX_SRC_LOCAL,true);off+=n;
 }while(off<qc.count);return true;
}

int32_t DistanceSensorModule::runOnce()
{
    uint32_t now = millis();

    if (!moduleInitialized && now < BOOT_SETTLE_MS)
        return 1000;

    if (!moduleInitialized) {
        setDefaults();
        loadConfig();
        loadControl();
        if (waterEnabled)
            configureSensor(static_cast<DistanceSensorType>(cfg.sensorType), false);
        loadQC();
        now = millis(); // initialization can advance the clock
        const uint32_t intervalMs = cfg.reportIntervalSec * 1000UL;
        lastSampleMs=qcConfig.mode==WaterQC::INSTANT?now-qc.sample(qcConfig,cfg.reportIntervalSec)*1000UL:now;
        lastReportMs = qcConfig.mode==WaterQC::INSTANT?now-intervalMs:now; // start fresh composite window
        moduleInitialized = true;
#if defined(RAK_4631)
        // AUTO detection may already own the sensor rail; never switch it off
        // while its asynchronous eight-second warm-up is underway.
        if (!sampleBusy())
            setDistanceSensorPower(false);
        LOG_INFO("WaterDistance: V7 streaming sensors use IO1 Pololu; "
                 "DYP-A08 controlled uses direct 3.3V and UART trigger");
#endif
        LOG_INFO("WaterDistance: ready platform=%s sensor=%s interval=%lus "
                 "calibrated=%s locked=%s",
                 platformName(), distanceSensorTypeName(static_cast<DistanceSensorType>(cfg.sensorType)),
                 static_cast<unsigned long>(cfg.reportIntervalSec), (cfg.flags & FLAG_CALIBRATED) ? "YES" : "NO",
                 (cfg.flags & FLAG_CAL_LOCKED) ? "YES" : "NO");
    }

    if (!waterEnabled)
        return 30000;

    now = millis();
    if (activeDriver == nullptr && WaterQC::elapsedDue(now,lastSensorAttemptMs,SENSOR_RETRY_MS))
        configureSensor(static_cast<DistanceSensorType>(cfg.sensorType), false);

    // Only the power warm-up is asynchronous; the sensor parser retains its
    // existing bounded UART/I2C timeouts. One scheduled job owns the power rail.
    now = millis();
    serviceSample(now);
    if (reinitializeSensorPending && !sampleBusy()) {
        reinitializeSensorPending = false;
        configureSensor(static_cast<DistanceSensorType>(cfg.sensorType), false);
    }

    // serviceSample() can complete QC, transmit and clear a window, setting
    // lastReportMs to a clock value newer than the entry snapshot. Never
    // use that stale snapshot for a second report or sample deadline.
    now = millis();
    const uint32_t intervalMs=qc.sample(qcConfig,cfg.reportIntervalSec)*1000UL;
    if(!sampleBusy()&&WaterQC::elapsedDue(now,lastSampleMs,intervalMs)){
        if(scheduleSample(SampleJob::SCHEDULED))lastSampleMs=now;
        else {lastSampleMs=now;latestReading.status=DistanceReadStatus::NO_SENSOR;latestStageValid=false;completeQC(false,millis());}
    }
    now = millis();
    if(qcConfig.mode!=WaterQC::INSTANT&&!sampleBusy()&&
       WaterQC::elapsedDue(now,lastReportMs,qc.report(qcConfig,cfg.reportIntervalSec)*1000UL))
        reportQC(now,false);

    return sampleBusy() ? 100 : 1000;
}

#endif
