#include "HoboHttpGatewayModule.h"
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
#include "FishlakeEventOrder.h"
#endif
#include "mesh/Throttle.h"
#include "CcaCc01DmParser.h"
#include "CcaCloudRemote.h"
#include "CcaRemoteOtaStage.h"
#include "CcaGatewayRebootDm.h"
#include "CcaTlsMemory.h"

#if defined(ARCH_ESP32) && HAS_WIFI && HOBO_HTTP_GATEWAY_ENABLED

#include "NodeDB.h"
#include "MeshService.h"
#include "Router.h"
#include "Channels.h"
#include <time.h>
#include "gps/RTC.h"
#include "main.h"
#include "../mesh/generated/meshtastic/telemetry.pb.h"

#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <Preferences.h>
#if defined(HELTEC_V4_OLED)
#include <Wire.h>
#include <HardwareSerial.h>
#include <esp_system.h>
#endif

#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cctype>

#if defined(HELTEC_V4)
extern void esp32FieldDiagEvent(uint8_t subsystem, uint8_t operation, uint32_t error);
struct CcaV13UploadOp {
    CcaTlsMemory::Scope memory;
    explicit CcaV13UploadOp(bool cloudOnly) : memory(cloudOnly ? 5 : 3) { esp32FieldDiagEvent(7, 3, 0); }
    ~CcaV13UploadOp() { esp32FieldDiagEvent(0, 0, 0); }
};
#endif

namespace
{
constexpr uint32_t CASTLE_VALLEY1_NODE = 1683604927UL; // !6459c5bf (former Mill Creek)
constexpr uint32_t REVIVED_NODE = 3044869407UL; // !b57d051f
constexpr uint32_t FISHLAKE_NODE = 1577197109UL;
constexpr uint32_t SWELL_NODE = 1949224949UL;
constexpr uint32_t HELTEC_HOME_NODE = 2740603892UL;
constexpr uint32_t MOAB_NODE = 2650172798UL;
constexpr uint32_t MINI_ME_NODE = 4241345683UL; // !fccdcc93, Mini Me (formerly SMLA)
constexpr uint32_t MATHESON_NODE = 2004386937UL; // !77788479, U18 groundwater
constexpr uint32_t CLIFF_SENSOR_NODE = 3388602087UL; // !c9f9f6e7
constexpr uint32_t CC01_NODE = 1695962694UL; // !65165646
constexpr uint32_t CC02_NODE = 2425602407UL; // !9093c167
constexpr uint32_t MILL_CREEK_NODE = 1252758033UL; // !4aab9211
constexpr uint32_t SEED_RELAY_1_NODE = 647393146UL; // !26966f7a
// Legacy constant name is retained; this Seeed radio is Castle Valley 3.
constexpr uint32_t COTTONWOOD_RELAY_2_NODE = 1222051909UL; // !48d70845, CWR2
constexpr uint32_t WHITEPINE_NODE = 3943979587UL; // !eb145a43, battery-only relay

uint16_t readLE16(const uint8_t *p)
{
    return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}

uint32_t readLE32(const uint8_t *p)
{
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

int16_t readLE16Signed(const uint8_t *p)
{
    return static_cast<int16_t>(readLE16(p));
}

int32_t readLE32Signed(const uint8_t *p)
{
    return static_cast<int32_t>(readLE32(p));
}

String jsonQuoted(const char *text)
{
    String out;
    out.reserve(text ? strlen(text) + 8 : 2);
    out += '"';
    if (text != nullptr) {
        for (const unsigned char *p = reinterpret_cast<const unsigned char *>(text); *p; ++p) {
            switch (*p) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (*p < 0x20) {
                    char escaped[7] = {};
                    snprintf(escaped, sizeof(escaped), "\\u%04x", *p);
                    out += escaped;
                } else {
                    out += static_cast<char>(*p);
                }
                break;
            }
        }
    }
    out += '"';
    return out;
}

uint8_t hopsAway(uint8_t hopStart, uint8_t hopLimit)
{
    return hopStart >= hopLimit ? hopStart - hopLimit : 0;
}

bool gatewayControlPrefix(const meshtastic_MeshPacket *packet)
{
    if (packet == nullptr || !packet->decoded.payload.size)
        return false;
    if (cca_gateway_reboot::isCommand(packet->decoded.payload.bytes, packet->decoded.payload.size))
        return true;
    static constexpr const char *PREFIXES[] = {
        "DM ", "AUTO ", "AUTO DM ", "FALLBACK ", "POLL ", "PAUSE ", "RESUME ",
        "SCHED ", "DIAG ", "CRASHLOG ", "AQ "};
    const uint8_t *text = packet->decoded.payload.bytes;
    static constexpr const char *EXACT[]={"HELP","STATUS","NET","MEM","SYNC","DIAG","CRASHLOG","SCHED"};
    for(const char *cmd:EXACT) {
        size_t n=strlen(cmd);
        if(packet->decoded.payload.size!=n) continue;
        bool match=true;
        for(size_t i=0;i<n;++i) if(std::toupper(static_cast<unsigned char>(text[i]))!=cmd[i]) {match=false;break;}
        if(match)return true;
    }
    for (const char *prefix : PREFIXES) {
        const size_t length = strlen(prefix);
        if (packet->decoded.payload.size < length)
            continue;
        bool matches = true;
        for (size_t i = 0; i < length; ++i) {
            if (std::toupper(static_cast<unsigned char>(text[i])) != prefix[i]) {
                matches = false;
                break;
            }
        }
        if (matches)
            return true;
    }
    // Bare station-name OFF also counts as a short direct-message control.
    size_t end = packet->decoded.payload.size;
    while (end && std::isspace(static_cast<unsigned char>(text[end - 1])))
        --end;
    return end >= 4 && text[end - 4] == ' ' &&
           std::toupper(static_cast<unsigned char>(text[end - 3])) == 'O' &&
           std::toupper(static_cast<unsigned char>(text[end - 2])) == 'F' &&
           std::toupper(static_cast<unsigned char>(text[end - 1])) == 'F';
}

bool isGatewayControlDm(const meshtastic_MeshPacket *packet, uint32_t gateway)
{
    // Meshtastic may present a decrypted direct DM on channel 0 or 1,
    // depending on the sender's PKI/channel configuration. The destination
    // and command prefix are the control boundary; a remote station's own
    // outgoing DM must not be mistaken for a command addressed to us.
    return packet != nullptr && packet->to == gateway &&
           getFrom(packet) != 0 && getFrom(packet) != gateway &&
           (packet->channel == 0 || packet->channel == 1) &&
           gatewayControlPrefix(packet);
}
} // namespace

HoboHttpGatewayModule *hoboHttpGatewayModule = nullptr;

HoboHttpGatewayModule::HoboHttpGatewayModule()
    : MeshModule("cca_sensor_http_gateway"),
      concurrency::OSThread("cca_sensor_http_gateway"),
      uploadQueue(UPLOAD_QUEUE_SIZE), cloudQueue(UPLOAD_QUEUE_SIZE)
{
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
    isPromiscuous=true;
    flBoot=millis();
    {Preferences p;if(p.begin("fl_force_poll",true)){flForceRevision=p.getUInt("revision",0);p.end();}}
    setInterval(100);
    LOG_INFO("Fishlake Sentinel Gateway V2: cloud-managed registry");
    return;
#endif

    isPromiscuous = true;
    uploadQueue.setReader(this);
    Preferences saved;
    bool migrateLegacyPolls = false;
    bool resetForV9OptIn = true;
    bool applyV9ClockPresets = true;
    if (saved.begin("cca_cc01", true)) {
        cc01WaterEnabled = saved.getBool("water", false);
        cc01HoboEnabled = saved.getBool("hobo", false);
        cc01FastMode = saved.getBool("fast", false);
        cc01AdminNode = saved.getUInt("admin", 0);
        cc01ConfigVersion = saved.getUInt("version", 0);
        cc01IntervalOverrideMinutes = saved.getUShort("cc01_interval", 0);
        mathesonIntervalMinutes = saved.getUShort("matheson_interval", 60);
        migrateLegacyPolls = !saved.getBool("v8_fallback", false);
        resetForV9OptIn = !saved.getBool("v9_optin", false);
        applyV9ClockPresets = !saved.getBool("v9clk_preset", false);
        autoFallback.enabled = saved.getBool("auto_dm_on", false);
        autoFallback.pausedMask = saved.getUShort("auto_dm_mask", cca_auto_fallback::Policy::ALL_MASK) & cca_auto_fallback::Policy::ALL_MASK;
        // One compact, version-tolerant blob for per-stream interval values.
        const size_t savedIntervalsBytes = saved.getBytesLength("auto_dm_int");
        const size_t currentIntervalsBytes = sizeof(autoFallback.intervalOverridesMinutes);
        const size_t legacyIntervalsBytes = 11 * sizeof(uint16_t);
        const size_t priorIntervalsBytes = 12 * sizeof(uint16_t);
        if (savedIntervalsBytes == currentIntervalsBytes || savedIntervalsBytes == priorIntervalsBytes || savedIntervalsBytes == legacyIntervalsBytes) {
            saved.getBytes("auto_dm_int", autoFallback.intervalOverridesMinutes.data(), savedIntervalsBytes);
            autoFallback.sanitizeIntervals();
        }
        // Existing slot 3 remains replacement Mill Creek. Its pH watch adopts
        // the same saved interval and enable state; new CV2 stays opt-in.
        if (savedIntervalsBytes != currentIntervalsBytes) {
            autoFallback.intervalOverridesMinutes[12] = autoFallback.intervalOverridesMinutes[3];
            if ((autoFallback.pausedMask & (1U << 3)) == 0) autoFallback.pausedMask &= static_cast<uint16_t>(~(1U << 12));
            if (savedIntervalsBytes == legacyIntervalsBytes)
            autoFallback.setNodeEnabled(CASTLE_VALLEY1_NODE, false);
            autoFallback.setNodeEnabled(1439303287UL, false);
        }
        for (uint8_t i = 0; i < CONFIGURED_POLL_PERSISTENT_SLOTS; ++i) {
            char key[18] = {};
            snprintf(key, sizeof(key), "poll%u_node", i);
            configuredPolls[i].node = saved.getUInt(key, 0);
            snprintf(key, sizeof(key), "poll%u_interval", i);
            configuredPolls[i].intervalMinutes = saved.getUShort(key, 0);
            snprintf(key, sizeof(key), "poll%u_mode", i);
            const uint8_t mode = saved.getUChar(key, 0);
            configuredPolls[i].mode = mode <= static_cast<uint8_t>(ConfiguredPollMode::Both)
                ? static_cast<ConfiguredPollMode>(mode) : ConfiguredPollMode::Read;
        }
        saved.end();
    }
    // V7 recurring manual schedules would defeat V8 auto-only fallback.
    // Retire them exactly once while keeping all credentials and station data.
    if (migrateLegacyPolls) {
        Preferences clean;
        if (clean.begin("cca_cc01", false)) {
            for (uint8_t i = 0; i < CONFIGURED_POLL_PERSISTENT_SLOTS; ++i) {
                char key[18] = {};
                snprintf(key, sizeof(key), "poll%u_node", i);
                clean.putUInt(key, 0);
                snprintf(key, sizeof(key), "poll%u_interval", i);
                clean.putUShort(key, 0);
            }
            clean.putBool("v8_fallback", true);
            clean.end();
        }
        for (uint8_t i = 0; i < CONFIGURED_POLL_PERSISTENT_SLOTS; ++i)
            configuredPolls[i] = ConfiguredPoll{};
    }
    // First V9 boot: no station may inherit V8's broad polling configuration.
    // Preserve unrelated NVS, LoRa credentials, and station identity.
    if (resetForV9OptIn) {
        autoFallback.pauseAll();
        autoFallback.intervalOverridesMinutes.fill(0);
        cc01WaterEnabled = false;
        cc01HoboEnabled = false;
        for (auto &poll : configuredPolls) poll = ConfiguredPoll{};
        configuredPollActive = -1;
        Preferences clean;
        if (clean.begin("cca_cc01", false)) {
            clean.putBool("v9_optin", true);
            clean.putBool("auto_dm_on", false);
            clean.putUShort("auto_dm_mask", cca_auto_fallback::Policy::ALL_MASK);
            clean.putBytes("auto_dm_int", autoFallback.intervalOverridesMinutes.data(),
                           sizeof(autoFallback.intervalOverridesMinutes));
            clean.putBool("water", false);
            clean.putBool("hobo", false);
            for (uint8_t i = 0; i < CONFIGURED_POLL_PERSISTENT_SLOTS; ++i) {
                char key[18] = {};
                snprintf(key, sizeof(key), "poll%u_node", i);
                clean.putUInt(key, 0);
                snprintf(key, sizeof(key), "poll%u_interval", i);
                clean.putUShort(key, 0);
            }
            clean.end();
        }
        LOG_INFO("CCA V9 opt-in migration: all automatic DM polling disabled");
    }
    // V9 clock presets (once per device on upgrade): five selected monitored
    // stations ON at 60-minute cadence; ALL others OFF. Operator DMs made
    // after this boot survive normal reboots and are never overwritten.
    if (applyV9ClockPresets) {
        autoFallback.pauseAll();
        autoFallback.enabled = true;
        autoFallback.intervalOverridesMinutes.fill(0);
        static constexpr uint32_t INITIAL_NODES[] = {
            1577197109UL, // Fishlake Hightop
            1252758033UL, // Mill Creek
            1949224949UL, // Pack Creek (stage and HOBO)
            2004386937UL, // Matheson
            2425602407UL  // Cottonwood Relay
        };
        for (const uint32_t node : INITIAL_NODES) {
            autoFallback.setNodeEnabled(node, true);
            autoFallback.armNode(node, millis());
        }
        missingAutoRescue.clearPending();
        for (auto &poll : configuredPolls) poll = ConfiguredPoll{};
        configuredPollActive = -1;
        Preferences clean;
        if (clean.begin("cca_cc01", false)) {
            clean.putBool("auto_dm_on", true);
            clean.putUShort("auto_dm_mask", autoFallback.pausedMask);
            clean.putBytes("auto_dm_int", autoFallback.intervalOverridesMinutes.data(),
                           sizeof(autoFallback.intervalOverridesMinutes));
            for (uint8_t i = 0; i < CONFIGURED_POLL_PERSISTENT_SLOTS; ++i) {
                char key[18] = {};
                snprintf(key, sizeof(key), "poll%u_node", i);
                clean.putUInt(key, 0);
                snprintf(key, sizeof(key), "poll%u_interval", i);
                clean.putUShort(key, 0);
            }
            // Mark successful writes last, so a partial migration can retry.
            clean.putBool("v9clk_preset", true);
            clean.end();
        }
        LOG_INFO("CCA V9 clock presets: Fishlake, Mill, Pack, Matheson, Cottonwood Relay ON at 60m; all others OFF");
    }
    setInterval(1000);
    LOG_INFO("CCA V9 gateway: passive automatic telemetry forwarding -> %s", HOBO_HTTP_GATEWAY_URL);
#if HOBO_HTTP_GATEWAY_FAVORITES_ONLY
    LOG_INFO("CCA clean gateway: favorite-nodes-only filtering enabled");
#endif
}

