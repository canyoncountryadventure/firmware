#include "PowerFSM.h"
#include "PowerMon.h"
#include "configuration.h"
#include "esp_task_wdt.h"
#include "main.h"
#if defined(HELTEC_V4) && HAS_WIFI
#include "mesh/RadioLibInterface.h"
#include "modules/CcaCloudRemote.h"
#include "modules/CcaGatewaySupervisor.h"
#include "modules/CcaNetworkRecovery.h"
#include "modules/CcaTlsMemory.h"
#include "modules/CcaTlsAllocator.h"
#include "modules/HoboHttpGatewayModule.h"
#include <WiFi.h>
#include <esp_heap_caps.h>
#endif

#if !defined(CONFIG_IDF_TARGET_ESP32S2) && !MESHTASTIC_EXCLUDE_BLUETOOTH
#include "nimble/NimbleBluetooth.h"
#endif

#include <MeshtasticOTA.h>

#if HAS_WIFI
#include "mesh/wifi/WiFiAPClient.h"
#endif

#include "esp_attr.h"
#include "esp_mac.h"
#include "esp_system.h"
#include "freertosinc.h"
#include "meshUtils.h"
#include "sleep.h"
#include "soc/rtc.h"
#include "target_specific.h"
#include <Preferences.h>
#include <cstring>
#include <driver/rtc_io.h>
#include <nvs.h>
#include <nvs_flash.h>


#if defined(HELTEC_V4) && HAS_WIFI && HOBO_HTTP_GATEWAY_ENABLED
namespace {
constexpr uint32_t CCA_V7_RECOVERY_MAGIC = 0x43435737UL; // CCW7
struct CcaV7RecoveryRetained {
    uint32_t magic;
    uint32_t consecutiveRecoveryBoots;
    uint32_t lastRecoveryReason;
};
RTC_NOINIT_ATTR CcaV7RecoveryRetained ccaV7RecoveryRetained;
CcaGatewaySupervisor ccaV7Supervisor;
CcaNetworkRecovery ccaNetworkRecovery;
struct CcaNetRetained {
    uint32_t magic;
    uint32_t outageBoots;
    char firstIncident[157];
    char incident[157];
};
RTC_NOINIT_ATTR CcaNetRetained ccaNetRetained;
constexpr uint32_t CCA_NET_MAGIC = 0x434E5232UL;
uint32_t ccaV7LastCheckMs = 0;
bool ccaV7RebootPending = false;
uint32_t ccaV7BlockedReason = 0;
uint32_t ccaV13NetRepairs = 0;
uint32_t ccaV13LastNetReason = 0;
int32_t ccaV13LastNetHttpStatus = 0;
uint32_t ccaV13LastNetQueueDepth = 0;
}
String ccaHeltecGatewaySupervisorJson()
{
    const uint32_t now = millis();
    String result = "{\"rx_age_seconds\":" + String(ccaV7Supervisor.rxAgeMs(now) / 1000UL);
    result += ",\"radio_activity_age_seconds\":" + String(ccaV7Supervisor.rfAgeMs(now) / 1000UL);
    result += ",\"worker_age_seconds\":" + String(ccaV7Supervisor.moduleAgeMs(now) / 1000UL);
    result += ",\"soft_radio_recovery_attempted\":";
    result += ccaV7Supervisor.softRecoveryAttempted() ? "true" : "false";
    result += ",\"recovery_reboots_since_healthy\":" + String(ccaV7RecoveryRetained.consecutiveRecoveryBoots);
    result += ",\"last_recovery_reason\":" + String(ccaV7RecoveryRetained.lastRecoveryReason);
    result += ",\"recovery_blocked_reason\":" + String(ccaV7BlockedReason);
    result += ",\"network_repair_count\":" + String(ccaV13NetRepairs);
    result += ",\"last_network_repair_reason\":" + String(ccaV13LastNetReason);
    result += ",\"last_network_http_status\":" + String(ccaV13LastNetHttpStatus);
    result += ",\"last_network_queue_depth\":" + String(ccaV13LastNetQueueDepth);
    result += ",\"network_outage_reboots\":" + String(ccaNetRetained.outageBoots);
    result += ",\"cloud_config_age_seconds\":" + String(ccaNetworkRecovery.cloudAge(now) / 1000UL);
    result += ",\"internal_heap\":" + CcaTlsMemory::currentHeapJson();
    const uint32_t okAge = ccaV7Supervisor.acceptedAgeMs(now);
    result += ",\"last_accepted_upload_age_seconds\":";
    result += okAge == UINT32_MAX ? "null" : String(okAge / 1000UL);
    result += "}";
    return result;
}
// Keep this brief; the Cloudflare Worker persists note text up to 300 chars.
// The full per-packet supervisor record still goes to Vercel/Neon.
String ccaHeltecGatewaySupervisorHealthNote()
{
    const uint32_t now = millis();
    const uint32_t age = ccaV7Supervisor.acceptedAgeMs(now);
    String s = "v13_net_repair=" + String(ccaV13NetRepairs) +
               ",net_reason=" + String(ccaV13LastNetReason) +
               ",net_http=" + String(ccaV13LastNetHttpStatus) +
               ",net_queue=" + String(ccaV13LastNetQueueDepth) +
               ",upload_age_s=";
    s += age == UINT32_MAX ? "none" : String(age / 1000UL);
    s += ",net_boots=" + String(ccaNetRetained.outageBoots) + ",cfg_age_s=" + String(ccaNetworkRecovery.cloudAge(now) / 1000UL);
    s += ",tls_psram=" + String(CcaTlsAllocator::active() ? 1 : 0) + ",tls_ps_allocs=" + String(CcaTlsAllocator::externalAllocations()) + ",tls_int_fallback=" + String(CcaTlsAllocator::internalFallbacks()) + ",tls_alloc_fail=" + String(CcaTlsAllocator::allocationFailures());
    return s;
}
#endif

