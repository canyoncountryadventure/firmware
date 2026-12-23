#include "CcaCloudRemote.h"
#if defined(ARCH_ESP32) && HAS_WIFI && defined(HELTEC_V4)

#include "CcaRemoteOtaStage.h"
#include "CcaTlsMemory.h"
#include "HoboHttpGatewayModule.h"
#include "mesh/Throttle.h"
#include "serialization/JSON.h"
#include "serialization/JSONValue.h"
#include <HTTPClient.h>
#include <Preferences.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <cstdio>
#include <time.h>
#include <cstring>
#include <esp_heap_caps.h>
#include <esp_system.h>
#include <freertos/task.h>
#include <mbedtls/md.h>
#include <memory>
#include <atomic>
extern void esp32FieldDiagFormat(char *out, size_t outSize);
extern void esp32FieldDiagEvent(uint8_t subsystem, uint8_t operation, uint32_t error);
extern String ccaHeltecGatewaySupervisorHealthNote();
// Record the in-flight TLS operation in retained RAM. If the loopTask stalls
// until TASK_WDT, the next boot reports which network operation was active.
struct CcaV13TlsOp {
    CcaTlsMemory::Scope memory;
    explicit CcaV13TlsOp(uint8_t op) : memory(op) { esp32FieldDiagEvent(7, op, 0); }
    ~CcaV13TlsOp() { esp32FieldDiagEvent(0, 0, 0); }
};

namespace {
constexpr size_t MAX_CLOUD_NODES = 24;
constexpr size_t MAX_DM_OVERRIDES = 16;
constexpr uint32_t CONFIG_INTERVAL_MS = 300000UL; // five minutes
constexpr uint32_t BOOT_DELAY_MS = 20000UL;
flv2::Registry savedRegistry{};
struct FishlakeRadioList { uint32_t count=0, nodes[4]={}; };
FishlakeRadioList fishlakeRadios{};

portMUX_TYPE cloudLock = portMUX_INITIALIZER_UNLOCKED;
uint32_t cloudNodes[MAX_CLOUD_NODES] = {};
size_t cloudCount = 0;
uint32_t cloudVersion = 0;
CcaRemoteDmSetting dmOverrides[MAX_DM_OVERRIDES] = {};
size_t dmCount = 0;
uint32_t dmRevision = 0;
uint32_t forcePollRevision = 0;
bool otaAvailable = false;
bool verboseHealth = false;
std::atomic<bool> requestedHealth{false};
std::atomic<bool> requestedSync{false};
bool forcedSyncUsed = false;
uint32_t lastForcedSync = 0;
uint16_t preventiveHours = 0;
char bootToken[17]={};
cca_v14_schedule::Remote remoteSchedule;
char otaVersion[64] = {};
char otaReason[48] = "not authorized";
CcaNetworkEvidence transportEvidence;
int lastCloudCode = 0;
int lastHealthCode = 0;
char lastConfigError[128] = "not attempted";
uint8_t configFailureStreak = 0;
uint32_t tlsFreeHeap = 0;
uint32_t tlsLargestHeapBlock = 0;
int tlsWiFiRssi = 0;
uint32_t successCount = 0;
uint32_t failCount = 0;
uint32_t loopStackMinFreeBytes = 0; // ESP-IDF stack high-water mark, bytes

bool numericValue(JSONValue *v, uint32_t &out)
{
    if (!v || !v->IsNumber()) return false;
    const double n = v->AsNumber();
    if (n < 1.0 || n > 4294967295.0 || n != static_cast<uint32_t>(n)) return false;
    out = static_cast<uint32_t>(n);
    return true;
}

String safeJsonString(const String &s)
{
    String result = "\"";
    for (size_t i = 0; i < s.length(); ++i) {
        const char c = s[i];
        if (c == '\"' || c == '\\') { result += '\\'; result += c; }
        else if (c >= ' ') result += c;
    }
    result += "\"";
    return result;
}

bool hexDigit(char c, uint8_t &n)
{
    if (c >= '0' && c <= '9') { n = c - '0'; return true; }
    if (c >= 'a' && c <= 'f') { n = c - 'a' + 10; return true; }
    if (c >= 'A' && c <= 'F') { n = c - 'A' + 10; return true; }
    return false;
}

bool verifyHmac(const String &message, const String &signature)
{
    const char *secret = HOBO_HTTP_GATEWAY_INGEST_KEY;
    if (!secret || !secret[0] || signature.length() != 64) return false;
    const mbedtls_md_info_t *info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    if (!info) return false;
    uint8_t mac[32] = {};
    if (mbedtls_md_hmac(info, reinterpret_cast<const uint8_t *>(secret), strlen(secret),
                        reinterpret_cast<const uint8_t *>(message.c_str()), message.length(), mac) != 0)
        return false;
    unsigned int diff = 0;
    for (unsigned int i = 0; i < 32; ++i) {
        uint8_t hi = 0, lo = 0;
        if (!hexDigit(signature[i * 2], hi) || !hexDigit(signature[i * 2 + 1], lo)) return false;
        diff |= mac[i] ^ static_cast<uint8_t>((hi << 4) | lo);
    }
    return diff == 0;
}
}

