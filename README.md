# Fishlake Sentinel Gateway V2 — CCES

**Hourly reporting compatibility:** the revised FLP2 reader/writer accepts actual report windows up to 61 minutes (60 minutes nominal plus up to 60 seconds of scheduler tolerance). The RAK direct command still supports 5/10/15/30/60 minutes. Both RAK and Heltec must run compatible firmware, and the Cloudflare commissioning plan's saved pump summary interval must match the radio to avoid false overdue alerts. High-water alarm timing is unchanged. New binaries require a successful build and installation; existing downloads/radios are not changed by a source commit alone.

## Current V2 release and commissioning guide — December 11, 2026

**Gateway V2 is published and running.** December 11, 2026 MST: Fishlake gateway !92543130 reported `FISHLAKE-GATEWAY-V2`, installed release `fishlake-sentinel-gateway-v2-bridge1`, loader ready, polling protocol 4 and registry revision 11 acknowledged at 15:20:27 MST. Doctor Creek's sole applied station is Seeed !c22d7fec; gateway alarm rescue enabled at 5 min and pump rescue disabled. No new automatic or DM readings reported in that heartbeat; no FLP2 pump rows yet. The live server presently permits one station (or an empty registry); the firmware protocol supports up to four, but multi-station service is not commissioned.

- [V2 application BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3e8d90dfbd5334092a084f9df737903cdf90a2f5/downloads/Fishlake-Sentinel-Gateway-v1/Fishlake-Sentinel-Gateway-v2.bin) (immutable V1-compatible OTA bridge; SHA-256 `f97f1a4a1a2df0130ea0bdc1af67d1c59525d5dca7ed837b64e0c56b66b2ed41`).
- [Native V2 packages and manifest](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Gateway-v2/downloads/Fishlake-Sentinel-Gateway-v2) (build source `cf9dfb538f7c9cef6b7ae6d23ae47f89b6c77ec6`, CI run [48882976253](https://github.com/canyoncountryadventure/firmware/actions/runs/48882976253)).
- [Protocol and FLP2 design](https://github.com/canyoncountryadventure/firmware/blob/Fishlake-Sentinel-Gateway-v2/docs/FISHLAKE_GATEWAY_V2.md).
- [Fishlake administration](https://fishlake.canyoncountryecological.com/#admin) and [email settings](https://fishlake.canyoncountryecological.com/#notifications).

### Setup and verification

1. Use the dedicated Heltec V4 OLED with US915 antenna, matching LongFast channel/frequency slot, private PKI keys, Fishlake-only cloud credential, Wi-Fi and TLS/NTP. Preserve identity, Wi-Fi, NVS and the independently installed CCA_PULL_1 loader. See inherited V1 setup below for USB provisioning; do not flash a generic Moab image.
2. Existing V1 loader must use the immutable bridge URL when approved for signed OTA. Compare the SHA-256. Native V2 companion ZIP is for the matching USB manifest; not Nordic DFU. Never overwrite the loader during application-only update.
3. Admin > Approved node registry lists gateway-applied station and pending desired replacement, with editable make metadata. Use the Approved node registry Add node and Remove selected node controls; the commissioning form is for station settings only. Confirm matching desired/applied registry revisions and node ID in a fresh heartbeat. A change is not applied just because the form saved.
4. Direct DM `VERSION`, `STATUS` / `DIAG`, `SYNC`, `HEALTH`, `PING`, `HELP`; targeted `POLL !xxxxxxxx` and `STATUS !xxxxxxxx` work for approved IDs. Independent pump rescue is optional; leave disabled until a compatible pump node exists. `PUMP READ` requests replay of its latest completed interval, not a new measurement. Verify actual reply and cloud receipt.
5. Test replacement/removal, invalid source rejection, reboot persistence, alarm state changes and recovery. Do not remove the active station in a live monitoring period without arranging independent coverage.

### Current registry and relay operation

- In [Fishlake administration](https://fishlake.canyoncountryecological.com/#admin), use **Approved node registry** to add a node ID and radio make, select an existing desired node and remove it, or edit its make. The separate commissioning form does not add or remove nodes.
- The live receiver supports one assigned station, or an empty registry. Removal is pending until the gateway acknowledges the new revision; adding never silently replaces an existing desired station. Historical observations are preserved. Check the desired and applied revisions; use `SYNC` followed by `HEALTH` to request an earlier fetch and status report. The heartbeat alone does not push a change.
- Relay-only radios do not belong in the station registry. Standard Meshtastic RF forwarding is separate from Fishlake's application-level allowlist; the original station's source ID and PKI destination remain the basis for accepting FLA1/FLP2. Configure any necessary relay with compatible region, modem preset, frequency slot, appropriate rebroadcast mode and sufficient hop limit; verify RF delivery in both directions. Do not assign a relay-only radio as the Doctor Creek station.

### Heltec V2 private DM reference

Send to `!92543130`, case-insensitive; wait at least three seconds between commands.

| Command | Result |
|---|---|
| `VERSION` | Running gateway firmware identity |
| `STATUS` / `DIAG` | Last known registry and station status, queue, dropped count, HTTP, Wi-Fi, configuration and loader state |
| `PING` | PONG |
| `SYNC` | Request a cloud configuration fetch, rate limited |
| `HEALTH` | Request heartbeat |
| `HELP` | Supported commands |
| `POLL` / `POLL ALARM` | Request ALARM READ if exactly one station is assigned |
| `POLL !c22d7fec` | Target an approved node for alarm reading; substitute the current ID |
| `STATUS !c22d7fec` | Cached status of the specified approved node |
| `POLL PUMP !c22d7fec` | Request PUMP READ replay from the specified approved node; requires compatible field firmware, not yet released for the two-pump RAK |

A submitted poll is not proof of a station reply or cloud receipt. Pump rescue and alarm rescue are independent V2 commissioning settings; the legacy gateway polling fields only apply to V1. Station commands are sent directly to the field radio: `VERSION`, `READ`, `ALARM READ`, `STATUS`, `DIAG`, `PING`, `HELP`; `VOLTAGE` is available on the analog alarm builds. Confirm the station version before using V2 threshold commands. No remote pump calibration is claimed.

### Pump limitations

Cloud receiver and dashboard are deployed for FLP2; no actual pump samples yet. RAK V3 pump acquisition/encoder and remote calibration writes are not released. The dashboard records calibration and thresholds but does not push them to the RAK. Retain existing local alarm; software/OTA evidence is not physical commissioning. Gateway queues are bounded RAM, not a durable outage spool.

The inherited V1 reference below is historical and does not define V2's current node allowlist.


## Historical V1 reference (not current V2 configuration)

Dedicated Heltec WiFi LoRa 32 V4 OLED / ESP32-S3 gateway. Based on the Moab V20 application and independent CCA_PULL_1 OTA loader. **Test candidate, not commissioned.** No changes to Moab firmware, other radio mappings, client alarms or watershed data. Screenless or TFT hardware requires a separate validation.

## Test radio

Only RAK node `!48d70845` (1222051909), presently named Cottonwood Relay 2, is allowed for FLA1 alarm intake/polling. Intended future station Doctor Creek, Fishlake NF. No rename or reassignment of existing watershed records. Do not repurpose a deployed relay until its original duties are retired. Test packet storage is separate from commissioned client readings.

- [RAK field firmware](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-v1)
- [Gateway CI](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_fishlake_gateway_v1.yml?query=branch%3AFishlake-Sentinel-Gateway-v1)
- [Verified firmware downloads](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Gateway-v1/downloads/Fishlake-Sentinel-Gateway-v1) (appears only after successful CI and publication)
- Application BIN for an already configured gateway; companion ZIP for USB installation with the correct flash manifest. Never flash inherited Moab V20 downloads as Fishlake V1. Verify BUILD.txt and SHA256SUMS.txt.
- New hardware needs initial USB setup, correct 16 MB partition layout and a separately installed/verified CCA_PULL_1 loader in OTA_1 for signed cloud OTA. Do not overwrite the loader with a generic OTA_1 application. No loader-ready claim until queried on actual device. Use [Moab V20 reference](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v20) and [loader source](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Gateway-v1/tools/cca_remote_ota).

## Setup

1. Install the verified Fishlake application; attach US915 antenna; pair with Meshtastic app. Set US region, CLIENT role (always available for gateway), matching LongFast channel and frequency slot on both radios (default PSK supported for ordinary direct commands). Exchange NodeInfo/PKI keys before testing; automatic alarm telemetry requires PKI and is addressed only to FSLKBSN !92543130. Disable power saving. Configure facility Wi-Fi.
2. Configure a **new Fishlake-only** credential through local USB. No production Moab credential is embedded in the firmware. V1 uses the stock CLI MQTT-password message solely as a local provisioning transport; a dedicated NVS namespace holds the 30-character token (fl_ plus 27 URL-safe random characters). It is not written into MQTT configuration or exposed through normal configuration readback. MQTT is compiled out. Keep access to radio config restricted. Do not use your normal MQTT or Wi-Fi password. Generate the token locally and set the Cloudflare Worker's secret `FISHLAKE_GATEWAY_KEY` to the same value (never put it in GitHub or public settings). From local Meshtastic CLI use `--set mqtt.password <YOUR_FISHLAKE_TOKEN>` via USB with the stock MQTT enabled field false. The gateway only accepts this provisioning operation from a local client, not a remote mesh admin. Verify SYNC/health, not password readback. Avoid command history if possible. Cloudflare will return 503 until this secret is set. Time must synchronize via NTP before certificate-validated HTTPS.
3. Use low-voltage jumper testing on the RAK with no mains attached. Check the gateway receives direct PKI PRIVATE_APP FLA1 BOOT/CHANGE/HEARTBEAT packets, ALARM and NORMAL, and DM reply. Confirm radio and cloud separately. Keep all alerts disabled.

## Gateway features and commands

The V20 R14 decoded direct-message routing rules are retained: PKI channel 0 or legacy channel 0/1, direct to this gateway only. FLA1 automatic alarms are 24-byte PRIVATE_APP packets addressed to the designated gateway, with PKI required; no public text broadcast. Only PKI FLA1 DM readings from the allowlisted RAK enter the database. Operator commands are read-only and rate-limited. Normal channel encryption is not treated as an identity check. No watershed sensor polling or local HOBO/AQ collection; no automatic Moab config import. Stock Meshtastic RF, Wi-Fi, BLE and device features retained. Existing V20 watchdog/network recovery, TLS diagnostics and remote OTA stage mechanism reused; Fishlake cloud requests use certificate validation and a separate credential/endpoint.

| Direct message to gateway | Result |
| --- | --- |
| VERSION | Fishlake Sentinel Gateway V1 |
| STATUS / DIAG | Last observed alarm state, RX age, queue, dropped count, HTTP status, Wi-Fi, config version, loader readiness |
| PING | PONG |
| POLL / POLL FISHLAKE / POLL DOCTOR CREEK / POLL ALARM / POLL READ | Send ALARM READ to the sole test node |
| SYNC | Request cloud config refresh (rate limited) |
| HEALTH | Request gateway heartbeat |
| HELP | Command list |

DM commands are case-insensitive, direct-to-gateway, rate limited; no arbitrary remote station target, no unauthenticated reboot or destructive action. POLL acknowledgment indicates mesh submission, not a received response. STATUS shows the latest received sample, not guaranteed current status. DM replies are recorded separately from autonomous reports by reason.

Missing automatic heartbeat: default 5 minutes; poll immediately after overdue, subject to scheduler and rate limits, up to 3 attempts 30 seconds apart, then space retries at configured interval. DM reply does not reset the autonomous heartbeat deadline. A successful DM spaces subsequent rescue attempts at the configured interval. Remote config allows only node 1222051909, poll intervals 5/10/15/30/60 minutes, on/off, verbose health, preventive reboot 0/12/24/168 hours (default off). Remote settings refresh every five minutes. Default state UNKNOWN before first reading. Alarm event queue: 128 entries in RAM, oldest dropped if full, visible loss counter, exponential upload retry. Not durable across gateway reboot or prolonged outage. No guarantee of email delivery or capture of every event.

## Cloudflare

Dedicated worker `cces-fishlake-sentinel`, endpoint `https://cces-fishlake-sentinel.raspy-lake-a7f4.workers.dev`. Uses existing cces-monitor D1 with only three isolated test tables: fishlake_sentinel_config, fishlake_sentinel_test_packets, fishlake_sentinel_health. No live alert email and no writes to commissioned readings. DB schema and Worker source in cloudflare/cces-fishlake-sentinel. Actual receive UTC at gateway when synchronized plus cloud receipt time; preserve reason, raw, seq, node uptime, RSSI/SNR and loss counters. Duplicates suppressed by node/packet/uptime/seq. No inference that UNKNOWN or absence of power means safe. Dedicated remote controls stored in fishlake_sentinel_config, not Moab configuration. Operator UI integration remains future work.

OTA: disabled by default. Only dedicated Fishlake application release versions, pinned GitHub raw publication commits in the Fishlake downloads directory, SHA-256 and a signed manifest can authorize OTA. Existing loader enforces reserved region/hash and bounded retries. Gateway defers staging while alarm queue nonempty; loader must be independently verified. Cloud approval belongs to the operator, not the field node. Keep OTA disabled during acceptance. Health response confirms successful application boot only after real cloud response. There is no automatic OTA activation in this release.

## Acceptance checklist

- CI compilation, parser tests and binary/checksum publication.
- Actual new gateway USB installation and loader readiness, private channel, Wi-Fi/NTP/TLS; RAK alarm ON/OFF/boot-asserted tests, DM and automatic packets; unrelated nodes ignored.
- Offline Wi-Fi, queued packets/retry, unknown state, missing autonomous heartbeat, stale gateway, reconnection; compare real D1 rows with radio packets.
- Verify distinct gateway config and signed OTA on the actual hardware before remote deployment; don't approve OTA until field test passes.
- After acceptance, separately authorize the node-to-Doctor Creek assignment, production ingestion, dashboard, and failure/offline email alerts. Test-only until then.

## In-place V1 routing correction (December 10, 2026)
Both Fishlake V1 apps must be updated together; old text broadcasts are deliberately rejected. No special channel is needed for commands. Test RAK !48d70845 sends binary alarms to Heltec !92543130 only, and requests mesh acknowledgments. Exchange node public keys; missing keys prevent telemetry submission and preserve pending edges subject to the existing bounded RAM FIFO. Ordinary DMs follow Moab V20 R14 channel rules; text read replies are admitted to the alarm database only when direct PKI from the test node. Mesh acknowledgments are not database acknowledgments. Cloudflare schema, HMAC manifest, single-node scope and independent CCA_PULL_1 loader remain unchanged. The OTA loader is installed once at 0x650000; app-only USB at 0x10000 preserves it. On a provisioned gateway, local LAN CLI `py -m meshtastic --host <IP> --ota-update <BIN>` uses the same V20 loader mechanism; signed cloud OTA requires a live authenticated health report and one-shot approval of an immutable release URL. Do not use generic OTA that overwrites the recovery loader. Physical verification remains pending.

### One-time USB loader installation and Wi-Fi updates
The V1 publication workflow builds the same pinned upstream CCA_PULL_1 loader and overlay as the Moab V20 branch, checks its application magic, marker and 640 KiB protected-region size, and publishes `CCA-Heltec-Remote-Loader.bin` with SHA256SUMS.txt. This is a separate application image, not the gateway application. On the known 16 MiB Heltec V4 with the standard Meshtastic partition table (OTA_0 0x10000, OTA_1 0x650000), flash only after the corrected application/loader manifests pass. Preserve NVS. Example PowerShell, substitute the actual COM port:

```powershell
py -m esptool --chip esp32s3 --port COM20 --baud 460800 write-flash 0x10000 "$env:USERPROFILE\Downloads\Fishlake-Sentinel-Gateway-v1.bin"
py -m esptool --chip esp32s3 --port COM20 --baud 460800 write-flash 0x650000 "$env:USERPROFILE\Downloads\CCA-Heltec-Remote-Loader.bin"
```

Verify `DIAG` reports OTA ready, then configure Wi-Fi and the Fishlake credential. For local Wi-Fi update, use the Moab V20 CLI `py -m meshtastic --host <LAN_IP> --ota-update <verified_application.bin>` with competing cloud approval off. For cloud update, configure the existing Fishlake D1 row with an explicitly approved immutable release URL, SHA-256, and version; the Worker signs it and disables approval only upon matching authenticated installed/verified boot. The Worker JSON API and database schema do not change with this RF correction. No production client readings or email alerts enabled. Loader source remains independently maintained; no new loader algorithm introduced.

## Two-radio V1 extension
RAK !48d70845 and Seeed !c22d7fec (3257761772) use the same FLA1 format and the same Heltec !92543130. Separate per-node freshness, state, duplicate cache and rescue-poll timers; uploads include actual sender node. `POLL RAK`, `POLL SEEED` (or `POLL SEED`), `STATUS RAK`, `STATUS SEEED`; `POLL FISHLAKE` remains a RAK alias. `STATUS` summarizes both. Cloud config advertises both only to dual-capable firmware; existing poll enable/interval applies to both, with independent timers. Separate Seeed test table preserves all existing RAK records, no production assignment. The dedicated Worker must be deployed with the new schema before Seeed telemetry is sent. No changes to Moab, remote OTA protocol or loader partition. Physical verification pending.
## Fishlake Operations web controls (V1 update)
The dedicated Fishlake Operations page uses /api/fishlake behind the existing Cloudflare Access login. Cloud settings and firmware approvals remain exclusive to heltec-fishlake. Gateway health now reports poll_protocol=2, force_poll_revision and force_poll_status. A cloud Read now revision submits ALARM READ once, persists the submitted revision across reboot, and reports submitted/answered/timed-out separately. It is received at the next five-minute config sync; a private DM SYNC can accelerate that sync. The page requires a recent protocol-2 heartbeat before enabling the button. Existing automatic rescue polling, PKI telemetry, 128-entry RAM upload queue, remote loader and ordinary DMs are unchanged. No OTA install is automatically approved by this source update.

## V1 event ordering correction
Gateway status compares source event uptime, including uint32 wrap, before sequence. A delayed UNKNOWN or NORMAL cannot replace a newer observation merely because it arrived last. BOOT with reset counters starts a new source epoch; fresh DM reads also prevent older queued events from replacing their state. Raw late packets still upload for history and duplicate IDs remain suppressed. The wire format remains V1. V1 has no explicit boot identifier, so ambiguous cross-boot packets remain a protocol limitation.

Doctor Creek station replacement: POS Seed !c22d7fec is the sole active station. The legacy RAK is excluded from intake and polling. Default POLL/STATUS and cloud force polls target the Seeed; health advertises polling protocol 3. The legacy ID remains only as a wire-format constant for old package compatibility.