#if defined(HELTEC_V4)
namespace
{
constexpr uint32_t HELTEC_FIELD_DIAG_MAGIC = 0x48445634UL; // "HDV4"

struct HeltecFieldDiagRetained {
    uint32_t magic;
    uint32_t boots;
    uint32_t lastAliveMs;
    uint32_t previousUptimeMs;
    uint32_t lastResetReason;
    uint32_t eventBoot;
    uint32_t eventUptimeMs;
    uint32_t error;
    uint8_t subsystem;
    uint8_t operation;
    uint16_t reserved;
};

RTC_NOINIT_ATTR HeltecFieldDiagRetained heltecFieldDiag;

const char *heltecResetReasonName(uint32_t raw)
{
    switch (static_cast<esp_reset_reason_t>(raw)) {
    case ESP_RST_POWERON:
        return "POWERON";
    case ESP_RST_EXT:
        return "EXTERNAL";
    case ESP_RST_SW:
        return "SOFTWARE";
    case ESP_RST_PANIC:
        return "PANIC";
    case ESP_RST_INT_WDT:
        return "INT_WDT";
    case ESP_RST_TASK_WDT:
        return "TASK_WDT";
    case ESP_RST_WDT:
        return "WDT";
    case ESP_RST_DEEPSLEEP:
        return "DEEPSLEEP";
    case ESP_RST_BROWNOUT:
        return "BROWNOUT";
    default:
        return "UNKNOWN";
    }
}

bool heltecResetIsAbnormal(uint32_t raw)
{
    switch (static_cast<esp_reset_reason_t>(raw)) {
    case ESP_RST_PANIC:
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:
    case ESP_RST_BROWNOUT:
        return true;
    default:
        return false;
    }
}

const char *heltecEventName(uint8_t subsystem, uint8_t operation)
{
    if (subsystem == 2 && operation == 3)
        return "HOBO_RECOVERY";
    if (subsystem == 2 && operation == 4)
        return "HOBO_GATT_STALL";
    if (subsystem == 3 && operation == 3)
        return "RADIO_RECOVERY";
    if (subsystem == 5 && operation == 1)
        return "12H_REBOOT";
    if (subsystem == 5 && operation == 2)
        return "DM_REBOOT";
    if (subsystem == 6 && operation == 5)
        return "GATEWAY_UPLOAD_STALL";
    if (subsystem == 6 && operation == 6)
        return "GATEWAY_WIFI_STALL";
    if (subsystem == 6 && operation == 7)
        return "NETWORK_OUTAGE";
    if (subsystem == 6)
        return "GATEWAY_RECOVERY";
    if (subsystem == 7 && operation == 1)
        return "CLOUD_CONFIG_TLS";
    if (subsystem == 7 && operation == 2)
        return "CLOUD_HEALTH_TLS";
    if (subsystem == 7 && operation == 3)
        return "SENSOR_UPLOAD_TLS";
    if (subsystem == 7 && operation == 4)
        return "VERCEL_PROBE_TLS";
    if (subsystem == 0)
        return "NONE";
    return "OTHER";
}

void heltecFieldDiagBoot(uint32_t rebootCounter)
{
    const bool retainedValid = heltecFieldDiag.magic == HELTEC_FIELD_DIAG_MAGIC;
    const uint32_t previousBoot = retainedValid ? heltecFieldDiag.boots : 0;
    const uint32_t previousUptime = retainedValid ? heltecFieldDiag.lastAliveMs : 0;
    const uint8_t previousSubsystem = retainedValid ? heltecFieldDiag.subsystem : 0;
    const uint8_t previousOperation = retainedValid ? heltecFieldDiag.operation : 0;
    const uint32_t previousError = retainedValid ? heltecFieldDiag.error : 0;
    const uint32_t previousEventBoot = retainedValid ? heltecFieldDiag.eventBoot : 0;
    const uint32_t previousEventUptime = retainedValid ? heltecFieldDiag.eventUptimeMs : 0;
    const uint32_t resetReason = static_cast<uint32_t>(esp_reset_reason());

    Preferences diagPrefs;
    diagPrefs.begin("heltecdiag", false);

    // Persist only completed-boot snapshots. This is written once per boot,
    // not continuously, and survives a later battery disconnect.
    if (retainedValid && previousSubsystem != 0 && previousEventBoot == previousBoot) {
        diagPrefs.putUInt("evBoot", previousEventBoot);
        diagPrefs.putUInt("evUp", previousEventUptime);
        diagPrefs.putUInt("evSub", previousSubsystem);
        diagPrefs.putUInt("evOp", previousOperation);
        diagPrefs.putUInt("evErr", previousError);
    }
    if (heltecResetIsAbnormal(resetReason)) {
        diagPrefs.putUInt("abReset", resetReason);
        diagPrefs.putUInt("abUp", previousUptime);
        const bool eventFromFailedBoot =
            retainedValid && previousSubsystem != 0 && previousEventBoot == previousBoot;
        diagPrefs.putUInt("abSub", eventFromFailedBoot ? previousSubsystem : 0);
        diagPrefs.putUInt("abOp", eventFromFailedBoot ? previousOperation : 0);
        diagPrefs.putUInt("abErr", eventFromFailedBoot ? previousError : 0);
    }
    diagPrefs.end();

    if (!retainedValid)
        std::memset(&heltecFieldDiag, 0, sizeof(heltecFieldDiag));

    heltecFieldDiag.magic = HELTEC_FIELD_DIAG_MAGIC;
    heltecFieldDiag.boots = rebootCounter;
    heltecFieldDiag.previousUptimeMs = previousUptime;
    heltecFieldDiag.lastAliveMs = 0;
    heltecFieldDiag.lastResetReason = resetReason;

    LOG_WARN("Heltec V4 diag: boots=%lu reset=%s(%lu) prev=%lums event=%s err=%lu event_boot=%lu event_up=%lums",
             static_cast<unsigned long>(heltecFieldDiag.boots), heltecResetReasonName(resetReason),
             static_cast<unsigned long>(resetReason), static_cast<unsigned long>(previousUptime),
             heltecEventName(heltecFieldDiag.subsystem, heltecFieldDiag.operation),
             static_cast<unsigned long>(heltecFieldDiag.error), static_cast<unsigned long>(heltecFieldDiag.eventBoot),
             static_cast<unsigned long>(heltecFieldDiag.eventUptimeMs));
}
} // namespace