bool HoboHttpGatewayModule::wantPacket(const meshtastic_MeshPacket *p)
{
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
    return flWant(p);
#endif

    if (p == nullptr || p->which_payload_variant != meshtastic_MeshPacket_decoded_tag)
        return false;
    // Decode only CC01's LongFast DMs addressed to Heltec; never ingest chat.
    if (p->decoded.portnum == meshtastic_PortNum_TEXT_MESSAGE_APP) {
        // Meshtastic PKI DMs are decrypted with channel index 0, even if the
        // sender requested our LongFast channel 1. V6 rejected every such
        // valid CC01 reply before the DM parser could run.
        if (nodeDB == nullptr)
            return false;
        const bool addressedToUs = getFrom(p) == CC01_NODE && p->to == nodeDB->getNodeNum();
        const bool mathesonReply = getFrom(p) == MATHESON_NODE && p->to == nodeDB->getNodeNum() &&
            (p->pki_encrypted ? p->channel == 0 : p->channel == CC01_LONGFAST_CHANNEL);
        const bool configuredReply = isConfiguredPollReply(getFrom(p)) && p->to == nodeDB->getNodeNum() &&
            (p->pki_encrypted ? p->channel == 0 : p->channel == CC01_LONGFAST_CHANNEL);
        if (isGatewayControlDm(p, nodeDB->getNodeNum()))
            return true;
        const bool accepted = cca_cc01_dm::isCc01Reply(getFrom(p), p->to, nodeDB->getNodeNum(),
                                                       p->channel, p->pki_encrypted);
        if (addressedToUs && !accepted) {
            ++cc01Filtered;
            LOG_WARN("CCA CC01 DM poll: ignored reply on unexpected channel %u, PKI=%u",
                     static_cast<unsigned>(p->channel), static_cast<unsigned>(p->pki_encrypted));
        }
        // Unsolicited manual READ replies (sent through the Heltec chat UI)
        // aren't tracked by the internal poll scheduler. Admit known stations
        // only when the response is addressed to this gateway and on the
        // expected decoded PKI/LongFast channel. The handler validates payload.
        const bool manualSensorReply = autoFallback.isKnownNode(getFrom(p)) &&
            p->to == nodeDB->getNodeNum() &&
            (p->pki_encrypted ? p->channel == 0 : p->channel == CC01_LONGFAST_CHANNEL);
        return accepted || mathesonReply || configuredReply || manualSensorReply;
    }
    if (p->decoded.portnum != meshtastic_PortNum_PRIVATE_APP &&
        p->decoded.portnum != meshtastic_PortNum_TELEMETRY_APP)
        return false;

    const uint32_t from = getFrom(p);
    if (nodeDB == nullptr || from == 0 || from == nodeDB->getNodeNum())
        return false;

    // Drop unrelated mesh traffic before queueing or opening an HTTPS connection.
    // Heltec Home is handled locally via queueLocal*(); its self packets are rejected above.
    // IDs only: public station names and sensor labels are assigned by Vercel.
    if (from != CASTLE_VALLEY1_NODE && from != REVIVED_NODE && from != FISHLAKE_NODE &&
        from != SWELL_NODE && from != HELTEC_HOME_NODE && from != MOAB_NODE &&
        from != MINI_ME_NODE && from != MATHESON_NODE && from != CLIFF_SENSOR_NODE &&
        from != CC01_NODE && from != CC02_NODE && from != MILL_CREEK_NODE &&
        from != SEED_RELAY_1_NODE && from != COTTONWOOD_RELAY_2_NODE &&
        from != WHITEPINE_NODE && !CcaCloudRemote::isCloudNode(from))
        return false;
#if HOBO_HTTP_GATEWAY_FAVORITES_ONLY
    if (!nodeDB->isFavorite(from))
        return false;
#endif
    return true;
}

bool HoboHttpGatewayModule::isDuplicate(const meshtastic_MeshPacket &mp)
{
    if (mp.id == 0)
        return false;
    const uint32_t from = getFrom(&mp);
    for (const auto &seen : seenPackets) {
        if (seen.from == from && seen.id == mp.id)
            return true;
    }
    seenPackets[seenPacketIndex] = {from, mp.id};
    seenPacketIndex = (seenPacketIndex + 1) % SEEN_PACKET_SLOTS;
    return false;
}

void HoboHttpGatewayModule::fillStationName(char *dest, size_t destSize, uint32_t from)
{
    if (dest == nullptr || destSize == 0)
        return;
    dest[0] = '\0';
    const meshtastic_NodeInfoLite *node = nodeDB ? nodeDB->getMeshNode(from) : nullptr;
    if (node != nullptr && node->has_user) {
        const size_t sourceLength = strnlen(node->user.long_name, sizeof(node->user.long_name));
        if (sourceLength > 0) {
            const size_t copyLength = sourceLength >= destSize ? destSize - 1 : sourceLength;
            memcpy(dest, node->user.long_name, copyLength);
            dest[copyLength] = '\0';
            return;
        }
    }
    snprintf(dest, destSize, "Node %08lx", static_cast<unsigned long>(from));
}

void HoboHttpGatewayModule::fillCommon(UploadJob &job, const meshtastic_MeshPacket &mp)
{
    job.retries = 0;
    job.packetId = mp.id;
    job.from = getFrom(&mp);
    job.cloudOnly = CcaCloudRemote::isCloudNode(job.from);
    job.timestamp = getTime();
    job.channel = mp.channel;
    job.hopStart = mp.hop_start;
    job.hopLimit = mp.hop_limit;
    job.relayNode = mp.relay_node;
    int rssi = mp.rx_rssi;
    if (rssi > 0)
        rssi -= 200;
    job.rssi = static_cast<int16_t>(rssi);
    job.snr = mp.rx_snr;
    fillStationName(job.stationName, sizeof(job.stationName), job.from);
}

void HoboHttpGatewayModule::fillLocalCommon(UploadJob &job, uint16_t sequence)
{
    job.retries = 0;
    job.packetId = 0xCC000000UL | (++localPacketCounter & 0x00FFFFFFUL);
    job.from = nodeDB ? nodeDB->getNodeNum() : 0;
    job.cloudOnly = false;
    job.timestamp = getTime();
    job.sequence = sequence;
    job.localBleSensor = true;
    fillStationName(job.stationName, sizeof(job.stationName), job.from);
}

bool HoboHttpGatewayModule::queueLocalEnvironment(float temperatureC, const char *loggerModel, const char *loggerMac,
                                                   int8_t bleRssi, uint16_t sequence)
{
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
    return false;
#endif

    UploadJob job = {};
    job.type = JobType::ENVIRONMENT;
    fillLocalCommon(job, sequence);
    job.temperatureC = temperatureC;
    job.bleRssi = bleRssi;
    snprintf(job.loggerMac, sizeof(job.loggerMac), "%s", loggerMac ? loggerMac : "");
    snprintf(job.loggerModel, sizeof(job.loggerModel), "%s", loggerModel ? loggerModel : "HOBO");

    if (!(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job, 0)) {
        LOG_WARN("CCA clean gateway: upload queue full; dropped local HOBO temperature sequence=%u", sequence);
        return false;
    }
    LOG_INFO("CCA clean gateway: queued local HOBO temperature %.2f C sequence=%u", temperatureC, sequence);
    setIntervalFromNow(0);
    return true;
}

bool HoboHttpGatewayModule::queueLocalMX2001(float waterLevelFt, float temperatureF, float temperatureC,
                                              uint16_t temperatureRaw, const char *loggerMac, int8_t bleRssi,
                                              uint16_t sequence)
{
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
    return false;
#endif

    UploadJob job = {};
    job.type = JobType::MX2001;
    fillLocalCommon(job, sequence);
    job.waterLevelFt = waterLevelFt;
    job.temperatureF = temperatureF;
    job.temperatureC = temperatureC;
    job.temperatureRaw = temperatureRaw;
    job.bleRssi = bleRssi;
    snprintf(job.loggerMac, sizeof(job.loggerMac), "%s", loggerMac ? loggerMac : "");
    snprintf(job.loggerModel, sizeof(job.loggerModel), "MX2001");

    if (!(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job, 0)) {
        LOG_WARN("CCA clean gateway: upload queue full; dropped local MX2001 sequence=%u", sequence);
        return false;
    }
    LOG_INFO("CCA clean gateway: queued local MX2001 sequence=%u", sequence);
    setIntervalFromNow(0);
    return true;
}

bool HoboHttpGatewayModule::enqueueMX2001(const meshtastic_MeshPacket &mp)
{
    const uint8_t *payload = mp.decoded.payload.bytes;
    const size_t n = mp.decoded.payload.size;
    // Preserve V1 19-byte tenths from deployed radios. V2 carries hundredths
    // in 21 bytes, with a signed 32-bit stage to avoid 327.67 ft overflow.
    if (n != 19 && n != 21)
        return false;
    if (payload[0] != 'M' || payload[1] != 'X' ||
        !((payload[2] == 1 && n == 19) || (payload[2] == 2 && n == 21)))
        return false;

    UploadJob job = {};
    job.type = JobType::MX2001;
    fillCommon(job, mp);
    job.sequence = readLE16(&payload[4]);
    if (n == 21) {
        const uint32_t rawStage = static_cast<uint32_t>(payload[6]) |
                                  (static_cast<uint32_t>(payload[7]) << 8) |
                                  (static_cast<uint32_t>(payload[8]) << 16) |
                                  (static_cast<uint32_t>(payload[9]) << 24);
        const int32_t stageHundredths = static_cast<int32_t>(rawStage);
        const int16_t temperatureHundredthsF = readLE16Signed(&payload[10]);
        job.temperatureRaw = readLE16(&payload[12]);
        job.waterLevelFt = stageHundredths / 100.0f;
        job.temperatureF = temperatureHundredthsF / 100.0f;
        job.bleRssi = static_cast<int8_t>(payload[20]);
        snprintf(job.loggerMac, sizeof(job.loggerMac), "%02X:%02X:%02X:%02X:%02X:%02X",
                 payload[14], payload[15], payload[16], payload[17], payload[18], payload[19]);
    } else {
        const int16_t stageTenths = readLE16Signed(&payload[6]);
        const int16_t temperatureTenthsF = readLE16Signed(&payload[8]);
        job.temperatureRaw = readLE16(&payload[10]);
        job.waterLevelFt = stageTenths / 10.0f;
        job.temperatureF = temperatureTenthsF / 10.0f;
        job.bleRssi = static_cast<int8_t>(payload[18]);
        snprintf(job.loggerMac, sizeof(job.loggerMac), "%02X:%02X:%02X:%02X:%02X:%02X",
                 payload[12], payload[13], payload[14], payload[15], payload[16], payload[17]);
    }
    job.temperatureC = (job.temperatureF - 32.0f) * (5.0f / 9.0f);
    snprintf(job.loggerModel, sizeof(job.loggerModel), "MX2001");

    if (!(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job, 0)) {
        LOG_WARN("CCA clean gateway: queue full; dropped remote MX2001 packet 0x%08lx",
                 static_cast<unsigned long>(mp.id));
        return false;
    }
    noteAutomaticSensor(job.from, cca_auto_fallback::Kind::Mx2001);
    LOG_INFO("CCA clean gateway: queued remote MX2001 from 0x%08lx", static_cast<unsigned long>(job.from));
    setIntervalFromNow(0);
    return true;
}