CcaCloudRemote *ccaCloudRemote = nullptr;

CcaCloudRemote::CcaCloudRemote() : concurrency::OSThread("cca_cloud_remote")
{
    bootAt = millis();
    snprintf(bootToken,sizeof(bootToken),"%08lx%08lx",static_cast<unsigned long>(esp_random()),static_cast<unsigned long>(esp_random()));
    // A missing V2 record is empty until authenticated cloud sync.
    Preferences p;
    if (p.begin("fl_remote_v2", true)) {
        flv2::Registry r{};
        if(p.getBytesLength("registry")==sizeof(r)&&p.getBytes("registry",&r,sizeof(r))==sizeof(r)&&flv2::stored(r)){
            savedRegistry=r;cloudCount=r.count;cloudVersion=r.revision;
            for(size_t i=0;i<r.count;++i){cloudNodes[i]=r.entries[i].node;dmOverrides[i]={r.entries[i].node,r.entries[i].minutes,r.entries[i].enabled!=0};}
            dmCount=r.count;dmRevision=1;
        }
        p.end();
    }
    if (p.begin("fl_radio_v1",true)) {
        FishlakeRadioList restored{};
        if(p.getBytesLength("allowlist")==sizeof(restored)&&p.getBytes("allowlist",&restored,sizeof(restored))==sizeof(restored)&&restored.count<=4){
            bool valid=true;for(size_t i=0;i<restored.count;++i)if(!flv2::validNode(restored.nodes[i]))valid=false;
            if(valid)fishlakeRadios=restored;
        }
        p.end();
    }
    if (p.begin("fl_remote_v1", true)) {
        const uint16_t hours=p.getUShort("reboot_hours",0);
        if(hours==0||hours==12||hours==24||hours==168)preventiveHours=hours;
        verboseHealth=p.getBool("verbose",false);
        p.end();
    }
    setIntervalFromNow(BOOT_DELAY_MS);
}

bool CcaCloudRemote::isCloudNode(uint32_t id)
{
    bool found = false;
    portENTER_CRITICAL(&cloudLock);
    for (size_t i = 0; i < cloudCount; ++i)
        if (cloudNodes[i] == id) { found = true; break; }
    portEXIT_CRITICAL(&cloudLock);
    return found;
}

bool CcaCloudRemote::fishlakeRadioApproved(uint32_t id){
    if(!flv2::validNode(id))return false;
    bool approved=false;portENTER_CRITICAL(&cloudLock);
    for(size_t i=0;i<fishlakeRadios.count;++i)if(fishlakeRadios.nodes[i]==id)approved=true;
    portEXIT_CRITICAL(&cloudLock);return approved;
}

flv2::Registry CcaCloudRemote::fishlakeRegistry(){
    portENTER_CRITICAL(&cloudLock);const auto r=savedRegistry;portEXIT_CRITICAL(&cloudLock);return r;
}

uint32_t CcaCloudRemote::configVersion()
{
    portENTER_CRITICAL(&cloudLock);
    const uint32_t v = cloudVersion;
    portEXIT_CRITICAL(&cloudLock);
    return v;
}

uint32_t CcaCloudRemote::fishlakeForcePollRevision()
{
    portENTER_CRITICAL(&cloudLock);
    const uint32_t v=forcePollRevision;
    portEXIT_CRITICAL(&cloudLock);
    return v;
}

uint32_t CcaCloudRemote::remoteDmRevision()
{
    portENTER_CRITICAL(&cloudLock);
    const uint32_t v = dmRevision;
    portEXIT_CRITICAL(&cloudLock);
    return v;
}

size_t CcaCloudRemote::readRemoteDmSettings(CcaRemoteDmSetting *out, size_t capacity)
{
    if (!out || !capacity) return 0;
    portENTER_CRITICAL(&cloudLock);
    const size_t count = dmCount < capacity ? dmCount : capacity;
    memcpy(out, dmOverrides, count * sizeof(CcaRemoteDmSetting));
    portEXIT_CRITICAL(&cloudLock);
    return count;
}