void esp32FieldDiagEvent(uint8_t subsystem, uint8_t operation, uint32_t error)
{
    if (heltecFieldDiag.magic != HELTEC_FIELD_DIAG_MAGIC)
        return;
    if (heltecFieldDiag.eventBoot == heltecFieldDiag.boots &&
        (heltecFieldDiag.subsystem == 5 || heltecFieldDiag.subsystem == 6))
        return; // Keep the first deliberate reboot reason until this boot ends.
    heltecFieldDiag.subsystem = subsystem;
    heltecFieldDiag.operation = operation;
    heltecFieldDiag.error = error;
    heltecFieldDiag.eventBoot = heltecFieldDiag.boots;
    heltecFieldDiag.eventUptimeMs = millis();
}

void esp32FieldDiagPrint()
{
    if (heltecFieldDiag.magic != HELTEC_FIELD_DIAG_MAGIC) {
        LOG_WARN("Heltec V4 diag unavailable");
        return;
    }
    LOG_WARN("Heltec V4 diag: boots=%lu reset=%s(%lu) prev=%lums alive=%lums event=%s err=%lu event_boot=%lu event_up=%lums",
             static_cast<unsigned long>(heltecFieldDiag.boots),
             heltecResetReasonName(heltecFieldDiag.lastResetReason),
             static_cast<unsigned long>(heltecFieldDiag.lastResetReason),
             static_cast<unsigned long>(heltecFieldDiag.previousUptimeMs),
             static_cast<unsigned long>(heltecFieldDiag.lastAliveMs),
             heltecEventName(heltecFieldDiag.subsystem, heltecFieldDiag.operation),
             static_cast<unsigned long>(heltecFieldDiag.error), static_cast<unsigned long>(heltecFieldDiag.eventBoot),
             static_cast<unsigned long>(heltecFieldDiag.eventUptimeMs));
}