bool HoboHttpGatewayModule::enqueueMoisturePir(const meshtastic_MeshPacket &mp)
{
    if (mp.decoded.payload.size != 16)
        return false;
    const uint8_t *payload = mp.decoded.payload.bytes;
    if (payload[0] != 'R' || payload[1] != 'K' || payload[2] != 1)
        return false;

    UploadJob job = {};
    job.type = JobType::MOISTURE_PIR;
    fillCommon(job, mp);
    job.motionDetected = (payload[3] & 0x01) != 0;
    job.moistureAdc = readLE16(&payload[4]);
    job.moistureSensorMv = readLE16(&payload[6]);
    job.motionCount = readLE32(&payload[8]);
    job.batteryMv = readLE16(&payload[12]);
    job.batteryPercent = payload[14];

    if (!(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job, 0))
        return false;
    setIntervalFromNow(0);
    return true;
}


bool HoboHttpGatewayModule::enqueueSoil(const meshtastic_MeshPacket &mp)
{
    if (getFrom(&mp) != MATHESON_NODE)
        return false;
    // RAK SEN0308 v3 emits SM/version-1: percentage, ADC10 and LE16 sequence.
    // It also emits a standard moisture-only telemetry packet; forwarding this
    // signed raw packet alone avoids storing two observations for each sample.
    if (mp.decoded.payload.size != 8)
        return false;
    const uint8_t *payload = mp.decoded.payload.bytes;
    if (payload[0] != 'S' || payload[1] != 'M' || payload[2] != 1 || payload[3] > 100)
        return false;

    UploadJob job = {};
    job.type = JobType::SOIL;
    fillCommon(job, mp);
    job.soilMoisturePercent = payload[3];
    job.moistureAdc = readLE16(&payload[4]);
    job.sequence = readLE16(&payload[6]);
    if (!(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job, 0)) {
        LOG_WARN("CCA clean gateway: queue full; dropped soil packet from 0x%08lx",
                 static_cast<unsigned long>(job.from));
        return false;
    }
    LOG_INFO("CCA clean gateway: queued soil %u%% from 0x%08lx",
             static_cast<unsigned>(job.soilMoisturePercent), static_cast<unsigned long>(job.from));
    setIntervalFromNow(0);
    return true;
}

bool HoboHttpGatewayModule::enqueueWaterDistance(const meshtastic_MeshPacket &mp)
{
    const uint32_t from = getFrom(&mp);
    // Accept distance packets from the configured water-station IDs.
    if (from != SWELL_NODE && from != MINI_ME_NODE && from != CLIFF_SENSOR_NODE && from != CC01_NODE &&
        !CcaCloudRemote::isCloudNode(from))
        return false;
    // DistanceSensorModule v3 sends a 24-byte DS/version-1 water packet.
    if (mp.decoded.payload.size != 24)
        return false;
    const uint8_t *payload = mp.decoded.payload.bytes;
    if (payload[0] != 'D' || payload[1] != 'S' || payload[2] != 1 || payload[3] != 1)
        return false;

    UploadJob job = {};
    job.type = JobType::WATER_DISTANCE;
    fillCommon(job, mp);
    job.distanceSensorType = payload[4];
    job.distanceValid = (payload[5] & 0x01) != 0;
    job.stageCalibrated = (payload[5] & 0x02) != 0;
    job.sequence = readLE16(&payload[6]);
    job.distanceMm = readLE32(&payload[8]);
    job.stageMm = readLE32Signed(&payload[12]);
    job.sensorTimestamp = readLE32(&payload[20]);
    // Never convert an uncalibrated stage sentinel into a real water level.
    if (!job.distanceValid || !job.stageCalibrated || job.stageMm == INT32_MIN)
        job.stageCalibrated = false;

    if (from == CC01_NODE && job.stageCalibrated) {
        cc01HaveStage = true;
        cc01LastStageFt = job.stageMm / 304.8f;
        cc01LastStageMs = millis();
        const bool fast = cc01LastStageFt > 0.75f;
        if (fast != cc01FastMode) { cc01FastMode = fast; persistCc01Settings(); }
    }
    if (!(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job, 0)) {
        LOG_WARN("CCA clean gateway: queue full; dropped water-distance packet from 0x%08lx",
                 static_cast<unsigned long>(job.from));
        return false;
    }
    if (job.stageCalibrated)
        noteAutomaticSensor(job.from, cca_auto_fallback::Kind::Water);
    LOG_INFO("CCA clean gateway: queued water-distance from 0x%08lx stage_valid=%s",
             static_cast<unsigned long>(job.from), job.stageCalibrated ? "YES" : "NO");
    setIntervalFromNow(0);
    return true;
}

bool HoboHttpGatewayModule::enqueueWaterQuality(const meshtastic_MeshPacket &mp)
{
    const uint32_t from=getFrom(&mp);
    // Match the existing DS1 water allowlist; DQ never changes fallback or legacy routing.
    if (from != SWELL_NODE && from != MINI_ME_NODE && from != CLIFF_SENSOR_NODE && from != CC01_NODE &&
        !CcaCloudRemote::isCloudNode(from))
        return false;
    cca_water_quality::View view;
    if (!cca_water_quality::parse(mp.decoded.payload.bytes,mp.decoded.payload.size,view))
        return false;
    // Reserve at least eight cloud queue slots for ordinary observations.
    if (cloudQueue.numUsed() >= UPLOAD_QUEUE_SIZE-8) {
        LOG_WARN("CCA V15: DQ companion dropped to protect ordinary telemetry");
        return false;
    }
    UploadJob job={};
    job.type=JobType::WATER_QUALITY;
    fillCommon(job,mp);
    job.cloudOnly=true;
    job.qualitySize=static_cast<uint8_t>(mp.decoded.payload.size);
    memcpy(job.qualityBytes,mp.decoded.payload.bytes,job.qualitySize);
    if (!cloudQueue.enqueue(job,0)) return false;
    setIntervalFromNow(0);
    return true;
}

bool HoboHttpGatewayModule::enqueueMX2501(const meshtastic_MeshPacket &mp)
{
    const uint32_t from=getFrom(&mp);
    if (from != SWELL_NODE && from != MINI_ME_NODE && from != CLIFF_SENSOR_NODE && from != CC01_NODE && from != MILL_CREEK_NODE && from != CASTLE_VALLEY1_NODE && from != SEED_RELAY_1_NODE &&
        !CcaCloudRemote::isCloudNode(from))
        return false;
    cca_ph1::Reading v;
    if (!cca_ph1::parse(mp.decoded.payload.bytes,mp.decoded.payload.size,v)) return false;
    // Watershed pH, including Castle Valley 3, follows the same native/Neon path.
    const bool watershedPH = from == SWELL_NODE || from == MILL_CREEK_NODE || from == CASTLE_VALLEY1_NODE || from == SEED_RELAY_1_NODE;
    if (!watershedPH && cloudQueue.numUsed() >= UPLOAD_QUEUE_SIZE-8) return false;
    UploadJob job={};
    job.type=JobType::MX2501;
    fillCommon(job,mp);
    job.cloudOnly=!watershedPH;
    job.phReading=v;
    if (!(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job,0)) return false;
    noteAutomaticSensor(from, cca_auto_fallback::Kind::Mx2501);
    setIntervalFromNow(0);
    return true;
}

bool HoboHttpGatewayModule::enqueueEnvironment(const meshtastic_MeshPacket &mp)
{
    meshtastic_Telemetry decoded = meshtastic_Telemetry_init_zero;
    if (!pb_decode_from_bytes(mp.decoded.payload.bytes, mp.decoded.payload.size,
                              &meshtastic_Telemetry_msg, &decoded))
        return false;
    if (decoded.which_variant != meshtastic_Telemetry_environment_metrics_tag ||
        !decoded.variant.environment_metrics.has_temperature)
        return false;

    UploadJob job = {};
    job.type = JobType::ENVIRONMENT;
    fillCommon(job, mp);
    job.temperatureC = decoded.variant.environment_metrics.temperature;

    if (!(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job, 0)) {
        LOG_WARN("CCA clean gateway: queue full; dropped environment packet 0x%08lx",
                 static_cast<unsigned long>(mp.id));
        return false;
    }
    noteAutomaticSensor(job.from, cca_auto_fallback::Kind::Temperature);
    LOG_INFO("CCA clean gateway: queued temperature %.2f C from 0x%08lx",
             job.temperatureC, static_cast<unsigned long>(job.from));
    setIntervalFromNow(0);
    return true;
}

bool HoboHttpGatewayModule::enqueueDevice(const meshtastic_MeshPacket &mp)
{
    meshtastic_Telemetry decoded = meshtastic_Telemetry_init_zero;
    if (!pb_decode_from_bytes(mp.decoded.payload.bytes, mp.decoded.payload.size,
                              &meshtastic_Telemetry_msg, &decoded))
        return false;
    if (decoded.which_variant != meshtastic_Telemetry_device_metrics_tag)
        return false;

    const auto &device = decoded.variant.device_metrics;
    if (!device.has_battery_level && !device.has_voltage)
        return false;

    UploadJob job = {};
    job.type = JobType::DEVICE;
    fillCommon(job, mp);
    job.hasDeviceBatteryLevel = device.has_battery_level;
    job.hasDeviceVoltage = device.has_voltage;
    job.hasChannelUtilization = device.has_channel_utilization;
    job.hasAirUtilTx = device.has_air_util_tx;
    job.hasUptimeSeconds = device.has_uptime_seconds;
    job.deviceBatteryLevel = device.battery_level;
    job.deviceVoltage = device.voltage;
    job.channelUtilization = device.channel_utilization;
    job.airUtilTx = device.air_util_tx;
    job.uptimeSeconds = device.uptime_seconds;

    if (!(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job, 0))
        return false;
    setIntervalFromNow(0);
    return true;
}

ProcessMessage HoboHttpGatewayModule::handleReceived(const meshtastic_MeshPacket &mp)
{
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
    return flReceive(mp);
#endif

    if (isDuplicate(mp)) {
        if (mp.decoded.portnum == meshtastic_PortNum_TEXT_MESSAGE_APP)
            ++cc01Duplicates;
        return ProcessMessage::CONTINUE;
    }
    if (mp.decoded.portnum == meshtastic_PortNum_TEXT_MESSAGE_APP) {
        // A missed-auto fallback may target CC01 or Matheson too. Match its
        // active reply first, before the legacy station-specific parser.
        if (isGatewayControlDm(&mp, nodeDB->getNodeNum())) handleCc01ControlDm(mp);
        else if (isConfiguredPollReply(getFrom(&mp))) handleConfiguredPollReply(mp);
        else if (getFrom(&mp) == CC01_NODE) handleCc01Reply(mp);
        else if (getFrom(&mp) == MATHESON_NODE) handleMathesonReply(mp);
        else if (autoFallback.isKnownNode(getFrom(&mp))) handleManualSensorReply(mp);
        return ProcessMessage::CONTINUE;
    }

    if (mp.decoded.portnum == meshtastic_PortNum_PRIVATE_APP) {
        // Packet signatures are mutually exclusive; do not fall through when
        // an actual packet type is malformed or a queue is temporarily full.
        const uint8_t *p = mp.decoded.payload.bytes;
        const size_t n = mp.decoded.payload.size;
        if ((n == 19 || n == 21) && p[0] == 'M' && p[1] == 'X')
            enqueueMX2001(mp);
        else if (n == 8 && p[0] == 'S' && p[1] == 'M')
            enqueueSoil(mp);
        else if (n == 24 && p[0] == 'D' && p[1] == 'S')
            enqueueWaterDistance(mp);
        else if (n >= 2 && p[0] == 'D' && p[1] == 'Q')
            enqueueWaterQuality(mp);
        else if (n >= 2 && p[0] == 'P' && p[1] == 'H')
            enqueueMX2501(mp);
        else if (n == 16 && p[0] == 'R' && p[1] == 'K')
            enqueueMoisturePir(mp);
    } else if (mp.decoded.portnum == meshtastic_PortNum_TELEMETRY_APP) {
        if (!enqueueEnvironment(mp))
            enqueueDevice(mp);
    }
    return ProcessMessage::CONTINUE;
}