bool CcaCloudRemote::readScheduledSettings(cca_v14_schedule::Remote &out)
{
    portENTER_CRITICAL(&cloudLock);
    out = remoteSchedule;
    portEXIT_CRITICAL(&cloudLock);
    return out.revision != 0;
}
void CcaCloudRemote::requestHealth() {
    portENTER_CRITICAL(&cloudLock);
    requestedHealth = true;
    portEXIT_CRITICAL(&cloudLock);
}
bool CcaCloudRemote::requestSync() {
    const uint32_t now = millis();
    portENTER_CRITICAL(&cloudLock);
    const bool allow = !requestedSync && (!forcedSyncUsed || uint32_t(now-lastForcedSync)>=60000UL);
    if (allow) { requestedSync=true; forcedSyncUsed=true; lastForcedSync=now; }
    portEXIT_CRITICAL(&cloudLock);
    return allow;
}
uint16_t CcaCloudRemote::preventiveRebootHours() { return preventiveHours; }
uint32_t CcaCloudRemote::preventiveRebootMs() { return uint32_t(preventiveHours)*3600000UL; }
String CcaCloudRemote::statusJson()
{
    uint32_t v = 0, revision = 0;
    size_t stations = 0;
    bool canStage = false;
    portENTER_CRITICAL(&cloudLock);
    v = cloudVersion;
    stations = cloudCount;
    revision = dmRevision;
    canStage = otaAvailable;
    portEXIT_CRITICAL(&cloudLock);
    String s = "{\"build\":\"fishlake-sentinel-gateway-v2\",\"remote_config_version\":" + String(v) +
               ",\"cloud_nodes\":" + String(stations) +
               ",\"remote_dm_revision\":" + String(revision) +
               ",\"sync_ok\":" + String(successCount) +
               ",\"sync_failed\":" + String(failCount) +
               ",\"loop_stack_min_free_bytes\":" + String(loopStackMinFreeBytes) +
               ",\"last_http_status\":" + String(lastCloudCode) +
               ",\"last_health_http_status\":" + String(lastHealthCode) +
               ",\"last_config_error\":" + safeJsonString(String(lastConfigError)) +
               ",\"tls_free_heap\":" + String(tlsFreeHeap) +
               ",\"tls_largest_heap_block\":" + String(tlsLargestHeapBlock) +
               ",\"tls_wifi_rssi_dbm\":" + String(tlsWiFiRssi) +
               ",\"ota_manifest_verified\":" + String(canStage ? "true" : "false") +
               ",\"ota_install_enabled\":" + String((canStage && CcaRemoteOtaStage::loaderReady()) ? "true" : "false") +
               ",\"ota_status\":" +
               safeJsonString(otaReason) + ",\"ota_stage\":" + CcaRemoteOtaStage::statusJson() + "}";
    return s;
}

bool CcaCloudRemote::verifyOtaManifest(const String &version, const String &url, const String &sha,
                                      const String &signature)
{
    // The Heltec's Meshtastic OTA loader is NOT a generic app-slot updater.
    // Check/approve manifests here, but never overwrite its loader partition.
    // An installer must be validated against the Heltec V4 OTA partition
    // scheme before OTA install is enabled in a later audited release.
    if (!version.startsWith("fishlake-sentinel-gateway-") || version.length() > 63 || sha.length() != 64 ||
        signature.length() != 64) return false;
    const String prefix = "https://raw.githubusercontent.com/canyoncountryadventure/firmware/";
    if (!url.startsWith(prefix)) return false;
    const String tail=url.substring(prefix.length());
    if(tail.length()<41||tail[40]!='/'||!(tail.substring(41).startsWith("downloads/Fishlake-Sentinel-Gateway-v1/")||tail.substring(41).startsWith("downloads/Fishlake-Sentinel-Gateway-v2/"))||!tail.endsWith(".bin"))return false;
    for(size_t i=0;i<40;i++){uint8_t unused=0;if(!hexDigit(tail[i],unused))return false;}
    if(tail.indexOf("..")>=0||tail.indexOf('?')>=0||tail.indexOf('#')>=0)return false;
    for (size_t i = 0; i < sha.length(); ++i) {
        uint8_t unused = 0;
        if (!hexDigit(sha[i], unused)) return false;
    }
    return verifyHmac(version + "\n" + url + "\n" + sha, signature);
}

uint32_t CcaCloudRemote::successfulConfigPolls() { return successCount; }

const CcaNetworkEvidence &CcaCloudRemote::networkEvidence() { return transportEvidence; }

void CcaCloudRemote::recordUploadResponse(bool cloudOnly, int status) { transportEvidence.recordUpload(cloudOnly, status); }