void esp32FieldDiagClear()
{
    if (heltecFieldDiag.magic == HELTEC_FIELD_DIAG_MAGIC) {
        heltecFieldDiag.subsystem = 0;
        heltecFieldDiag.operation = 0;
        heltecFieldDiag.error = 0;
        heltecFieldDiag.eventBoot = 0;
        heltecFieldDiag.eventUptimeMs = 0;
    }

#if HAS_WIFI && HOBO_HTTP_GATEWAY_ENABLED
    ccaNetRetained.firstIncident[0] = 0;
    ccaNetRetained.incident[0] = 0;
#endif
    Preferences diagPrefs;
    diagPrefs.begin("heltecdiag", false);
    diagPrefs.clear();
    diagPrefs.end();
    LOG_WARN("Heltec V4 diagnostics cleared");
}

void esp32FieldDiagFormat(char *out, size_t outSize)
{
    if (!out || outSize == 0)
        return;
    out[0] = '\0';

    if (heltecFieldDiag.magic != HELTEC_FIELD_DIAG_MAGIC) {
        snprintf(out, outSize, "HELTEC V4 DIAG unavailable");
        return;
    }

    Preferences diagPrefs;
    diagPrefs.begin("heltecdiag", true);
    const uint32_t abnormalReset = diagPrefs.getUInt("abReset", 0);
    const uint32_t abnormalUptime = diagPrefs.getUInt("abUp", 0);
    const uint32_t savedEventBoot = diagPrefs.getUInt("evBoot", 0);
    const uint32_t savedEventUptime = diagPrefs.getUInt("evUp", 0);
    const uint8_t savedSubsystem = static_cast<uint8_t>(diagPrefs.getUInt("evSub", 0));
    const uint8_t savedOperation = static_cast<uint8_t>(diagPrefs.getUInt("evOp", 0));
    const uint32_t savedError = diagPrefs.getUInt("evErr", 0);
    diagPrefs.end();

    const bool hasPreviousEvent = savedSubsystem != 0 && savedEventBoot + 1U == heltecFieldDiag.boots;
    snprintf(out, outSize, "HELTEC V4 DIAG\nBoots:%lu Reset:%s(%lu)\nPrev uptime:%lus\nPrev event:%s err=%lu @%lus",
             static_cast<unsigned long>(heltecFieldDiag.boots), heltecResetReasonName(heltecFieldDiag.lastResetReason),
             static_cast<unsigned long>(heltecFieldDiag.lastResetReason),
             static_cast<unsigned long>(heltecFieldDiag.previousUptimeMs / 1000UL),
             hasPreviousEvent ? heltecEventName(savedSubsystem, savedOperation) : "unknown",
             static_cast<unsigned long>(hasPreviousEvent ? savedError : 0),
             static_cast<unsigned long>(hasPreviousEvent ? savedEventUptime / 1000UL : 0));
    size_t used = strlen(out);
    if (abnormalReset)
        snprintf(out + used, outSize - used, "\nLast abnormal:%s @%lus", heltecResetReasonName(abnormalReset),
                 static_cast<unsigned long>(abnormalUptime / 1000UL));
#if HAS_WIFI && HOBO_HTTP_GATEWAY_ENABLED
    if (ccaNetRetained.magic == CCA_NET_MAGIC && ccaNetRetained.incident[0]) {
        used = strlen(out);
        snprintf(out + used, outSize - used, "\nLast network repair:%s", ccaNetRetained.incident);
        if (strcmp(ccaNetRetained.incident, ccaNetRetained.firstIncident) != 0) {
            used = strlen(out);
            snprintf(out + used, outSize - used, "\nFirst repair:%s", ccaNetRetained.firstIncident);
        }
    }
#endif
}
#endif // HELTEC_V4

// Weak empty variant shutdown prep function.
// May be redefined by variant files.
void variant_shutdown() __attribute__((weak));
void variant_shutdown() {}