String HoboHttpGatewayModule::serializeJob(const UploadJob &job) const
{
    String body;
    body.reserve(1100);
    body += "{";
    if (job.type == JobType::MX2001)
        body += "\"type\":\"mx2001\"";
    else if (job.type == JobType::MOISTURE_PIR)
        body += "\"type\":\"rock_test\"";
    else if (job.type == JobType::DEVICE)
        body += "\"type\":\"device\"";
    else if (job.type == JobType::SOIL)
        body += "\"type\":\"soil\"";
    else if (job.type == JobType::WATER_DISTANCE)
        body += "\"type\":\"water_distance\"";
    else if (job.type == JobType::WATER_QUALITY)
        body += "\"type\":\"water_quality\"";
    else if (job.type == JobType::MX2501)
        body += "\"type\":\"mx2501\"";
    else if (job.type == JobType::AIR_QUALITY)
        body += "\"type\":\"air_quality\"";
    else
        body += "\"type\":\"telemetry\"";

    body += ",\"timestamp\":" + String(job.timestamp);
    body += ",\"from\":" + String(job.from);
    body += ",\"packet_id\":" + String(job.packetId);
    // Canonical station names live in cloud node-ID mapping, not Heltec firmware.
    body += ",\"payload\":{";

    if (job.type == JobType::MX2001) {
        body += "\"water_level_ft\":" + String(job.waterLevelFt, 3);
        body += ",\"temperature_f\":" + String(job.temperatureF, 3);
        body += ",\"temperature_c\":" + String(job.temperatureC, 3);
        if (!job.dmPollResult)
            body += ",\"temperature_raw\":" + String(job.temperatureRaw);
        body += ",\"logger_mac\":" + jsonQuoted(job.loggerMac);
        body += ",\"logger_model\":\"MX2001\"";
        if (!job.dmPollResult)
            body += ",\"sequence\":" + String(job.sequence);
        if (job.dmPollResult)
            body += ",\"source\":\"heltec_dm\"";
        body += ",\"ble_rssi_dbm\":" + String(job.bleRssi);
        if (job.localBleSensor)
            body += ",\"source\":\"heltec_ble\"";
    } else if (job.type == JobType::MOISTURE_PIR) {
        body += "\"rock_adc\":" + String(job.moistureAdc);
        body += ",\"rock_voltage_v\":" + String(job.moistureSensorMv / 1000.0f, 3);
        body += ",\"motion_detected\":";
        body += job.motionDetected ? "true" : "false";
        body += ",\"motion_count\":" + String(job.motionCount);
        body += ",\"battery_voltage_v\":" + String(job.batteryMv / 1000.0f, 3);
        body += ",\"battery_percent\":" + String(job.batteryPercent);
    } else if (job.type == JobType::SOIL) {
        body += "\"soil_moisture_percent\":" + String(job.soilMoisturePercent);
        body += ",\"soil_adc10\":" + String(job.moistureAdc);
        body += ",\"sequence\":" + String(job.sequence);
    } else if (job.type == JobType::WATER_DISTANCE) {
        body += "\"distance_valid\":";
        body += job.distanceValid ? "true" : "false";
        body += ",\"stage_calibrated\":";
        body += job.stageCalibrated ? "true" : "false";
        if (job.distanceValid)
            body += ",\"distance_mm\":" + String(job.distanceMm);
        if (job.stageCalibrated) {
            body += ",\"stage_mm\":" + String(job.stageMm);
            body += ",\"water_level_ft\":" + String(job.stageMm / 304.8f, 3);
        }
        body += ",\"sensor_type\":" + String(job.distanceSensorType);
        if (!job.dmPollResult)
            body += ",\"sequence\":" + String(job.sequence);
        if (job.dmPollResult)
            body += ",\"source\":\"heltec_dm\"";
        if (job.sensorTimestamp)
            body += ",\"sensor_timestamp\":" + String(job.sensorTimestamp);
    } else if (job.type == JobType::AIR_QUALITY) {
        body += "\"source\":\"heltec_wired\"";
        if(job.aqMask&1) {
            body += ",\"pm1_ug_m3\":" + String(job.aqPm.pm1);
            body += ",\"pm25_ug_m3\":" + String(job.aqPm.pm25);
            body += ",\"pm10_ug_m3\":" + String(job.aqPm.pm10);
            const char *keys[]={",\"particles_03_per_01l\":",",\"particles_05_per_01l\":",",\"particles_10_per_01l\":",",\"particles_25_per_01l\":",",\"particles_50_per_01l\":",",\"particles_100_per_01l\":"};
            for(unsigned i=0;i<6;++i)body += String(keys[i])+String(job.aqPm.counts[i]);
        }
        if(job.aqMask&2) {
            body += ",\"temperature_c\":" + String(job.aqTemp,2);
            body += ",\"relative_humidity\":" + String(job.aqHumidity,2);
        }
    } else if (job.type == JobType::MX2501) {
        const auto &v=job.phReading;
        char mac[18];
        snprintf(mac,sizeof(mac),"%02X:%02X:%02X:%02X:%02X:%02X",v.mac[0],v.mac[1],v.mac[2],v.mac[3],v.mac[4],v.mac[5]);
        body += "\"protocol\":1,\"logger_model\":\"MX2501\",\"logger_mac\":" + jsonQuoted(mac);
        body += ",\"ph\":" + String(v.ph,4);
        body += ",\"temperature_c\":" + String(v.temperatureC,3);
        body += ",\"electrode_mv\":" + String(v.electrodeMv,3);
        body += ",\"sequence\":" + String(v.sequence);
        if(job.dmPollResult) body += ",\"source\":\"heltec_dm\"";
    } else if (job.type == JobType::WATER_QUALITY) {
        cca_water_quality::View v;
        if (cca_water_quality::parse(job.qualityBytes,job.qualitySize,v)) {
            body += "\"protocol\":1,\"state\":" + String(v.state());
            body += ",\"suspect\":"; body += v.suspect()?"true":"false";
            body += ",\"sequence\":" + String(v.sequence());
            body += ",\"missed\":" + String(v.missed());
            body += ",\"offset\":" + String(v.offset());
            body += ",\"total\":" + String(v.total());
            body += ",\"peak_distance_mm\":"; body += v.peak()==65535?String("null"):String(v.peak());
            body += ",\"peak_timestamp\":"; body += v.peakUtc()?String(v.peakUtc()):String("null");
            body += ",\"points\":[";
            for (uint8_t i=0;i<v.count();++i) {
                const auto p=v.point(i);
                if(i) body += ',';
                body += "{\"timestamp\":";body += p.utc?String(p.utc):String("null");
                body += ",\"distance_mm\":" + String(p.distance);
                body += ",\"spread_mm\":" + String(p.spread);
                body += ",\"mad_mm\":" + String(p.mad);
                body += ",\"quality\":" + String(p.quality) + "}";
            }
            body += "]";
        }
    } else if (job.type == JobType::DEVICE) {
        bool first = true;
        if (job.hasDeviceBatteryLevel) {
            body += "\"battery_level\":" + String(job.deviceBatteryLevel);
            first = false;
        }
        if (job.hasDeviceVoltage) {
            if (!first) body += ',';
            body += "\"voltage\":" + String(job.deviceVoltage, 3);
            first = false;
        }
        if (job.hasChannelUtilization) {
            if (!first) body += ',';
            body += "\"channel_utilization\":" + String(job.channelUtilization, 3);
            first = false;
        }
        if (job.hasAirUtilTx) {
            if (!first) body += ',';
            body += "\"air_util_tx\":" + String(job.airUtilTx, 3);
            first = false;
        }
        if (job.hasUptimeSeconds) {
            if (!first) body += ',';
            body += "\"uptime_seconds\":" + String(job.uptimeSeconds);
        }
    } else {
        body += "\"temperature\":" + String(job.temperatureC, 3);
        body += ",\"temperature_c\":" + String(job.temperatureC, 3);
        if (job.dmPollResult) body += ",\"source\":\"heltec_dm\"";
        if (job.localBleSensor) {
            body += ",\"logger_model\":" + jsonQuoted(job.loggerModel);
            body += ",\"logger_mac\":" + jsonQuoted(job.loggerMac);
            body += ",\"ble_rssi_dbm\":" + String(job.bleRssi);
            body += ",\"sequence\":" + String(job.sequence);
            body += ",\"source\":\"heltec_ble\"";
        }
    }

    body += "},\"radio\":{";
    body += "\"rssi\":" + String(job.rssi);
    body += ",\"snr\":" + String(job.snr, 2);
    body += ",\"hop_start\":" + String(job.hopStart);
    body += ",\"hop_limit\":" + String(job.hopLimit);
    body += ",\"hops_away\":" + String(hopsAway(job.hopStart, job.hopLimit));
    body += ",\"relay_node\":" + String(job.relayNode);
    body += ",\"channel\":" + String(job.channel);
    body += ",\"gateway\":" + jsonQuoted(HOBO_HTTP_GATEWAY_NAME);
    body += "}";
#if defined(HELTEC_V4)
    extern String ccaHeltecGatewaySupervisorJson();
    body += ",\"supervisor\":" + ccaHeltecGatewaySupervisorJson();
#endif
    body += "}";
    return body;
}

bool HoboHttpGatewayModule::upload(const UploadJob &job)
{
    if (!WiFi.isConnected())
        return false;
    if (strlen(HOBO_HTTP_GATEWAY_INGEST_KEY) == 0) {
        LOG_ERROR("CCA clean gateway: INGEST_KEY is empty");
        return false;
    }

#if defined(HELTEC_V4)
    CcaV13UploadOp operation(job.cloudOnly); // Survives a TASK_WDT as SENSOR_UPLOAD_TLS.
#endif
#if defined(HELTEC_V4)
    CcaTlsMemory::Client client(operation.memory);
#else
    WiFiClientSecure client;
#endif
    client.setInsecure();
    client.setHandshakeTimeout(12);
    HTTPClient http;
    http.setConnectTimeout(12000);
    http.setTimeout(12000);
    const bool cloudOnly = job.cloudOnly;
    const String destination = cloudOnly ? String(CCA_CLOUD_URL) + "/v10/ingest" : String(HOBO_HTTP_GATEWAY_URL);
    if (!http.begin(client, destination)) {
        LOG_WARN("CCA clean gateway: could not initialize HTTPS request");
        return false;
    }

    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-Ingest-Key", HOBO_HTTP_GATEWAY_INGEST_KEY);
    http.addHeader("User-Agent", "cca-heltec-clean-gateway/1.0");

    const String body = serializeJob(job);
    ++healthPostAttempts;
    const int status = http.POST(body);
#if defined(HELTEC_V4)
    operation.memory.response(status, client);
#endif
    lastHttpStatus = status;
#if defined(HELTEC_V4)
    CcaCloudRemote::recordUploadResponse(cloudOnly, status);
#endif
    lastHttpAttemptMs = millis();
    if (job.dmPollResult) {
        ++cc01UploadAttempts;
        cc01LastHttpStatus = status;
        cc01LastUploadPacket = job.packetId;
        cc01LastUploadMs = millis();
    }
    if (status >= 200 && status < 300) {
        consecutiveHttpTransportFailures = 0;
        lastHttpError[0] = '\0';
        ++uploadedJobs;
        if (job.dmPollResult)
            ++cc01Uploaded;
        LOG_INFO("CCA clean gateway: cloud accepted packet 0x%08lx type=%u HTTP=%d",
                 static_cast<unsigned long>(job.packetId), static_cast<unsigned>(job.type), status);
        http.end();
        return true;
    }

    if (status > 0) {
        consecutiveHttpTransportFailures = 0;
        lastHttpError[0] = '\0';
        const String response = http.getString();
        LOG_WARN("CCA clean gateway: HTTP %d: %.160s", status, response.c_str());
    } else {
        const String error = http.errorToString(status);
        snprintf(lastHttpError, sizeof(lastHttpError), "%s", error.c_str());
        if (consecutiveHttpTransportFailures < UINT8_MAX)
            ++consecutiveHttpTransportFailures;
        LOG_WARN("CCA clean gateway: POST failed: %s (consecutive transport failures: %u)", error.c_str(),
                 static_cast<unsigned>(consecutiveHttpTransportFailures));
#if !defined(HELTEC_V4)
        if (consecutiveHttpTransportFailures >= HTTPS_TRANSPORT_RECOVERY_FAILURES) {
            LOG_WARN("CCA clean gateway: reconnecting WiFi after HTTPS transport failures");
            WiFi.disconnect(false);
            WiFi.reconnect();
            lastWifiRecoveryMs = millis();
            ++wifiRecoveryCount;
            consecutiveHttpTransportFailures = 0;
        }
#endif
    }
    http.end();
    return false;
}