static void probeLegacyTransport()
{
    CcaV13TlsOp operation(4);
    CcaTlsMemory::Client client(operation.memory);
    client.setCACert(FISHLAKE_CA_BUNDLE);
    client.setHandshakeTimeout(8);
    HTTPClient http;
    http.setConnectTimeout(8000);
    http.setTimeout(8000);
    if (http.begin(client, String(HOBO_HTTP_GATEWAY_URL))) {
        // HEAD carries no telemetry or credential. Even a 405 proves the independent host answered.
        const int status = http.sendRequest("HEAD");
        operation.memory.response(status, client);
        char detail[32] = {};
        transportEvidence.probeTls = status < 0 ? client.lastError(detail, sizeof(detail)) : 0;
        transportEvidence.recordProbe(status);
        http.end();
    }
}

bool CcaCloudRemote::syncConfig()
{
    if (!WiFi.isConnected() || time(nullptr)<1700000000 || strlen(HOBO_HTTP_GATEWAY_INGEST_KEY) == 0) {
        snprintf(lastConfigError, sizeof(lastConfigError), "WiFi disconnected or gateway key missing");
        lastCloudCode = -100;
        return false;
    }
    tlsFreeHeap = ESP.getFreeHeap();
    tlsLargestHeapBlock = heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
    tlsWiFiRssi = WiFi.RSSI();
    String response;
    // Complete and destroy the Cloudflare TLS client before processing the
    // signed manifest.  stageAndReboot() opens a second HTTPS connection
    // (GitHub) and must not overlap the Cloudflare TLS heap allocation.
    {
        CcaV13TlsOp operation(1); // Cloudflare config GET + response parse.
        CcaTlsMemory::Client client(operation.memory);
        client.setCACert(FISHLAKE_CA_BUNDLE); // Mirrors V9 gateway transport.
        client.setHandshakeTimeout(12); // seconds, independent of HTTP read timeout
        HTTPClient http;
        client.setTimeout(12000);
        http.setConnectTimeout(12000);
        http.setTimeout(12000);
        const String endpoint = String(CCA_CLOUD_URL) + "/v10/config";
        if (!http.begin(client, endpoint)) {
            lastCloudCode = -101;
            snprintf(lastConfigError, sizeof(lastConfigError), "HTTP setup failed heap=%lu maxblock=%lu rssi=%d",
                     static_cast<unsigned long>(tlsFreeHeap), static_cast<unsigned long>(tlsLargestHeapBlock), tlsWiFiRssi);
            return false;
        }
        http.addHeader("X-Ingest-Key", HOBO_HTTP_GATEWAY_INGEST_KEY);
        http.addHeader("X-CCA-Gateway-Version","fishlake-v2-dynamic");
        const int status = http.GET();
        operation.memory.response(status, client);
        lastCloudCode = status;
        transportEvidence.recordConfig(status);
        char tlsDetail[32] = {};
        transportEvidence.configTls = status < 0 ? client.lastError(tlsDetail, sizeof(tlsDetail)) : 0;
        if (status != 200) {
            const String detail = http.errorToString(status);
            snprintf(lastConfigError, sizeof(lastConfigError),
                     "HTTP %d %s heap=%lu maxblock=%lu rssi=%d", status,
                     detail.c_str(), static_cast<unsigned long>(tlsFreeHeap),
                     static_cast<unsigned long>(tlsLargestHeapBlock), tlsWiFiRssi);
            LOG_WARN("CCA V11 Cloudflare config: %s", lastConfigError);
            http.end();
            return false;
        }
        response = http.getString();
        http.end();
    }
    if (response.length() < 30 || response.length() > 8192) {
        snprintf(lastConfigError, sizeof(lastConfigError), "Invalid config response length: %lu", static_cast<unsigned long>(response.length()));
        return false;
    }

    std::unique_ptr<JSONValue> root(JSON::Parse(response.c_str()));
    if (!root || !root->IsObject()) return false;
    JSONValue *gateway = root->Child("gateway");
    JSONValue *v = root->Child("version");
    JSONValue *nodes = root->Child("nodes");
    if (!gateway || !gateway->IsString() || gateway->AsString() != "heltec-fishlake" ||
        !nodes || !nodes->IsArray() || !v || !v->IsNumber()) return false;
    const uint32_t version = static_cast<uint32_t>(v->AsNumber());
    if (version == 0 || v->AsNumber() != version) return false;
    const JSONArray &items = nodes->AsArray();
    if (items.size() > flv2::MAX_NODES) return false;
    uint32_t proposed[MAX_CLOUD_NODES] = {};
    size_t count = 0;
    for (JSONValue *item : items) {
        if (!item || !item->IsObject()) return false;
        uint32_t id = 0;
        if (!numericValue(item->Child("id"), id) || !flv2::validNode(id)) return false;
        JSONValue *dest = item->Child("destination");
        if (!dest || !dest->IsString() || dest->AsString() != "cloudflare") return false;
        bool duplicate = false;
        for (size_t j = 0; j < count; ++j) if (proposed[j] == id) duplicate = true;
        if (duplicate) return false;
        proposed[count++] = id;
    }
    FishlakeRadioList proposedRadio{};
    JSONValue *radios=root->Child("radio_nodes");
    if(radios){
        if(!radios->IsArray()||radios->AsArray().size()>4)return false;
        for(JSONValue *item:radios->AsArray()){
            uint32_t id=0;
            if(!item||!item->IsObject()||!numericValue(item->Child("id"),id)||!flv2::validNode(id))return false;
            for(size_t j=0;j<count;++j)if(proposed[j]==id)return false;
            for(size_t j=0;j<proposedRadio.count;++j)if(proposedRadio.nodes[j]==id)return false;
            proposedRadio.nodes[proposedRadio.count++]=id;
        }
    }
    if (version < configVersion()) return false;

    uint32_t proposedForce=0;
    JSONValue *forcePoll=root->Child("force_poll_revision");
    if(forcePoll){
        if(!forcePoll->IsNumber()||forcePoll->AsNumber()<0||forcePoll->AsNumber()>4294967295.0||
           forcePoll->AsNumber()!=static_cast<uint32_t>(forcePoll->AsNumber()))return false;
        proposedForce=static_cast<uint32_t>(forcePoll->AsNumber());
    }
    CcaRemoteDmSetting proposedDm[MAX_DM_OVERRIDES] = {};
    size_t newDmCount = 0;
    JSONValue *dm = root->Child("auto_dm");
    if(dm&&!dm->IsArray())return false;
    if (dm && dm->IsArray()) {
        const JSONArray &arr = dm->AsArray();
        if (arr.size() > flv2::MAX_NODES) return false;
        for (JSONValue *item : arr) {
            if (!item || !item->IsObject()) return false;
            uint32_t id = 0;
            if (!numericValue(item->Child("id"), id) || !flv2::validNode(id)) return false;
            JSONValue *enabled = item->Child("enabled");
            JSONValue *interval = item->Child("interval_minutes");
            if (!enabled || !enabled->IsBool() || !interval || !interval->IsNumber()) return false;
            const uint32_t minutes = static_cast<uint32_t>(interval->AsNumber());
            if ((minutes != 5 && minutes != 10 && minutes != 15 && minutes != 30 && minutes != 60) ||
                interval->AsNumber() != minutes) return false;
            bool listed=false;for(size_t j=0;j<count;++j)if(proposed[j]==id)listed=true;
            if(!listed)return false;
            for(size_t j=0;j<newDmCount;++j)if(proposedDm[j].node==id)return false;
            proposedDm[newDmCount++] = {id, static_cast<uint16_t>(minutes), enabled->AsBool()};
        }
    }

    CcaRemoteDmSetting proposedPump[flv2::MAX_NODES]={};
    size_t pumpCount=0;
    JSONValue *pumpDm=root->Child("pump_auto_dm");
    if(pumpDm){
        if(!pumpDm->IsArray()||pumpDm->AsArray().size()>flv2::MAX_NODES)return false;
        for(JSONValue *item:pumpDm->AsArray()){
            uint32_t id=0,minutes=0;
            if(!item||!item->IsObject()||!numericValue(item->Child("id"),id)||!numericValue(item->Child("interval_minutes"),minutes)||minutes>60||!flv2::validMinutes(uint16_t(minutes)))return false;
            auto *enabled=item->Child("enabled");if(!enabled||!enabled->IsBool())return false;
            bool found=false;for(size_t j=0;j<count;++j)if(proposed[j]==id)found=true;
            if(!found)return false;
            for(size_t j=0;j<pumpCount;++j)if(proposedPump[j].node==id)return false;
            proposedPump[pumpCount++]={id,uint16_t(minutes),enabled->AsBool()};
        }
    }
    cca_v14_schedule::Remote scheduled;
    JSONValue *schedule = root->Child("scheduled");
    if (schedule) { return false; // no watershed schedule imports

        if (!schedule->IsObject() || !numericValue(schedule->Child("revision"), scheduled.revision)) return false;
        JSONValue *force=schedule->Child("force_revision"), *slots=schedule->Child("slots");
        if (!force || !force->IsNumber() || force->AsNumber()<0 ||
            force->AsNumber()>scheduled.revision || force->AsNumber()!=static_cast<uint32_t>(force->AsNumber()) ||
            !slots || !slots->IsArray() || slots->AsArray().size()!=cca_v14_schedule::COUNT) return false;
        scheduled.forceRevision=static_cast<uint32_t>(force->AsNumber());
        size_t i=0;
        for (JSONValue *item:slots->AsArray()) {
            if (!item || !item->IsObject()) return false;
            JSONValue *node=item->Child("node"), *mins=item->Child("interval_minutes"), *mode=item->Child("mode");
            if (!node || !node->IsNumber() || node->AsNumber()<0 || node->AsNumber()>4294967295.0 ||
                node->AsNumber()!=static_cast<uint32_t>(node->AsNumber()) ||
                !mins || !mins->IsNumber() || mins->AsNumber()<0 || mins->AsNumber()>1440 ||
                mins->AsNumber()!=static_cast<uint16_t>(mins->AsNumber()) ||
                !mode || !mode->IsNumber() || mode->AsNumber()<0 || mode->AsNumber()>6 ||
                mode->AsNumber()!=static_cast<uint8_t>(mode->AsNumber())) return false;
            scheduled.slots[i++]={static_cast<uint32_t>(node->AsNumber()),static_cast<uint16_t>(mins->AsNumber()),
                                  static_cast<uint8_t>(mode->AsNumber()),0};
        }
        if (!cca_v14_schedule::valid(scheduled)) return false;
    }
    JSONValue *reboot=root->Child("preventive_reboot_hours");
    uint16_t newHours=preventiveHours;
    if (reboot) {
        if (!reboot->IsNumber() || (reboot->AsNumber()!=0 && reboot->AsNumber()!=12 &&
            reboot->AsNumber()!=24 && reboot->AsNumber()!=168)) return false;
        newHours=static_cast<uint16_t>(reboot->AsNumber());
    }
    JSONValue *verbose = root->Child("verbose_diagnostics");
    if (verbose && !verbose->IsBool()) return false;
    // A signed, Fishlake-scoped manifest may stage only with the independent loader and an empty upload queue.
    JSONValue *ota = root->Child("ota");
    bool approved = false;
    String authorizedVersion, authorizedUrl, authorizedHash;
    if (ota && ota->IsObject()) {
        JSONValue *enabled = ota->Child("enabled"), *rv = ota->Child("version"),
                  *url = ota->Child("url"), *sha = ota->Child("sha256"),
                  *sig = ota->Child("signature");
        if (enabled && enabled->IsBool() && enabled->AsBool() &&
            rv && rv->IsString() && url && url->IsString() &&
            sha && sha->IsString() && sig && sig->IsString()) {
            const String vr = rv->AsString().c_str();
            approved = verifyOtaManifest(vr, String(url->AsString().c_str()),
                                         String(sha->AsString().c_str()), String(sig->AsString().c_str()));
            if (approved) {
                snprintf(otaVersion, sizeof(otaVersion), "%s", vr.c_str());
                authorizedVersion = vr;
                authorizedUrl = url->AsString().c_str();
                authorizedHash = sha->AsString().c_str();
            }
        }
    }

    // Update the in-memory allowlist first; existing hardcoded V9 stations are
    // not removed or redirected. Persist only a verified complete new snapshot.
    flv2::Registry next{};
    next.revision=version;next.count=count;
    for(size_t i=0;i<count;++i){
        next.entries[i].node=proposed[i];
        for(size_t j=0;j<newDmCount;++j)if(proposedDm[j].node==proposed[i]){
            next.entries[i].minutes=proposedDm[j].minutes;
            next.entries[i].enabled=proposedDm[j].enabled?1:0;
        }
        for(size_t j=0;j<pumpCount;++j)if(proposedPump[j].node==proposed[i]){
            next.entries[i].pumpMinutes=proposedPump[j].minutes;
            next.entries[i].pumpEnabled=proposedPump[j].enabled?1:0;
        }
    }
    if(!flv2::valid(next))return false;
    flv2::seal(next);
    const auto prior=fishlakeRegistry();
    const bool configChanged=version!=prior.revision;
    if(!configChanged&&!flv2::same(next,prior))return false;
    const bool radiosChanged=memcmp(&proposedRadio,&fishlakeRadios,sizeof(proposedRadio))!=0;
    if(radiosChanged){
        Preferences p;FishlakeRadioList verify{};
        if(!p.begin("fl_radio_v1",false))return false;
        const bool ok=p.putBytes("allowlist",&proposedRadio,sizeof(proposedRadio))==sizeof(proposedRadio)&&
            p.getBytes("allowlist",&verify,sizeof(verify))==sizeof(verify)&&memcmp(&verify,&proposedRadio,sizeof(verify))==0;
        p.end();if(!ok)return false;
    }
    if(configChanged){
        Preferences p;flv2::Registry check{};
        if(!p.begin("fl_remote_v2",false))return false;
        const bool ok=p.putBytes("registry",&next,sizeof(next))==sizeof(next)&&
            p.getBytes("registry",&check,sizeof(check))==sizeof(check)&&flv2::stored(check)&&flv2::same(next,check);
        p.end();if(!ok)return false;
    }
    const bool newVerbose = verbose ? verbose->AsBool() : verboseHealth;
    const bool controlsChanged = newVerbose != verboseHealth || newHours != preventiveHours;
    portENTER_CRITICAL(&cloudLock);
    memcpy(cloudNodes, proposed, count * sizeof(uint32_t));
    cloudCount = count;
    cloudVersion = version;
    savedRegistry=next;
    fishlakeRadios=proposedRadio;
    forcePollRevision = proposedForce;
    bool dmChanged = dmRevision == 0 || dmCount != newDmCount;
    for (size_t i=0;!dmChanged && i<newDmCount;++i)
        dmChanged = dmOverrides[i].node!=proposedDm[i].node || dmOverrides[i].minutes!=proposedDm[i].minutes ||
                    dmOverrides[i].enabled!=proposedDm[i].enabled;
    dmCount = newDmCount;
    if (newDmCount) memcpy(dmOverrides, proposedDm, newDmCount * sizeof(CcaRemoteDmSetting));
    if (dmChanged) ++dmRevision;
    if (scheduled.revision && scheduled.revision >= remoteSchedule.revision) remoteSchedule=scheduled;
    otaAvailable = approved;
    verboseHealth = newVerbose;
    preventiveHours = newHours;
    if (configChanged || controlsChanged || radiosChanged) requestedHealth = true;
    portEXIT_CRITICAL(&cloudLock);
    snprintf(otaReason, sizeof(otaReason), "%s", approved ? "signed manifest verified; waiting to stage" : "not authorized");

    if (configChanged || controlsChanged) {
        Preferences p;
        if (p.begin("fl_remote_v1", false)) {
            if (controlsChanged) {
                p.putUShort("reboot_hours", newHours);
                p.putBool("verbose", newVerbose);
            }
            p.end();
        }
    }
    // Only an explicitly authorized signed manifest may start staging. The
    // new loader is independently attested before any flash is written.
    // The default Cloudflare ota_enabled=0 prevents staging until approved.
    if (approved && hoboHttpGatewayModule && hoboHttpGatewayModule->healthQueueUsed()==0) {
        String stageReason;
        CcaRemoteOtaStage::stageAndReboot(authorizedVersion, authorizedUrl,
                                          authorizedHash, stageReason);
        snprintf(otaReason, sizeof(otaReason), "%s", stageReason.c_str());
    }
    snprintf(lastConfigError, sizeof(lastConfigError), "none");
    LOG_INFO("CCA V11 remote: config v%lu, %u cloud station(s), %u DM override(s), ota_manifest=%s",
             static_cast<unsigned long>(version), static_cast<unsigned>(count),
             static_cast<unsigned>(newDmCount), approved ? "VERIFIED" : "OFF");
    return true;
}