#if !defined(CONFIG_IDF_TARGET_ESP32S2) && !MESHTASTIC_EXCLUDE_BLUETOOTH
void setBluetoothEnable(bool enable)
{
#if defined(USE_WS5500) || defined(USE_CH390D)
    if ((config.bluetooth.enabled == true) && (config.network.wifi_enabled == false))
#elif HAS_WIFI
#if defined(HELTEC_V4)
    // Direct HOBO collection is gateway infrastructure, not optional phone BLE.
    // Preserve user Bluetooth configuration in NVS, but start the shared stack
    // for the local logger even when the phone Bluetooth toggle was disabled
    // during previous Wi-Fi-only gateway operation.
    if (enable)
#else
    if (!isWifiAvailable() && config.bluetooth.enabled == true)
#endif
#else
    if (config.bluetooth.enabled == true)
#endif
    {
        if (!nimbleBluetooth) {
            nimbleBluetooth = new NimbleBluetooth();
        }
        if (enable && !nimbleBluetooth->isActive()) {
            powerMon->setState(meshtastic_PowerMon_State_BT_On);
            nimbleBluetooth->setup();
        }
        // For ESP32, no way to recover from bluetooth shutdown without reboot
        // BLE advertising automatically stops when MCU enters light-sleep(?)
        // For deep-sleep, shutdown hardware with nimbleBluetooth->deinit(). Requires reboot to reverse
    }
}
#else
void setBluetoothEnable(bool enable) {}
void updateBatteryLevel(uint8_t level) {}
#endif

void getMacAddr(uint8_t *dmac)
{
#if defined(CONFIG_IDF_TARGET_ESP32C6) && defined(CONFIG_SOC_IEEE802154_SUPPORTED)
    auto res = esp_base_mac_addr_get(dmac);
    assert(res == ESP_OK);
#else
    auto res = esp_efuse_mac_get_default(dmac);
    assert(res == ESP_OK);
#endif
}

#if HAS_32768HZ
#define CALIBRATE_ONE(cali_clk) calibrate_one(cali_clk, #cali_clk)

static uint32_t calibrate_one(rtc_cal_sel_t cal_clk, const char *name)
{
    const uint32_t cal_count = 1000;
    // const float factor = (1 << 19) * 1000.0f; unused var?
    uint32_t cali_val;
    for (int i = 0; i < 5; ++i) {
        cali_val = rtc_clk_cal(cal_clk, cal_count);
    }
    return cali_val;
}

void enableSlowCLK()
{
    rtc_clk_32k_enable(true);

    CALIBRATE_ONE(RTC_CAL_RTC_MUX);
    uint32_t cal_32k = CALIBRATE_ONE(RTC_CAL_32K_XTAL);

    if (cal_32k == 0) {
        LOG_DEBUG("32k XTAL OSC has not started up");
    } else {
        rtc_clk_slow_freq_set(RTC_SLOW_FREQ_32K_XTAL);
        LOG_DEBUG("Switch RTC Source to 32.768kHz succeeded, using 32k XTAL");
        CALIBRATE_ONE(RTC_CAL_RTC_MUX);
        CALIBRATE_ONE(RTC_CAL_32K_XTAL);
    }
    CALIBRATE_ONE(RTC_CAL_RTC_MUX);
    CALIBRATE_ONE(RTC_CAL_32K_XTAL);
    if (rtc_clk_slow_freq_get() != RTC_SLOW_FREQ_32K_XTAL) {
        LOG_WARN("Failed to switch 32K XTAL RTC source to 32.768kHz !!! ");
        return;
    }
}
#endif