String HoboHttpGatewayModule::autoDmSnapshotJson() const
{
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
    return flStatus();
#endif

    // This is actual runtime state, not the desired Cloudflare override list.
    // No dynamic modification of station policies or recurring DM schedules.
    String json;
    json.reserve(2600);
    json += "{\"schema\":2,\"global_enabled\":";
    json += autoFallback.enabled ? "true" : "false";
    json += ",\"minimum_missing_minutes\":null,\"trigger\":\"missed_tx\",\"clock_aligned\":false,\"clock_synchronized\":";
    json += getValidTime(RTCQualityFromNet) ? "true" : "false";
    json += ",\"watches\":[";
    const uint32_t now = millis();
    for (size_t i = 0; i < autoFallback.watches.size(); ++i) {
        const auto &w = autoFallback.watches[i];
        if (i) json += ',';
        json += "{\"node\":" + String(w.node);
        json += ",\"kind\":" + String(static_cast<uint8_t>(w.kind));
        json += ",\"enabled\":" + String(autoFallback.isEnabled(i) ? "true" : "false");
        json += ",\"interval_minutes\":" + String(autoFallback.intervalMinutes(i));
        json += ",\"custom_interval\":" + String(autoFallback.nodeHasIntervalOverride(w.node) ? "true" : "false");
        json += ",\"last_auto_age_seconds\":" + (w.lastAutoMs ? String((now - w.lastAutoMs) / 1000UL) : String("null"));
        json += ",\"last_request_age_seconds\":" + (w.attempted ? String((now - w.lastAttemptMs) / 1000UL) : String("null"));
        json += ",\"last_reply_age_seconds\":" + (recentDmValid[i] ? String((now-recentDmMs[i])/1000UL) : String("null"));
        json += '}';
    }
    json += "],\"schedule_revision\":" + String(scheduleState.revision);
    json += ",\"schedule_dirty\":" + String(scheduleState.dirty ? "true" : "false");
    json += ",\"schedule_conflict\":" + String(scheduleConflict ? "true" : "false");
    json += ",\"schedule_storage_error\":" + String(scheduleStorageError ? "true" : "false");
    json += ",\"configured_polls\":[";
    for (size_t i = 0; i < CONFIGURED_POLL_PERSISTENT_SLOTS; ++i) {
        if (i) json += ',';
        const auto &p = configuredPolls[i];
        json += "{\"node\":" + String(p.node);
        json += ",\"interval_minutes\":" + String(p.intervalMinutes);
        json += ",\"mode\":" + String(static_cast<uint8_t>(p.mode));
        json += ",\"success_mask\":" + String(p.successMask);
        json += ",\"requested_mask\":" + String(cca_v14_schedule::mask(static_cast<uint8_t>(p.mode)));
        json += ",\"last_request_age_seconds\":" + (p.requestMs ? String((now-p.requestMs)/1000UL) : String("null"));
        json += ",\"last_reply_age_seconds\":" + (p.hasReply ? String((now-p.lastReplyMs)/1000UL) : String("null"));
        const uint32_t elapsed=now-p.lastPollMs, interval=uint32_t(p.intervalMinutes)*60000UL;
        json += ",\"next_due_seconds\":" + (!p.node ? String("null") : String(!p.started||elapsed>=interval ? 0 : (interval-elapsed)/1000UL));
        json += ",\"result\":" + String(p.result) + "}";
    }
    json += "]}";
    return json;
}

String HoboHttpGatewayModule::statusJson()
{
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
    return "{\"fishlake\":"+flStatus()+",\"remote\":"+CcaCloudRemote::statusJson()+"}";
#endif

    const char *state = cc01Phase == Cc01Phase::Water ? "waiting_water" :
                        cc01Phase == Cc01Phase::Hobo ? "waiting_hobo" :
                        cc01Phase == Cc01Phase::Done ? "done" : "idle";
    String body = "{\"firmware_fix\":\"v10-cloudflare-remote-2026-11-25\"";
    // Exercise the actual embedded parser without queuing synthetic observations.
    cca_cc01_dm::WaterReading water;
    cca_cc01_dm::HoboReading hobo;
    const bool waterOk = cca_cc01_dm::parseWaterRead(
        "WATER READ\nRaw: 8.865 ft (2702mm)\nStage: 0.577 ft (17.6 cm)\nSamples:10 Spread:1mm", water);
    const bool hoboOk = cca_cc01_dm::parseHoboRead(
        "MX2001\nLogger: E3:1A:98:DC:FB:C2\nBLE: -76 dBm\nLevel: 0.54 ft\nTemp: 49.4 F", hobo);
    body += ",\"parser_self_test\":{\"water\":";
    body += waterOk ? "true" : "false";
    body += ",\"hobo\":";
    body += hoboOk ? "true}" : "false}";
    body += ",\"uptime_ms\":" + String(millis());
    body += ",\"wifi_connected\":";
    body += WiFi.isConnected() ? "true" : "false";
    body += ",\"ingest_key_present\":";
    body += strlen(HOBO_HTTP_GATEWAY_INGEST_KEY) ? "true" : "false";
    body += ",\"queue_used\":" + String(uploadQueue.numUsed());
    body += ",\"cloud_queue_used\":" + String(cloudQueue.numUsed());
    body += ",\"uploaded_total\":" + String(uploadedJobs);
    body += ",\"last_http_status\":" + String(lastHttpStatus);
    body += ",\"manual_dm_received\":" + String(manualDmReceived);
    body += ",\"manual_dm_queued\":" + String(manualDmQueued);
    body += ",\"manual_dm_rejected\":" + String(manualDmRejected);
    body += ",\"last_http_error\":" + (lastHttpError[0] ? jsonQuoted(lastHttpError) : "null");
    body += ",\"last_http_attempt_ms\":" + String(lastHttpAttemptMs);
    body += ",\"wifi_rssi_dbm\":" + String(WiFi.isConnected() ? WiFi.RSSI() : 0);
    body += ",\"wifi_recoveries\":" + String(wifiRecoveryCount);
    body += ",\"cloudflare\":" + CcaCloudRemote::statusJson();
    body += ",\"last_wifi_recovery_ms\":" + String(lastWifiRecoveryMs);
    body += ",\"cc01\":{\"poll_state\":" + jsonQuoted(state);
    body += ",\"requests\":" + String(cc01Requests);
    body += ",\"water_pending\":" + String(cc01WaterPending ? "true" : "false");
    body += ",\"hobo_pending\":" + String(cc01HoboPending ? "true" : "false");
    body += ",\"water_retries\":" + String(cc01WaterRetries);
    body += ",\"hobo_retries\":" + String(cc01HoboRetries);
    body += ",\"water_attempts\":" + String(cc01WaterAttempts);
    body += ",\"hobo_attempts\":" + String(cc01HoboAttempts);
    body += ",\"water_enabled\":" + String(cc01WaterEnabled ? "true":"false");
    body += ",\"hobo_enabled\":" + String(cc01HoboEnabled ? "true":"false");
    body += ",\"fast_mode\":" + String(cc01FastMode ? "true":"false");
    body += ",\"interval_override_minutes\":" + String(cc01IntervalOverrideMinutes);
    body += ",\"latest_stage_ft\":" + (cc01HaveStage ? String(cc01LastStageFt,3) : "null");
    body += ",\"config_version\":" + String(cc01ConfigVersion);
    body += ",\"replies\":" + String(cc01Replies);
    body += ",\"parsed\":" + String(cc01Parsed);
    body += ",\"queued\":" + String(cc01Queued);
    body += ",\"rejected_format\":" + String(cc01Rejected);
    body += ",\"queue_full\":" + String(cc01QueueFull);
    body += ",\"filtered_channel\":" + String(cc01Filtered);
    body += ",\"duplicates\":" + String(cc01Duplicates);
    body += ",\"dropped_upload\":" + String(cc01Dropped);
    body += ",\"last_reply_ms\":" + String(cc01LastReplyMs);
    body += ",\"last_reply_packet\":" + String(cc01LastReplyPacket);
    body += ",\"upload_attempts\":" + String(cc01UploadAttempts);
    body += ",\"uploaded\":" + String(cc01Uploaded);
    body += ",\"last_http_status\":" + String(cc01LastHttpStatus);
    body += ",\"last_upload_packet\":" + String(cc01LastUploadPacket);
    body += ",\"last_upload_ms\":" + String(cc01LastUploadMs);
    body += "},\"matheson\":{\"poll_state\":" + jsonQuoted(
        mathesonPhase == MathesonPhase::Hobo ? "waiting_hobo" :
        mathesonPhase == MathesonPhase::Done ? "done" : "idle");
    body += ",\"interval_minutes\":" + String(mathesonIntervalMinutes);
    body += ",\"requests\":" + String(mathesonRequests);
    body += ",\"replies\":" + String(mathesonReplies);
    body += ",\"parsed\":" + String(mathesonParsed);
    body += ",\"queued\":" + String(mathesonQueued);
    body += ",\"rejected_format\":" + String(mathesonRejected);
    body += ",\"last_reply_ms\":" + String(mathesonLastReplyMs);
    body += "},\"configured_polls\":{\"active\":" + String(configuredPollActive);
    body += ",\"requests\":" + String(configuredPollRequests);
    body += ",\"replies\":" + String(configuredPollReplies);
    body += ",\"parsed\":" + String(configuredPollParsed);
    body += ",\"queued\":" + String(configuredPollQueued);
    body += ",\"rejected_format\":" + String(configuredPollRejected);
    body += ",\"slots\":[";
    for (uint8_t i = 0; i < CONFIGURED_POLL_PERSISTENT_SLOTS; ++i) {
        if (i) body += ',';
        body += "{\"node\":" + String(configuredPolls[i].node);
        body += ",\"interval_minutes\":" + String(configuredPolls[i].intervalMinutes);
        body += ",\"mode\":" + String(static_cast<uint8_t>(configuredPolls[i].mode)) + "}";
    }
    body += ']';
    body += "},\"auto_fallback\":{\"missing_minutes\":null,\"default_minutes\":60,\"enabled\":" +
        String(autoFallback.enabled ? "true" : "false");
    body += ",\"paused_mask\":" + String(autoFallback.pausedMask);
    const uint32_t utcClock = getValidTime(RTCQualityFromNet);
    body += ",\"clock_aligned\":false";
    body += ",\"min_missing_auto_minutes\":null,\"trigger\":\"missed_tx\"";
    body += ",\"clock_synchronized\":" + String(utcClock ? "true" : "false");
    body += ",\"utc_epoch_seconds\":" + (utcClock ? String(utcClock) : String("null"));
    body += ",\"pending_mask\":" + String(missingAutoRescue.pendingMask());
    body += ",\"queued\":" + String(autoFallbackQueued);
    body += ",\"replies\":" + String(autoFallbackReplies);
    body += ",\"watched\":[";
    for (size_t i = 0; i < autoFallback.watches.size(); ++i) {
        const auto &w = autoFallback.watches[i];
        if (i) body += ',';
        body += "{\"node\":" + String(w.node) + ",\"kind\":" + String(static_cast<uint8_t>(w.kind));
        body += ",\"enabled\":" + String(autoFallback.isEnabled(i) ? "true" : "false");
        body += ",\"threshold_minutes\":" + String(autoFallback.intervalMinutes(i));
        body += ",\"effective_min_missing_minutes\":" +
            String(autoFallback.intervalMinutes(i));
        body += ",\"default_minutes\":" + String(cca_auto_fallback::Policy::thresholdMs(w.node) / 60000UL);
        body += ",\"custom_interval\":" + String(autoFallback.intervalOverridesMinutes[i] ? "true" : "false");
        body += ",\"last_auto_ms\":" + String(w.lastAutoMs);
        body += ",\"last_request_ms\":" + (w.attempted ? String(w.lastAttemptMs) : "null");
        body += '}';
    }
    body += "]}}";
    return body;
}