bool CcaCloudRemote::postHealth(bool full)
{
    if (!WiFi.isConnected() || strlen(HOBO_HTTP_GATEWAY_INGEST_KEY) == 0) return false;
    CcaV13TlsOp operation(2); // Cloudflare health POST.
    CcaTlsMemory::Client client(operation.memory);
    client.setCACert(FISHLAKE_CA_BUNDLE);
    client.setHandshakeTimeout(8);
    HTTPClient http;
    http.setConnectTimeout(8000);
    http.setTimeout(8000);
    const String endpoint = String(CCA_CLOUD_URL) + "/v10/health";
    if (!http.begin(client, endpoint)) return false;
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-Ingest-Key", HOBO_HTTP_GATEWAY_INGEST_KEY);
    const uint32_t queue = hoboHttpGatewayModule ? hoboHttpGatewayModule->healthQueueUsed() : 0;
    const int httpStatus = hoboHttpGatewayModule ? hoboHttpGatewayModule->healthLastHttpStatus() : 0;
    String body = "{\"firmware\":\"FISHLAKE-GATEWAY-V2\",\"uptime_seconds\":" +
        String(millis() / 1000UL) + ",\"queue_depth\":" + String(queue) +
        ",\"last_http_status\":" + String(httpStatus) +
        ",\"config_version\":" + String(configVersion()) +
        ",\"note\":" + safeJsonString(String("build=fishlake-sentinel-gateway-v2; ") + CcaRemoteOtaStage::healthNote() + "; " +
                                             ccaHeltecGatewaySupervisorHealthNote());
    body += ",\"boot\":" + String(CcaTlsMemory::bootNumber());
    body += ",\"boot_token\":" + safeJsonString(bootToken);
    body += ",\"failure_sequence\":" + String(CcaTlsMemory::lastFailureSequence());
    body += ",\"config_http\":" + String(transportEvidence.configStatus);
    body += ",\"health_http\":" + String(transportEvidence.healthStatus);
    body += ",\"legacy_http\":" + String(transportEvidence.legacyStatus);
    body += ",\"probe_http\":" + String(transportEvidence.probeStatus);
    body += ",\"reset_reason_code\":" + String(static_cast<int>(esp_reset_reason()));
    body += ",\"heap\":" + CcaTlsMemory::currentHeapJson();
    body += ",\"preventive_reboot_hours\":" + String(preventiveHours);
    body += ",\"verbose_diagnostics\":" + String(verboseHealth ? "true" : "false");
    if (full) {
        body += ",\"trace_key\":" + safeJsonString(String(bootToken)+":"+String(healthPolicy.lastFull)+":"+String(CcaTlsMemory::lastFailureSequence()));
        char diag[530] = {};
        esp32FieldDiagFormat(diag, sizeof(diag));
        String diagnostic(diag);
        diagnostic.replace("\n", " | ");
        body += ",\"reset_diagnostic\":" + safeJsonString(diagnostic);
    }
    body += ",\"auto_dm_state\":";
    body += hoboHttpGatewayModule ? hoboHttpGatewayModule->autoDmSnapshotJson() : String("null");
    bool includedFull = false;
    if (full) {
        String memory = CcaTlsMemory::json();
        if (body.length() + memory.length() + 16 > 8192)
            memory = CcaTlsMemory::json(0);
        if (body.length() + memory.length() + 16 <= 8192) {
            body += ",\"tls_memory\":";
            body += memory;
            includedFull = true;
        }
    }
    body += "}";
    const int rc = http.POST(body);
    operation.memory.response(rc, client);
    lastHealthCode = rc;
    transportEvidence.recordHealth(rc);
    bool acknowledgedTrace=false;
    if (rc == 200) {
        CcaRemoteOtaStage::markCloudConfirmed();
        if(full&&includedFull) {
            String ack=http.getString();
            if(ack.length()<=512) {
                std::unique_ptr<JSONValue> value(JSON::Parse(ack.c_str()));
                JSONValue *accepted=value&&value->IsObject()?value->Child("trace_accepted"):nullptr;
                acknowledgedTrace=accepted&&accepted->IsBool()&&accepted->AsBool();
            }
        }
    } else LOG_WARN("CCA V14 remote: health HTTP %d: %s", rc, http.errorToString(rc).c_str());
    http.end();
    return rc == 200 && (!full || acknowledgedTrace);
}