void esp32Setup()
{
    /* We explicitly don't want to do call randomSeed,
    // as that triggers the esp32 core to use a less secure pseudorandom function.
    uint32_t seed = esp_random();
    LOG_DEBUG("Set random seed %u", seed);
    randomSeed(seed);
    */

#ifdef ADC_V
    pinMode(ADC_V, INPUT);
#endif

    LOG_DEBUG("Total heap: %d", ESP.getHeapSize());
    LOG_DEBUG("Free heap: %d", ESP.getFreeHeap());
    LOG_DEBUG("Total PSRAM: %d", ESP.getPsramSize());
    LOG_DEBUG("Free PSRAM: %d", ESP.getFreePsram());

    nvs_stats_t nvs_stats;
    auto res = nvs_get_stats(NULL, &nvs_stats);
    assert(res == ESP_OK);
    LOG_DEBUG("NVS: UsedEntries %d, FreeEntries %d, AllEntries %d, NameSpaces %d", nvs_stats.used_entries, nvs_stats.free_entries,
              nvs_stats.total_entries, nvs_stats.namespace_count);

    LOG_DEBUG("Setup Preferences in Flash Storage");

    // Create object to store our persistent data
    Preferences preferences;
    preferences.begin("meshtastic", false);

    uint32_t rebootCounter = preferences.getUInt("rebootCounter", 0);
    rebootCounter++;
    preferences.putUInt("rebootCounter", rebootCounter);
    // store firmware version and hwrevision for access from OTA firmware
    String fwrev = preferences.getString("firmwareVersion", "");
    if (fwrev.compareTo(optstr(APP_VERSION)) != 0)
        preferences.putString("firmwareVersion", optstr(APP_VERSION));
    uint8_t hwven = preferences.getUInt("hwVendor", 0);
    if (hwven != HW_VENDOR)
        preferences.putUInt("hwVendor", HW_VENDOR);
    preferences.end();
#if defined(HELTEC_V4)
    heltecFieldDiagBoot(rebootCounter);
#if HAS_WIFI && HOBO_HTTP_GATEWAY_ENABLED
    CcaTlsAllocator::install(); // After PSRAM init, before gateway network clients start.
    CcaTlsMemory::beginBoot(rebootCounter);
    if (ccaNetRetained.magic != CCA_NET_MAGIC) {
        ccaNetRetained = {};
        ccaNetRetained.magic = CCA_NET_MAGIC;
    }
    if (ccaV7RecoveryRetained.magic != CCA_V7_RECOVERY_MAGIC) {
        ccaV7RecoveryRetained.magic = CCA_V7_RECOVERY_MAGIC;
        ccaV7RecoveryRetained.consecutiveRecoveryBoots = 0;
        ccaV7RecoveryRetained.lastRecoveryReason = 0;
    }
#endif
#endif
    LOG_DEBUG("Number of Device Reboots: %d", rebootCounter);
#if !MESHTASTIC_EXCLUDE_WIFI
    String version = MeshtasticOTA::getVersion();
    if (version.isEmpty()) {
        LOG_INFO("MeshtasticOTA firmware not available");
    } else {
        LOG_INFO("MeshtasticOTA firmware version %s", version.c_str());
    }
    MeshtasticOTA::initialize();
#endif

    // enableModemSleep();

// Since we are turning on watchdogs rather late in the release schedule, we really don't want to catch any
// false positives.  The wait-to-sleep timeout for shutting down radios is 30 secs, so pick 45 for now.
// #define APP_WATCHDOG_SECS 45
#define APP_WATCHDOG_SECS 90

#ifdef CONFIG_IDF_TARGET_ESP32C6
    esp_task_wdt_config_t *wdt_config = (esp_task_wdt_config_t *)malloc(sizeof(esp_task_wdt_config_t));
    wdt_config->timeout_ms = APP_WATCHDOG_SECS * 1000;
    wdt_config->trigger_panic = true;
    res = esp_task_wdt_init(wdt_config);
    assert(res == ESP_OK);
#else
    res = esp_task_wdt_init(APP_WATCHDOG_SECS, true);
    assert(res == ESP_OK);
#endif
    res = esp_task_wdt_add(NULL);
    assert(res == ESP_OK);

#if HAS_32768HZ
    enableSlowCLK();
#endif
}