#if defined(HELTEC_V4_OLED)
void HoboHttpGatewayModule::serviceAirQuality()
{
    const uint32_t now=millis();
    if(!aqStarted){
        aqStarted=true;aqBootMs=now;aqNextAht=now+1000;aqLastReport=now;
        Preferences prefs;
        if(prefs.begin("cca-aq20",true)){aqInterval=prefs.getUChar("minutes",0);prefs.end();}
        if(aqInterval>60)aqInterval=0;
        // GPS owns Serial1; stock SerialModule can own Serial2. Do not steal it.
        if(!moduleConfig.serial.enabled){
            Serial2.setRxBufferSize(512);
            Serial2.begin(9600,SERIAL_8N1,47,6);
            aqUart=true;
        }
    }
    // Bounded UART work, no waiting for bytes. Ignore initial fan stabilization.
    if(aqUart&&!moduleConfig.serial.enabled){
        for(unsigned i=0;i<256&&Serial2.available()>0;++i){
            cca_aq::PM p;
            if(aqParser.feed(uint8_t(Serial2.read()),p)&&uint32_t(now-aqBootMs)>=30000){
                aqLast=p;aqPmMs=now;aqPmValid=true;++aqFrames;
            }
        }
    }else aqPmValid=false;
    // Use the already initialized OLED Wire bus, never reinitialize it.
    if(int32_t(now-aqNextAht)>=0){
        if(!aqPending){
            Wire.beginTransmission(0x38);
            Wire.write(uint8_t(0xAC));Wire.write(uint8_t(0x33));Wire.write(uint8_t(0x00));
            aqPending=Wire.endTransmission()==0;
            aqNextAht=now+(aqPending?100:10000);
        }else{
            aqPending=false;aqNextAht=now+10000;
            uint8_t b[7]={};
            if(Wire.requestFrom(uint8_t(0x38),uint8_t(7))==7){
                for(unsigned i=0;i<7;++i)b[i]=uint8_t(Wire.read());
                if(cca_aq::decodeAht(b,aqTemp,aqHumidity)){aqAhtValid=true;aqAhtMs=now;}
            }
            while(Wire.available())Wire.read();
        }
    }
    if(aqInterval&&uint32_t(now-aqLastReport)>=uint32_t(aqInterval)*60000UL){
        aqLastReport=now;
        queueAirQuality();
    }
}
bool HoboHttpGatewayModule::queueAirQuality(){
    const uint32_t now=millis();
    uint8_t mask=(aqPmValid&&uint32_t(now-aqPmMs)<15000?1:0)|(aqAhtValid&&uint32_t(now-aqAhtMs)<30000?2:0);
    if(!mask||uploadQueue.numUsed()!=0)return false;
    UploadJob job={};
    job.type=JobType::AIR_QUALITY;job.from=nodeDB?nodeDB->getNodeNum():0;
    job.timestamp=getTime();if(!job.timestamp||!job.from)return false;
    job.packetId=esp_random();if(!job.packetId)job.packetId=1;
    job.aqPm=aqLast;job.aqTemp=aqTemp;job.aqHumidity=aqHumidity;job.aqMask=mask;
    job.cloudOnly=false;
    return uploadQueue.enqueue(job,0);
}
bool HoboHttpGatewayModule::handleAirQualityDm(const String &text,uint32_t sender,uint8_t channel){
    if(!text.startsWith("AQ "))return false;
    const uint32_t now=millis();
    const bool pm=aqPmValid&&uint32_t(now-aqPmMs)<15000;
    const bool aht=aqAhtValid&&uint32_t(now-aqAhtMs)<30000;
    char out[180]={};
    if(text=="AQ READ"||text=="AQ STATUS"||text=="AQ DIAG"){
        char p[64]={},a[64]={};
        if(pm)snprintf(p,sizeof(p),"PM1/2.5/10 %u/%u/%u ug/m3",aqLast.pm1,aqLast.pm25,aqLast.pm10);
        else snprintf(p,sizeof(p),"PM unavailable");
        if(aht)snprintf(a,sizeof(a),"T %.2f C RH %.1f%%",double(aqTemp),double(aqHumidity));
        else snprintf(a,sizeof(a),"AHT unavailable");
        snprintf(out,sizeof(out),"AQ V20 %s; %s; frames %lu; AUTO %u min; UART %s",p,a,(unsigned long)aqFrames,aqInterval,aqUart?"on":"blocked");
    }else if(text.startsWith("AQ AUTO ")){
        String arg=text.substring(8);uint8_t m=0;bool valid=arg=="OFF";
        if(!valid&&arg.length()<=2&&arg.length()>0){
            valid=true;for(unsigned i=0;i<arg.length();++i)if(arg[i]<'0'||arg[i]>'9')valid=false;
            long v=arg.toInt();if(v<1||v>60)valid=false;else m=uint8_t(v);
        }
        Preferences prefs;
        if(!valid)snprintf(out,sizeof(out),"AQ AUTO 1-60 or OFF");
        else if(prefs.begin("cca-aq20",false)){
            bool saved=prefs.putUChar("minutes",m)==1;prefs.end();
            if(saved){aqInterval=m;aqLastReport=now;}
            snprintf(out,sizeof(out),saved?"AQ AUTO %u min (0=off)":"AQ settings save failed",m);
        }else snprintf(out,sizeof(out),"AQ settings unavailable");
    }else snprintf(out,sizeof(out),"AQ READ | AQ STATUS | AQ DIAG | AQ AUTO 1-60 | AQ AUTO OFF");
    sendGatewayReply(sender,channel,out);return true;
}
#endif

int32_t HoboHttpGatewayModule::runOnce()
{
#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
    return flRun();
#endif

    ++healthLoopCycles;
    // Apply Cloudflare overrides only when a new signed-in remote config
    // version arrives. All legacy V9 Clock station policies remain otherwise.
    static uint32_t lastRemoteDmRevision = 0;
    const uint32_t remoteRevision = CcaCloudRemote::remoteDmRevision();
    if (remoteRevision && remoteRevision != lastRemoteDmRevision) {
        CcaRemoteDmSetting values[16] = {};
        const size_t n = CcaCloudRemote::readRemoteDmSettings(values, 16);
        bool changed = false;
        for (size_t i = 0; i < n; ++i) {
            if (!autoFallback.isKnownNode(values[i].node)) continue;
            if (autoFallback.nodeEnabled(values[i].node) == values[i].enabled &&
                autoFallback.nodeIntervalMinutes(values[i].node) == values[i].minutes) continue;
            autoFallback.setNodeIntervalMinutes(values[i].node, values[i].minutes);
            autoFallback.setNodeEnabled(values[i].node, values[i].enabled);
            if (values[i].enabled) {
                autoFallback.enabled = true;
                autoFallback.armNode(values[i].node, millis());
            } else missingAutoRescue.cancelNode(values[i].node, autoFallback);
            changed = true;
        }
        if (changed) persistCc01Settings();
        lastRemoteDmRevision = remoteRevision;
    }
    // Rescue each overdue sensor independently; captured replies queue offline.
    serviceGatewayDiag();
    serviceScheduledConfig();
    pollMissingAutomatic();
    pollConfiguredStations();
#if defined(HELTEC_V4_OLED)
    serviceAirQuality();
#endif

    if (strlen(HOBO_HTTP_GATEWAY_INGEST_KEY) == 0)
        return 60000;
    if (!WiFi.isConnected())
        return 3000;

    UploadJob job = {};
    // Vercel/Neon first. Cloudflare has a separate, bounded retry queue so
    // Cloudflare auth failures or outages cannot stall legacy telemetry.
#if defined(HELTEC_V4)
    // Do not consume a queue entry or a retry during a transport cooldown.
    // A failed legacy endpoint must not block the independent Cloudflare queue.
    const bool legacyJob = CcaTlsMemory::canAttempt(3) && uploadQueue.dequeue(&job, 0);
    if (!legacyJob && (!CcaTlsMemory::canAttempt(5) || !cloudQueue.dequeue(&job, 0)))
        return 500;
#else
    const bool legacyJob = uploadQueue.dequeue(&job, 0);
    if (!legacyJob && !cloudQueue.dequeue(&job, 0))
        return 500;
#endif
    if (!legacyJob && job.nextAttemptMs &&
        static_cast<int32_t>(millis() - job.nextAttemptMs) < 0) {
        if (!cloudQueue.enqueue(job, 0))
            LOG_ERROR("CCA V10: Cloudflare backlog full; dropped waiting packet");
        return 250;
    }

    if (upload(job))
        return 25;
    if(job.type==JobType::AIR_QUALITY) return 25; // optional sensor must not delay legacy jobs

    if (!legacyJob) {
        if ((job.type == JobType::WATER_QUALITY || job.type == JobType::MX2501) && (lastHttpStatus==400 || lastHttpStatus==403 || lastHttpStatus==404 || lastHttpStatus==422))
            return 25; // Companion is opt-in; never churn on unsupported backend.
        // A broken Cloudflare service must NEVER impose its backoff on V9
        // Vercel transmissions, which are checked at the top of every loop.
        if (job.retries < MAX_RETRIES) {
            ++job.retries;
            const uint32_t delayMs = lastHttpStatus == 401 ? 300000UL :
                                     (1000UL << job.retries);
            job.nextAttemptMs = millis() + delayMs;
            if (cloudQueue.enqueue(job, 0)) {
                LOG_WARN("CCA V10: Cloudflare retry %u/%u deferred %lums, legacy continues",
                         job.retries, MAX_RETRIES, static_cast<unsigned long>(delayMs));
                return 25;
            }
        }
        LOG_WARN("CCA V10: Cloudflare dropped packet 0x%08lx after bounded retries",
                 static_cast<unsigned long>(job.packetId));
        return 25;
    }

    // V9 Clock's original Vercel retry timing is intentionally unchanged.
    if (job.retries < MAX_RETRIES) {
        ++job.retries;
        if (uploadQueue.enqueue(job, 0)) {
            const uint32_t delayMs = 1000UL << job.retries;
            LOG_WARN("CCA clean gateway: retry %u/%u in %lu ms",
                     job.retries, MAX_RETRIES, static_cast<unsigned long>(delayMs));
            return delayMs;
        }
    }

    if (job.dmPollResult)
        ++cc01Dropped;
    LOG_ERROR("CCA clean gateway: dropping packet 0x%08lx after upload failure",
              static_cast<unsigned long>(job.packetId));
    return 1000;
}