int32_t CcaCloudRemote::runOnce()
{
    const uint32_t now = millis();
    if ((now - bootAt) < BOOT_DELAY_MS) return 3000;
    if (!WiFi.isConnected()) return 10000; // preserve cached configuration offline
    const bool configDue = (requestedSync || !lastConfigPoll || (now - lastConfigPoll) >= CONFIG_INTERVAL_MS) && CcaTlsMemory::canAttempt(1);
    if (configDue) {
        portENTER_CRITICAL(&cloudLock);
        requestedSync = false;
        portEXIT_CRITICAL(&cloudLock);
        lastConfigPoll = now;
        if (syncConfig()) {
            ++successCount;
            configFailureStreak = 0;
        } else {
            ++failCount;
            if (configFailureStreak < 5) ++configFailureStreak;
            // Retry at 30, 60, 120, then 240 seconds; normal 5-minute
            // configuration cadence resumes on the next successful GET.
            const uint32_t retryMs = 30000UL << (configFailureStreak < 4 ? configFailureStreak - 1 : 3);
            lastConfigPoll = now + retryMs - CONFIG_INTERVAL_MS;
        }
    }
    const uint32_t failure = CcaTlsMemory::lastFailureSequence();
    const bool urgent = requestedHealth.load();
    if (healthPolicy.due(now, failure, urgent, verboseHealth) && CcaTlsMemory::canAttempt(2)) {
        const bool requested = requestedHealth.exchange(false);
        const bool full = healthPolicy.fullDue(now, failure, verboseHealth, requested);
        healthPolicy.begin(now);
        const bool accepted = postHealth(full);
        healthPolicy.finish(millis(), accepted, full, failure);
        if (!accepted && requested) requestedHealth = true;
    } else if (!configDue && transportEvidence.configFailures >= 2 &&
               (!lastProbeMs || !Throttle::isWithinTimespanMs(lastProbeMs, CONFIG_INTERVAL_MS)) && CcaTlsMemory::canAttempt(4)) {
        lastProbeMs = now;
        probeLegacyTransport();
    }
    // This is the actual Arduino loopTask, so the high-water mark captures
    // the minimum stack remaining after the HTTPS handshake and JSON parse.
    loopStackMinFreeBytes = static_cast<uint32_t>(uxTaskGetStackHighWaterMark(nullptr));
    return 2000;
}
#endif