/// loop code specific to ESP32 targets
void esp32Loop()
{
    esp_task_wdt_reset(); // service our app level watchdog
#if defined(HELTEC_V4) && HAS_WIFI && HOBO_HTTP_GATEWAY_ENABLED
    const uint32_t ccaNow = millis();
    if (!ccaV7RebootPending && (uint32_t)(ccaNow - ccaV7LastCheckMs) >= 5000UL) {
        ccaV7LastCheckMs = ccaNow;
        RadioLibInterface *radio = RadioLibInterface::instance;
        if (radio != nullptr && hoboHttpGatewayModule != nullptr) {
            CcaGatewaySnapshot snapshot;
            snapshot.rxGood = radio->rxGood;
            snapshot.txDoneIrq = radio->txDoneIrqCount;
            snapshot.gatewayCycles = hoboHttpGatewayModule->healthCycles();
            snapshot.httpAttempts = hoboHttpGatewayModule->healthHttpAttempts();
            snapshot.httpAccepted = hoboHttpGatewayModule->healthHttpAccepted();
            snapshot.dmRequests = hoboHttpGatewayModule->healthDmRequests();
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
            if(ccaCloudRemote&&CcaCloudRemote::fishlakeRegistry().count==0)snapshot.dmRequests=0;
#endif
            snapshot.queueUsed = hoboHttpGatewayModule->healthQueueUsed();
            snapshot.lastHttpStatus = hoboHttpGatewayModule->healthLastHttpStatus();
            snapshot.wifiConnected = heltecHasStationIp();
            const CcaGatewayRecovery action = ccaV7Supervisor.update(ccaNow, snapshot);
            if (action == CcaGatewayRecovery::SoftRecoverRx) {
                LOG_WARN("CCA V7: 90-minute RX silence; requesting guarded radio reinit");
                if (!radio->recoverRadioForHealth())
                    LOG_WARN("CCA V7: radio reinit deferred/failed; 3-hour backstop remains armed");
            } else if (action == CcaGatewayRecovery::UploadStalled ||
                       action == CcaGatewayRecovery::WifiStalled) {
                // Network failures are handled by the bounded liveness policy below.
            } else if (action != CcaGatewayRecovery::None) {
                const uint32_t reason = static_cast<uint32_t>(action);
                if (ccaV7RecoveryRetained.consecutiveRecoveryBoots < 2) {
                    ++ccaV7RecoveryRetained.consecutiveRecoveryBoots;
                    ccaV7RecoveryRetained.lastRecoveryReason = reason;
                    esp32FieldDiagEvent(6, static_cast<uint8_t>(reason), snapshot.rxGood);
                    LOG_ERROR("CCA V7: health reboot reason=%lu recovered_count=%lu",
                              static_cast<unsigned long>(reason),
                              static_cast<unsigned long>(ccaV7RecoveryRetained.consecutiveRecoveryBoots));
                    ccaV7RebootPending = true;
                    if (rebootAtMsec == 0)
                        rebootAtMsec = ccaNow + 5000UL;
                } else {
                    ccaV7BlockedReason = reason;
                }
            }
            if (ccaCloudRemote != nullptr && config.network.wifi_enabled && !ccaV7RebootPending && rebootAtMsec == 0) {
                const auto &http = CcaCloudRemote::networkEvidence();
                const auto net = ccaNetworkRecovery.update(ccaNow, snapshot.wifiConnected, http,
                                                           CcaCloudRemote::successfulConfigPolls(),
                                                           ccaNetRetained.outageBoots != 0);
                if (ccaNetworkRecovery.stable(ccaNow))
                    ccaNetRetained.outageBoots = 0;
                if (net != CcaNetworkRecovery::Action::None) {
                    const bool reboot = net == CcaNetworkRecovery::Action::Reboot;
                    const bool restartWifi = net == CcaNetworkRecovery::Action::RestartWifi;
                    const char *step = reboot ? "reboot" : restartWifi ? "driver" : "rejoin";
                    snprintf(ccaNetRetained.incident, sizeof(ccaNetRetained.incident),
                             "b%lu/%lus %s ip=%u disc=%u cfg=%d/%d hb=%d legacy=%d probe=%d/%d rssi=%d heap=%u block=%u",
                             static_cast<unsigned long>(heltecFieldDiag.boots), static_cast<unsigned long>(ccaNow / 1000UL),
                             step, unsigned(snapshot.wifiConnected), unsigned(getWifiDisconnectReason()), http.configStatus,
                             http.configTls, http.healthStatus, http.legacyStatus, http.probeStatus, http.probeTls, int(WiFi.RSSI()),
                             unsigned(ESP.getFreeHeap()),
                             unsigned(heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)));
                    if (net == CcaNetworkRecovery::Action::Reconnect)
                        memcpy(ccaNetRetained.firstIncident, ccaNetRetained.incident, sizeof(ccaNetRetained.incident));
                    LOG_WARN("CCA V13 network repair: %s", ccaNetRetained.incident);
                    ccaV13LastNetReason = snapshot.wifiConnected ? 7 : 6;
                    ccaV13LastNetHttpStatus = snapshot.lastHttpStatus;
                    ccaV13LastNetQueueDepth = snapshot.queueUsed;
                    if (reboot) {
                        ccaNetRetained.outageBoots = 1;
                        ccaV7RebootPending = true;
                        ccaV7RecoveryRetained.lastRecoveryReason = 7;
                        esp32FieldDiagEvent(6, 7, ccaNetworkRecovery.cloudAge(ccaNow));
                        rebootAtMsec = ccaNow + 5000UL;
                    } else {
                        ++ccaV13NetRepairs;
                        hoboHttpGatewayModule->noteWifiRecovery(ccaNow);
                        requestHeltecWifiReconnect(restartWifi);
                    }
                }
            }
            // Re-arm only after RF activity AND an accepted POST in the last
            // five minutes; a single old success must not clear the reboot guard.
            if (ccaV7Supervisor.recentlyHealthy(ccaNow, 5UL * 60UL * 1000UL) &&
                ccaNow >= 60UL * 60UL * 1000UL &&
                ccaV7RecoveryRetained.consecutiveRecoveryBoots) {
                ccaV7RecoveryRetained.consecutiveRecoveryBoots = 0;
                ccaV7BlockedReason = 0;
            }
        }
    }