#if defined(FISHLAKE_SENTINEL_GATEWAY_V1)
int HoboHttpGatewayModule::flIndex(uint32_t node) const {
    if(!node)return -1;
    for(size_t i=0;i<flv2::MAX_NODES;++i)if(flStations[i].node==node)return int(i);
    return -1;
}
int HoboHttpGatewayModule::flFirst() const {
    for(size_t i=0;i<flv2::MAX_NODES;++i)if(flStations[i].node)return int(i);
    return -1;
}
void HoboHttpGatewayModule::flReconcile(){
    const auto r=CcaCloudRemote::fishlakeRegistry();
    if(flAppliedRevision==r.revision)return;
    for(auto &s:flStations)if(s.node&&!flv2::contains(r,s.node))s=FlStation{};
    for(size_t j=0;j<r.count;++j){
        const auto &e=r.entries[j];int i=flIndex(e.node);
        if(i<0)for(size_t k=0;k<flv2::MAX_NODES;++k)if(!flStations[k].node){i=int(k);break;}
        if(i<0)continue;
        auto &s=flStations[i];if(!s.node){s.node=e.node;s.addedAt=millis();}
        s.polling=e.enabled!=0;s.minutes=e.minutes;s.pumpPolling=e.pumpEnabled!=0;s.pumpMinutes=e.pumpMinutes;
    }
    if(flForceStatus==1&&flIndex(flForceNode)<0){flForceStatus=3;flForceNode=0;}
    flAppliedRevision=r.revision;
    CcaCloudRemote::requestHealth();
}
bool HoboHttpGatewayModule::flWant(const meshtastic_MeshPacket *p){
    if(!p||!nodeDB||p->which_payload_variant!=meshtastic_MeshPacket_decoded_tag)return false;
    const uint32_t from=getFrom(p), me=nodeDB->getNodeNum();
    if(p->decoded.portnum==meshtastic_PortNum_PRIVATE_APP)
        return flv2::route(CcaCloudRemote::fishlakeRegistry(),from,p->to,me,p->channel,p->pki_encrypted);
    if(p->decoded.portnum==meshtastic_PortNum_TELEMETRY_APP)
        return p->id!=0&&p->channel<=1&&(p->to==0xffffffffUL||p->to==me)&&
               CcaCloudRemote::fishlakeRadioApproved(from);
    if(p->decoded.portnum!=meshtastic_PortNum_TEXT_MESSAGE_APP)return false;
    return fishlake::dmRoute(from,p->to,me,p->channel,p->pki_encrypted);
}
bool HoboHttpGatewayModule::flSend(uint32_t to,uint8_t channel,const char *text,bool stationPki){
    if(!nodeDB||!router||!service||!to||channel>1||channel>=channels.getNumChannels()||!config.lora.tx_enabled||
       config.lora.region==meshtastic_Config_LoRaConfig_RegionCode_UNSET)return false;
    if(stationPki){
        const auto *peer=nodeDB->getMeshNode(to);
        if(channel!=0||!CcaCloudRemote::isCloudNode(to)||config.security.private_key.size!=32||!peer||peer->user.public_key.size!=32)return false;
    }
    auto *p=router->allocForSending();if(!p)return false;
    p->to=to;p->channel=channel;p->want_ack=true;p->pki_encrypted=stationPki;p->decoded.portnum=meshtastic_PortNum_TEXT_MESSAGE_APP;p->decoded.want_response=false;
    size_t n=strlen(text);if(n>sizeof(p->decoded.payload.bytes))n=sizeof(p->decoded.payload.bytes);
    memcpy(p->decoded.payload.bytes,text,n);p->decoded.payload.size=n;
    service->sendToMesh(p,RX_SRC_LOCAL,true);return true;
}
ProcessMessage HoboHttpGatewayModule::flReceive(const meshtastic_MeshPacket &p){
    if(!flWant(&p))return ProcessMessage::CONTINUE;
    flReconcile();
    uint32_t now=millis(),from=getFrom(&p);
    if(p.decoded.portnum==meshtastic_PortNum_TELEMETRY_APP){
        meshtastic_Telemetry tele=meshtastic_Telemetry_init_zero;
        if(!pb_decode_from_bytes(p.decoded.payload.bytes,p.decoded.payload.size,&meshtastic_Telemetry_msg,&tele)||
           tele.which_variant!=meshtastic_Telemetry_device_metrics_tag)return ProcessMessage::CONTINUE;
        const auto &m=tele.variant.device_metrics;
        if(!m.has_voltage&&!m.has_battery_level&&!m.has_uptime_seconds)return ProcessMessage::CONTINUE;
        for(uint8_t i=0;i<flRadioCount;++i){
            const auto &q=flRadioQueue[(flRadioHead+i)%FL_RADIO_CAPACITY];
            if(q.node==from&&q.packet==p.id)return ProcessMessage::CONTINUE;
        }
        if(flRadioCount==FL_RADIO_CAPACITY){
            flRadioHead=(flRadioHead+1)%FL_RADIO_CAPACITY;--flRadioCount;++flRadioDropped;
        }
        FlRadioJob job{};
        job.node=from;job.packet=p.id;job.hasVoltage=m.has_voltage;job.hasBattery=m.has_battery_level;
        job.hasUptime=m.has_uptime_seconds;job.hasChannel=m.has_channel_utilization;job.hasAir=m.has_air_util_tx;
        job.voltage=m.voltage;job.battery=m.battery_level;job.uptime=m.uptime_seconds;
        job.channel=m.channel_utilization;job.air=m.air_util_tx;
        job.rssi=static_cast<int16_t>(p.rx_rssi);job.snr=p.rx_snr;
        flRadioQueue[(flRadioHead+flRadioCount)%FL_RADIO_CAPACITY]=job;++flRadioCount;
        return ProcessMessage::CONTINUE;
    }
    fishlake::Alarm a{};
    const bool binary=p.decoded.portnum==meshtastic_PortNum_PRIVATE_APP;
    flpump::Report pump{};
    if(binary&&flpump::decode(p.decoded.payload.bytes,p.decoded.payload.size,pump)){
        const int idx=flIndex(from);
        if(idx<0||!p.id||!flv2::route(CcaCloudRemote::fishlakeRegistry(),from,p.to,nodeDB->getNodeNum(),p.channel,p.pki_encrypted))return ProcessMessage::CONTINUE;
        auto &station=flStations[idx];
        if(pump.reason==0&&pump.age<=uint32_t(station.pumpMinutes)*60000UL){station.havePump=true;station.lastPump=now;}
        if(pump.reason==1){station.havePumpReply=true;station.lastPumpReply=now;}
        for(uint16_t i=0;i<flPumpCount;++i){const auto &q=flPumpQueue[(flPumpHead+i)%FL_PUMP_CAPACITY];if(q.node==from&&q.report.boot==pump.boot&&q.report.seq==pump.seq)return ProcessMessage::CONTINUE;}
        if(flPumpCount==FL_PUMP_CAPACITY){flPumpHead=(flPumpHead+1)%FL_PUMP_CAPACITY;--flPumpCount;++flPumpDropped;}
        time_t wall=time(nullptr);
        flPumpQueue[(flPumpHead+flPumpCount)%FL_PUMP_CAPACITY]={pump,from,p.id,now,wall>=1700000000&&wall<=UINT32_MAX?uint32_t(wall):0,static_cast<int16_t>(p.rx_rssi),p.rx_snr};
        ++flPumpCount;return ProcessMessage::CONTINUE;
    }
    const bool parsed=binary?fishlake::decodeWire(p.decoded.payload.bytes,p.decoded.payload.size,a):fishlake::parse(p.decoded.payload.bytes,p.decoded.payload.size,a);
    if(parsed){
        const int idx=flIndex(from);
        if(idx<0||!p.id||!flv2::route(CcaCloudRemote::fishlakeRegistry(),from,p.to,nodeDB->getNodeNum(),p.channel,p.pki_encrypted)||
           (binary?a.reason==fishlake::REASON_DM:a.reason!=fishlake::REASON_DM))return ProcessMessage::CONTINUE;
        auto &s=flStations[idx];
        for(size_t i=0;i<64;i++)if(s.seenId[i]==p.id&&uint32_t(now-s.seenAt[i])<3600000UL)return ProcessMessage::CONTINUE;
        if(flCount==FL_CAPACITY){flHead=(flHead+1)%FL_CAPACITY;--flCount;++flDropped;}
        time_t wall=time(nullptr);
        flQueue[(flHead+flCount)%FL_CAPACITY]={a,from,p.id,now,wall>=1700000000&&wall<=UINT32_MAX?uint32_t(wall):0,static_cast<int16_t>(p.rx_rssi),p.rx_snr};
        ++flCount;s.seenId[s.seenPos]=p.id;s.seenAt[s.seenPos]=now;s.seenPos=(s.seenPos+1)%64;
        if(!s.haveAny||fishlake::newerEvent(a,s.last)){
            s.haveAny=true;s.lastAny=now;s.last=a;
            if(a.reason==fishlake::REASON_DM){if(from==flForceNode&&flForceStatus==1){flForceStatus=2;CcaCloudRemote::requestHealth();}s.haveReply=true;s.lastReply=now;s.attempts=3;}
            else{s.haveAuto=true;s.lastAuto=now;s.attempts=0;}
        }
        LOG_INFO("Fishlake FLA1 state=%s reason=%s seq=%lu",fishlake::stateName(a.state),fishlake::reasonName(a.reason),(unsigned long)a.seq);
        return ProcessMessage::CONTINUE;
    }
    if(binary||p.to!=nodeDB->getNodeNum()||p.decoded.payload.size==0||p.decoded.payload.size>=80)return ProcessMessage::CONTINUE;
    char b[80]={};
    for(size_t i=0;i<p.decoded.payload.size;i++){unsigned char ch=p.decoded.payload.bytes[i];if(!ch)return ProcessMessage::CONTINUE;b[i]=char(std::toupper(ch));}
    String cmd(b);cmd.trim();if(cmd.startsWith("/"))cmd.remove(0,1);
    if(cmd!="VERSION"&&cmd!="STATUS"&&cmd!="DIAG"&&cmd!="HELP"&&cmd!="PING"&&cmd!="SYNC"&&cmd!="HEALTH"&&cmd!="POLL"&&cmd!="POLL FISHLAKE"&&cmd!="POLL DOCTOR CREEK"&&cmd!="POLL READ"&&cmd!="POLL ALARM"&&!cmd.startsWith("POLL !")&&!cmd.startsWith("POLL PUMP !")&& !cmd.startsWith("STATUS !"))return ProcessMessage::CONTINUE;
    if(flControlSeen&&uint32_t(now-flLastControl)<3000UL)return ProcessMessage::CONTINUE;
    flLastControl=now;flControlSeen=true;
    String reply;
    if(cmd=="VERSION")reply="Fishlake Sentinel Gateway V2 (Heltec V4; dynamic stations)";
    else if(cmd=="PING")reply="Fishlake gateway PONG";
    else if(cmd=="HELP")reply="VERSION STATUS DIAG PING SYNC HEALTH POLL !node POLL PUMP !node STATUS !node";
    else if(cmd=="SYNC")reply=CcaCloudRemote::requestSync()?"Fishlake config sync requested":"Sync rate limited";
    else if(cmd=="HEALTH"){CcaCloudRemote::requestHealth();reply="Fishlake health report requested";}
    else if(cmd.startsWith("POLL")){
        int i=flFirst();
        const bool pump=cmd.startsWith("POLL PUMP !");
        if(pump){char *end=nullptr;const String hex=cmd.substring(11);const unsigned long n=strtoul(hex.c_str(),&end,16);i=hex.length()==8&&end&&!*end?flIndex(uint32_t(n)):-1;}
        else if(cmd.startsWith("POLL !")){char *end=nullptr;const String hex=cmd.substring(6);const unsigned long n=strtoul(hex.c_str(),&end,16);i=hex.length()==8&&end&&!*end?flIndex(uint32_t(n)):-1;}
        else {size_t count=0;for(const auto &s:flStations)if(s.node)++count;if(count!=1)i=-1;}
        if(i>=0&&(pump?flPollPump(size_t(i),now):flPoll(size_t(i),now)))reply=pump?"PUMP READ submitted; check STATUS":"ALARM READ submitted; check STATUS";
        else reply="Use POLL !node; station unavailable or rate limited";
    }else{
        int i=flFirst();
        if(cmd.startsWith("STATUS !")){char *end=nullptr;const String hex=cmd.substring(8);const unsigned long n=strtoul(hex.c_str(),&end,16);i=hex.length()==8&&end&&!*end?flIndex(uint32_t(n)):-1;}
        reply="registry="+String(flAppliedRevision);
        if(i>=0){const auto &s=flStations[i];reply+=" node="+String(s.node,HEX)+" state="+String(s.haveAny?fishlake::stateName(s.last.state):"UNKNOWN")+" age_s="+(s.haveAny?String((now-s.lastAny)/1000):String("none"));}
        else reply+=" no selected station";
        reply+=" queue="+String(flCount)+" lost="+String(flDropped)+" HTTP="+String(lastHttpStatus)+
          " WiFi="+String(WiFi.isConnected()?"ON":"OFF")+" cfg="+String(CcaCloudRemote::configVersion())+
          " OTA="+String(CcaRemoteOtaStage::loaderReady()?"ready":"loader needed");
    }
    flSend(from,p.channel,reply.c_str());return ProcessMessage::CONTINUE;
}
String HoboHttpGatewayModule::flStationStatus(size_t index) const {
    const uint32_t now=millis();const auto &s=flStations[index];
    return "{\"schema\":1,\"node\":"+String(s.node)+",\"poll_enabled\":"+(s.polling?String("true"):String("false"))+
        ",\"interval_minutes\":"+String(s.minutes)+",\"last_auto_age_seconds\":"+(s.haveAuto?String((now-s.lastAuto)/1000):String("null"))+
        ",\"last_reply_age_seconds\":"+(s.haveReply?String((now-s.lastReply)/1000):String("null"))+
        ",\"pump_poll_enabled\":"+(s.pumpPolling?String("true"):String("false"))+
        ",\"pump_interval_minutes\":"+String(s.pumpMinutes)+
        ",\"last_pump_age_seconds\":"+(s.havePump?String((now-s.lastPump)/1000):String("null"))+
        ",\"last_pump_reply_age_seconds\":"+(s.havePumpReply?String((now-s.lastPumpReply)/1000):String("null"))+
        ",\"last_rx_age_seconds\":"+(s.haveAny?String((now-s.lastAny)/1000):String("null"))+
        ",\"state\":\""+String(s.haveAny?fishlake::stateName(s.last.state):"UNKNOWN")+"\",\"queue\":"+String(flCount)+
        ",\"dropped\":"+String(flDropped)+",\"requests\":"+String(configuredPollRequests)+",\"http\":"+String(lastHttpStatus)+"}";
}
String HoboHttpGatewayModule::flStatus() const {
    const int first=flFirst();
    String out=first>=0?flStationStatus(size_t(first)):String("{\"schema\":1,\"node\":0}");
    out.remove(out.length()-1);
    out+=",\"poll_protocol\":4,\"registry_revision\":"+String(flAppliedRevision)+",\"force_poll_revision\":"+String(flForceRevision)+",\"force_poll_status\":\""+String(flForceStatus==1?"submitted":flForceStatus==2?"answered":flForceStatus==3?"timed-out":"idle")+"\"";
    out+=",\"pump_queue\":"+String(flPumpCount)+",\"pump_dropped\":"+String(flPumpDropped)+",\"stations\":[";
    bool comma=false;for(size_t i=0;i<flv2::MAX_NODES;++i)if(flStations[i].node){if(comma)out+=",";out+=flStationStatus(i);comma=true;}
    return out+"]}";
}
bool HoboHttpGatewayModule::flPoll(size_t i,uint32_t now){
    if(i>=flv2::MAX_NODES||!flStations[i].node||!CcaCloudRemote::isCloudNode(flStations[i].node))return false;
    auto &s=flStations[i];
    if((flPollTxSeen&&uint32_t(now-flLastPollTx)<3000UL)||(s.requestSent&&uint32_t(now-s.lastRequest)<10000UL))return false;
    if(!flSend(s.node,0,"ALARM READ",true))return false;
    s.lastRequest=now;s.requestSent=true;flLastPollTx=now;flPollTxSeen=true;++configuredPollRequests;return true;
}
bool HoboHttpGatewayModule::flPollPump(size_t i,uint32_t now){
    if(i>=flv2::MAX_NODES||!flStations[i].node||!CcaCloudRemote::isCloudNode(flStations[i].node))return false;
    auto &s=flStations[i];
    if((flPollTxSeen&&uint32_t(now-flLastPollTx)<3000UL)||(s.pumpRequested&&uint32_t(now-s.lastPumpRequest)<10000UL))return false;
    if(!flSend(s.node,0,"PUMP READ",true))return false;
    s.lastPumpRequest=now;s.pumpRequested=true;flLastPollTx=now;flPollTxSeen=true;++configuredPollRequests;return true;
}
bool HoboHttpGatewayModule::flUploadPump(const FlPumpJob &j){
    if(!strlen(fishlake::key())||!WiFi.isConnected()||time(nullptr)<1700000000)return false;
    CcaV13UploadOp op(true);CcaTlsMemory::Client client(op.memory);client.setCACert(FISHLAKE_CA_BUNDLE);client.setHandshakeTimeout(8);
    HTTPClient http;http.setConnectTimeout(8000);http.setTimeout(8000);
    if(!http.begin(client,String(fishlake::HOST)+"/v2/pumps")){lastHttpStatus=-101;return false;}
    http.addHeader("Content-Type","application/json");http.addHeader("X-Ingest-Key",fishlake::key());
    const auto &r=j.report;
    String body="{\"gateway\":\"heltec-fishlake\",\"node\":"+String(j.node)+",\"packet_id\":"+String(j.packet)+
        ",\"boot_id\":"+String(r.boot)+",\"seq\":"+String(r.seq)+",\"interval_start_ms\":"+String(r.start)+
        ",\"interval_end_ms\":"+String(r.end)+",\"station_age_ms\":"+String(r.age)+",\"reason\":"+String(r.reason)+
        ",\"received_utc\":"+String(j.receivedUtc)+",\"gateway_age_ms\":"+String(uint32_t(millis()-j.at))+
        ",\"rssi\":"+String(j.rssi)+",\"snr\":"+String(j.snr,2)+",\"gateway_dropped\":"+String(flPumpDropped)+",\"pumps\":{";
    static const char* names[flpump::METRICS]={"current_a","runtime_seconds_total","starts_total","startup_peak_a","startup_duration_s","run_avg_a","run_min_a","run_max_a","last_cycle_s","cycles_completed","cycle_avg_s","cycle_max_s","run_sample_seconds"};
    for(unsigned i=0;i<2;++i){
        if(i)body+=",";
        body+="\""+String(i+1)+"\":{";
        const auto&p=r.pumps[i];
        body+="\"quality_flags\":"+String(p.quality);
        if(p.running)body+=p.running==2?",\"running\":true":",\"running\":false";
        if(p.fault)body+=p.fault==2?",\"fault\":true":",\"fault\":false";
        for(unsigned k=0;k<flpump::METRICS;++k)if(p.v[k]!=flpump::NA){
            body+=",\""+String(names[k])+"\":";
            body+=(k==flpump::RUNTIME||k==flpump::STARTS||k==flpump::CYCLES)?String(p.v[k]):String(double(p.v[k])/1000.0,3);
        }
        body+="}";
    }
    body+="}}";++healthPostAttempts;
    const int status=http.POST(body);op.memory.response(status,client);lastHttpStatus=status;
    CcaCloudRemote::recordUploadResponse(true,status);http.end();
    if(status==200||status==201){++uploadedJobs;return true;}return false;
}
bool HoboHttpGatewayModule::flUpload(const FlJob &j){
    if(!strlen(fishlake::key())||!WiFi.isConnected()||time(nullptr)<1700000000)return false;
    CcaV13UploadOp op(true);CcaTlsMemory::Client client(op.memory);client.setCACert(FISHLAKE_CA_BUNDLE);client.setHandshakeTimeout(8);
    HTTPClient http;http.setConnectTimeout(8000);http.setTimeout(8000);
    if(!http.begin(client,HOBO_HTTP_GATEWAY_URL)){lastHttpStatus=-101;return false;}
    http.addHeader("Content-Type","application/json");http.addHeader("X-Ingest-Key",fishlake::key());
    String body="{\"gateway\":\"heltec-fishlake\",\"node\":"+String(j.node)+",\"packet_id\":"+String(j.packet)+
      ",\"state\":\""+fishlake::stateName(j.alarm.state)+"\",\"reason\":\""+fishlake::reasonName(j.alarm.reason)+"\",\"raw\":"+String(j.alarm.raw)+
      ",\"seq\":"+String(j.alarm.seq)+",\"up_ms\":"+String(j.alarm.up_ms)+",\"changes\":"+String(j.alarm.changes)+
      ",\"lost\":"+String(j.alarm.lost)+",\"gateway_dropped\":"+String(flDropped)+",\"received_utc\":"+String(j.receivedUtc)+
      ",\"age_ms\":"+String(uint32_t(millis()-j.at))+",\"rssi\":"+String(j.rssi)+",\"snr\":"+String(j.snr,2)+"}";
    ++healthPostAttempts;
    const int status=http.POST(body);op.memory.response(status,client);lastHttpStatus=status;
    CcaCloudRemote::recordUploadResponse(true,status);http.end();
    if(status==200||status==201){++uploadedJobs;return true;}return false;
}
bool HoboHttpGatewayModule::flUploadRadio(const FlRadioJob &j){
    if(!strlen(fishlake::key())||!WiFi.isConnected()||time(nullptr)<1700000000)return false;
    CcaV13UploadOp op(true);CcaTlsMemory::Client client(op.memory);
    client.setCACert(FISHLAKE_CA_BUNDLE);client.setHandshakeTimeout(8);
    HTTPClient http;http.setConnectTimeout(8000);http.setTimeout(8000);
    if(!http.begin(client,String(fishlake::HOST)+"/v2/radio-telemetry")){lastHttpStatus=-101;return false;}
    http.addHeader("Content-Type","application/json");http.addHeader("X-Ingest-Key",fishlake::key());
    String body="{\"gateway\":\"heltec-fishlake\",\"is_device_metrics\":true,\"node\":"+String(j.node)+",\"packet_id\":"+String(j.packet);
    if(j.hasVoltage)body+=",\"battery_voltage\":"+String(j.voltage,3);
    if(j.hasBattery)body+=",\"battery_percent\":"+String(j.battery,1);
    if(j.hasUptime)body+=",\"uptime_seconds\":"+String(j.uptime);
    if(j.hasChannel)body+=",\"channel_utilization\":"+String(j.channel,3);
    if(j.hasAir)body+=",\"air_util_tx\":"+String(j.air,3);
    body+=",\"rx_rssi\":"+String(j.rssi)+",\"rx_snr\":"+String(j.snr,2)+"}";
    ++healthPostAttempts;const int status=http.POST(body);
    op.memory.response(status,client);lastHttpStatus=status;
    CcaCloudRemote::recordUploadResponse(true,status);http.end();
    if(status==200||status==201){++uploadedJobs;return true;}return false;
}
int32_t HoboHttpGatewayModule::flRun(){
    ++healthLoopCycles;const uint32_t now=millis();
    static bool ntpStarted=false;
    if(WiFi.isConnected()&&!ntpStarted){configTime(0,0,"time.cloudflare.com","pool.ntp.org");ntpStarted=true;}
    flReconcile();
    const uint32_t force=CcaCloudRemote::fishlakeForcePollRevision();
    const int first=flFirst();
    size_t configured=0;for(const auto &s:flStations)if(s.node)++configured;
    // The legacy single-target force-poll request is only unambiguous with one station.
    if(force>flForceRevision&&configured==1&&first>=0&&flPoll(size_t(first),now)){
        flForceRevision=force;flForceNode=flStations[first].node;flForceSent=now;flForceStatus=1;
        {Preferences p;if(p.begin("fl_force_poll",false)){p.putUInt("revision",force);p.end();}}
        CcaCloudRemote::requestHealth();
    }
    if(flForceStatus==1&&!Throttle::isWithinTimespanMs(flForceSent,90000UL)){flForceStatus=3;CcaCloudRemote::requestHealth();}
    for(size_t i=0;i<flv2::MAX_NODES;++i){
        auto &s=flStations[i];if(!s.node)continue;
        const uint32_t interval=uint32_t(s.minutes)*60000UL;
        const bool stale=uint32_t(now-(s.haveAuto?s.lastAuto:s.addedAt))>=interval;
        if(s.polling&&stale&&(!s.requestSent||uint32_t(now-s.lastRequest)>=(s.attempts<3?30000UL:interval))){
            if(flPoll(i,now)){if(s.attempts<3)++s.attempts;else s.attempts=1;break;}
        }
    }
    for(size_t i=0;i<flv2::MAX_NODES;++i){
        auto &s=flStations[i];if(!s.node||!s.pumpPolling)continue;
        const uint32_t interval=uint32_t(s.pumpMinutes)*60000UL;
        if(uint32_t(now-(s.havePump?s.lastPump:s.addedAt))>=interval&&(!s.pumpRequested||uint32_t(now-s.lastPumpRequest)>=interval)){
            if(flPollPump(i,now))break;
        }
    }
    if(flCount&&WiFi.isConnected()&&strlen(fishlake::key())&&time(nullptr)>=1700000000&&
       (!flNextUpload||int32_t(now-flNextUpload)>=0)&&CcaTlsMemory::canAttempt(5)){
        if(flUpload(flQueue[flHead])){flHead=(flHead+1)%FL_CAPACITY;--flCount;flRetry=5000;flNextUpload=millis()+100;}
        else if(lastHttpStatus==400||lastHttpStatus==422){flHead=(flHead+1)%FL_CAPACITY;--flCount;++flDropped;flNextUpload=millis()+100;}
        else{flNextUpload=millis()+flRetry;flRetry=flRetry<150000UL?flRetry*2:300000UL;}
    }
    // Alarm queue always takes precedence. A failed or missing pump endpoint
    // cannot delay a ready alarm upload or falsely acknowledge pump data.
    if(!flCount&&flPumpCount&&WiFi.isConnected()&&strlen(fishlake::key())&&time(nullptr)>=1700000000&&
       (!flPumpNext||int32_t(now-flPumpNext)>=0)&&CcaTlsMemory::canAttempt(5)){
        if(flUploadPump(flPumpQueue[flPumpHead])){flPumpHead=(flPumpHead+1)%FL_PUMP_CAPACITY;--flPumpCount;flPumpRetry=5000;flPumpNext=millis()+100;}
        else if(lastHttpStatus==400||lastHttpStatus==422){flPumpHead=(flPumpHead+1)%FL_PUMP_CAPACITY;--flPumpCount;++flPumpDropped;flPumpNext=millis()+100;}
        else{flPumpNext=millis()+flPumpRetry;flPumpRetry=flPumpRetry<150000UL?flPumpRetry*2:300000UL;}
    }
    // Battery telemetry is lowest priority; it must never delay FLA1 or FLP2.
    if(!flCount&&!flPumpCount&&flRadioCount&&WiFi.isConnected()&&strlen(fishlake::key())&&
       time(nullptr)>=1700000000&&(!flRadioNext||int32_t(now-flRadioNext)>=0)&&
       CcaTlsMemory::canAttempt(5)){
        if(flUploadRadio(flRadioQueue[flRadioHead])){
            flRadioHead=(flRadioHead+1)%FL_RADIO_CAPACITY;--flRadioCount;
            flRadioRetry=5000;flRadioNext=millis()+100;
        }else if(lastHttpStatus==400||lastHttpStatus==403||lastHttpStatus==422){
            flRadioHead=(flRadioHead+1)%FL_RADIO_CAPACITY;--flRadioCount;
            ++flRadioDropped;flRadioNext=millis()+100;
        }else{
            flRadioNext=millis()+flRadioRetry;
            flRadioRetry=flRadioRetry<150000UL?flRadioRetry*2:300000UL;
        }
    }
    return 100;
}
#endif

#endif // ARCH_ESP32 && HAS_WIFI && HOBO_HTTP_GATEWAY_ENABLED
