#pragma once
#include "configuration.h"
#if defined(ARCH_ESP32) && HAS_WIFI && defined(HELTEC_V4)

#include "FishlakeRegistryV2.h"
#include "CcaNetworkRecovery.h"
#include "CcaV14HealthPolicy.h"
#include "CcaV14Schedule.h"
#include "concurrency/OSThread.h"
#include <Arduino.h>
#include <cstdint>

// V10: outbound-only Cloudflare management and per-node destination routing.
// Cached station IDs survive Wi-Fi outages and reboots. Existing V9 node list,
// AUTO DM clock policy, HOBO/mesh behavior and Vercel routing are unaffected.
struct CcaRemoteDmSetting { uint32_t node; uint16_t minutes; bool enabled; };

class CcaCloudRemote : private concurrency::OSThread {
  public:
    CcaCloudRemote();
    static bool isCloudNode(uint32_t id);
    static flv2::Registry fishlakeRegistry();
    static bool fishlakeRadioApproved(uint32_t id);
    static uint32_t configVersion();
    static uint32_t successfulConfigPolls();
    static const CcaNetworkEvidence &networkEvidence();
    static void recordUploadResponse(bool cloudOnly, int status);
    static String statusJson();
    static bool readScheduledSettings(cca_v14_schedule::Remote &out);
    static void requestHealth();
    static bool requestSync();
    static uint32_t preventiveRebootMs();
    static uint16_t preventiveRebootHours();
    static uint32_t remoteDmRevision();
    static uint32_t fishlakeForcePollRevision();
    static size_t readRemoteDmSettings(CcaRemoteDmSetting *out, size_t capacity);
  protected:
    int32_t runOnce() override;
  private:
    uint32_t lastConfigPoll = 0;
    CcaV14HealthPolicy healthPolicy;
    uint32_t lastProbeMs = 0;
    uint32_t bootAt = 0;
    uint32_t syncOk = 0;
    uint32_t syncFail = 0;
    uint32_t lastHttpStatus = 0;
    bool syncConfig();
    bool postHealth(bool full);
    bool verifyOtaManifest(const String &version, const String &url, const String &sha, const String &signature);
};

extern CcaCloudRemote *ccaCloudRemote;

#ifndef CCA_CLOUD_URL
#define CCA_CLOUD_URL "https://cces-fishlake-sentinel.raspy-lake-a7f4.workers.dev"
#endif

#endif