#endif
#if defined(HELTEC_V4)
    if (heltecFieldDiag.magic == HELTEC_FIELD_DIAG_MAGIC)
        heltecFieldDiag.lastAliveMs = millis();
#endif

    // for debug printing
    // radio.radioIf.canSleep();
}

void cpuDeepSleep(uint32_t msecToWake)
{
    /*
    Some ESP32 IOs have internal pullups or pulldowns, which are enabled by default.
    If an external circuit drives this pin in deep sleep mode, current consumption may
    increase due to current flowing through these pullups and pulldowns.

    To isolate a pin, preventing extra current draw, call rtc_gpio_isolate() function.
    For example, on ESP32-WROVER module, GPIO12 is pulled up externally.
    GPIO12 also has an internal pulldown in the ESP32 chip. This means that in deep sleep,
    some current will flow through these external and internal resistors, increasing deep
    sleep current above the minimal possible value.

    Note: we don't isolate pins that are used for the LORA, LED, i2c, or ST7735 Display for the Chatter2, spi or the wake
    button(s), maybe we should not include any other GPIOs...
    */
#if SOC_RTCIO_HOLD_SUPPORTED
    static const uint8_t rtcGpios[] = {
#ifndef HELTEC_VISION_MASTER_E213
        // For this variant, >20mA leaks through the display if pin 2 held
        // Todo: check if it's safe to remove this pin for all variants
        2,
#endif
#ifndef USE_JTAG
        13,
#endif
        34, 35, 37};

    for (int i = 0; i < sizeof(rtcGpios); i++)
        rtc_gpio_isolate((gpio_num_t)rtcGpios[i]);
#endif

        // FIXME, disable internal rtc pullups/pulldowns on the non isolated pins. for inputs that we aren't using
        // to detect wake and in normal operation the external part drives them hard.
#ifdef BUTTON_PIN
        // Only GPIOs which are have RTC functionality can be used in this bit map: 0,2,4,12-15,25-27,32-39.
#if SOC_RTCIO_HOLD_SUPPORTED && SOC_PM_SUPPORT_EXT_WAKEUP
    uint64_t gpioMask = (1ULL << (config.device.button_gpio ? config.device.button_gpio : BUTTON_PIN));
#endif
#ifdef ALT_BUTTON_WAKE
    gpioMask |= (1ULL << BUTTON_PIN_ALT);
#endif
#ifdef BUTTON_NEED_PULLUP
    gpio_pullup_en((gpio_num_t)BUTTON_PIN);
#endif

    // Not needed because both of the current boards have external pullups
    // FIXME change polarity in hw so we can wake on ANY_HIGH instead - that would allow us to use all three buttons (instead
    // of just the first) gpio_pullup_en((gpio_num_t)BUTTON_PIN);

#ifdef ESP32S3_WAKE_TYPE
    esp_sleep_enable_ext1_wakeup(gpioMask, ESP32S3_WAKE_TYPE);
#else
#if SOC_PM_SUPPORT_EXT_WAKEUP
#ifdef CONFIG_IDF_TARGET_ESP32
    // ESP_EXT1_WAKEUP_ALL_LOW has been deprecated since esp-idf v5.4 for any other target.
    esp_sleep_enable_ext1_wakeup(gpioMask, ESP_EXT1_WAKEUP_ALL_LOW);
#else
    esp_sleep_enable_ext1_wakeup(gpioMask, ESP_EXT1_WAKEUP_ANY_LOW);
#endif
#endif

#endif // #end ESP32S3_WAKE_TYPE
#endif
    variant_shutdown();

    // We want RTC peripherals to stay on
    esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);

    // User shutdown (DELAY_FOREVER / portMAX_DELAY): no RTC timer — align with nRF52 system_off semantics.
    if (msecToWake != portMAX_DELAY)
        esp_sleep_enable_timer_wakeup(msecToWake * 1000ULL); // call expects usecs
    esp_deep_sleep_start();
}
