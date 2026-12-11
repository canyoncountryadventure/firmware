# Meshtastic field firmware — releases, downloads and operations

## Fishlake release status — December 11, 2026

This family is independent of Moab watershed firmware. Do not cross-flash.

December 11, 2026 MST: Fishlake gateway !92543130 reported `FISHLAKE-GATEWAY-V2`, installed release `fishlake-sentinel-gateway-v2-bridge1`, loader ready, polling protocol 4 and registry revision 11 acknowledged at 15:20:27 MST. Doctor Creek's sole applied station is Seeed !c22d7fec; gateway alarm rescue enabled at 5 min and pump rescue disabled. No new automatic or DM readings reported in that heartbeat; no FLP2 pump rows yet. The live server presently permits one station (or an empty registry); the firmware protocol supports up to four, but multi-station service is not commissioned.

| Build | Purpose / status |
|---|---|
| [Heltec V1](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Gateway-v1) | Historical alarm-only gateway, superseded by V2 on Fishlake |
| [Heltec V2](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Gateway-v2) | Installed via signed OTA; remote registry acknowledgement verified; physical acceptance pending |
| [V1-to-V2 OTA bridge](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Gateway-v2-ota-bridge) | Same V2 bytes in legacy path; not a separate application |
| [RAK Sentinel V1](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-v1) | Published digital alarm-only build; no pump readings |
| [RAK/Seeed Sentinel V2](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-v2) | Analog alarm threshold source; RAK and Seeed V2 release files not verified/published at audit; no pump encoder |
| [Seeed Sentinel V1](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Seeed-v1) | Analog alarm-only build for currently assigned Seeed node; actual running station version not confirmed |
| RAK two-pump V3 | Not released; ADS1115 acquisition, FLP2 encoding and authenticated calibration integration still required |

- [V2 application BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3e8d90dfbd5334092a084f9df737903cdf90a2f5/downloads/Fishlake-Sentinel-Gateway-v1/Fishlake-Sentinel-Gateway-v2.bin) (immutable V1-compatible OTA bridge; SHA-256 `f97f1a4a1a2df0130ea0bdc1af67d1c59525d5dca7ed837b64e0c56b66b2ed41`).
- [Native V2 packages and manifest](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Gateway-v2/downloads/Fishlake-Sentinel-Gateway-v2) (build source `cf9dfb538f7c9cef6b7ae6d23ae47f89b6c77ec6`, CI run [48882976253](https://github.com/canyoncountryadventure/firmware/actions/runs/48882976253)).
- [Protocol and FLP2 design](https://github.com/canyoncountryadventure/firmware/blob/Fishlake-Sentinel-Gateway-v2/docs/FISHLAKE_GATEWAY_V2.md).
- [Fishlake administration](https://fishlake.canyoncountryecological.com/#admin) and [email settings](https://fishlake.canyoncountryecological.com/#notifications).

Historical watershed catalog below is retained; its older status dates are not a new verification of every build.


## Heltec V21 polling audit — December 7, 2026 MST

- [V21 source, command matrix and release downloads](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v21) and [verification workflow](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_cca_heltec_gateway_v21.yml). Candidate, not yet approved for OTA. Download links appear in the V21 README only after successful compilation and regression checks.
- Direct-message `POLL <station> <measurement>` to Heltec Hub `!a35a4bf4`; V21 adds measurement result replies, battery request correlation, explicit optional AIR, current South Cottonwood DYP02 and independent pH rescue. See the version-specific guide for supported sensors and command aliases.
- The production polling tab now includes a command builder and explicit measurement choices. New options require a fresh V21 heartbeat; existing schedules are preserved. The running V20 R14 remains the operational baseline.
- The newest archived V20 build is [R17 BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/c727d1cdaac0f79b9ade7fe06e467478ec0c978b/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-07-26-r17.bin), [ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/c727d1cdaac0f79b9ade7fe06e467478ec0c978b/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-07-26-r17.zip), [BUILD.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/c727d1cdaac0f79b9ade7fe06e467478ec0c978b/downloads/Heltec-Gateway-v20/BUILD.txt). R14 remains the verified-running image; R17 is a documentation-triggered rebuild, not evidence of a physical upgrade.

## South Cottonwood replacement — December 7, 2026 MST

- Active station: **South Cottonwood**, former DYP 2, RAK4631/DYP-A08, `!636eb002` (1668198402). Private view only; automatic 60-minute telemetry continues via the existing DYP ingestion path in `cces-monitor`. No R14 rescue-poll or scheduled-DM support is claimed for this node.
- Retired station: **South Cottonwood (historical)**, `!65165646` (1695962694), destroyed in the flash flood. Preserve all 581 original telemetry rows and the original version 2 rating and two field points (0.85 ft → 6.6 cfs; 7.8 ft → 4,000 cfs). The old radio is blocked from new dashboard polling schedules and native ingestion is paused. Archive is private; no old observations are copied to the new node.
- Reassignment cutoff: 2026-12-08 01:52:26 UTC (December 7, 6:52:26 PM MST). Pre-cutover DYP2 bench/previous-site observations are retained in the DYP database but excluded from the new creek record. The Castle Valley Diversion station remains, with the DYP2 link removed.
- Replacement rating: `creek_stations.rating_curve` is NULL; no calibration points for 1668198402. New field points belong to this node's separate `creek_rating_measurements` record. Only explicitly valid calibrated DYP stage is converted to feet; discharge remains unavailable until a new active rating exists. Raw distance is not stage. The original rating never transfers to the replacement. The historical view defaults to 90 days to include the old record.
- Dashboard, registry, private API filters and monitoring source were updated. No radio flash, physical radio-name change, or external partner export expansion was performed. Existing archived partner-share scope is unchanged. Native watershed alert rules do not yet evaluate the separate DYP feed; no replacement notification rule was enabled.

## Station identity update — December 7, 2026 (MST)

| Current display name | Previous display name | Node ID | Decimal node number |
| --- | --- | --- | ---: |
| Castle Creek at Castleton | Castle Valley 3 | `!26966f7a` | 647393146 |
| Small Seed | Castle Valley 1 | `!6459c5bf` | 1683604927 |
| DYP01 | Castle Valley 2 | `!55ca0677` | 1439303287 |

Display names changed only; node identity, telemetry history, rating configuration, polling modes and intervals, and public/private visibility remain unchanged. Existing Heltec V20 R14 radio command aliases such as `CV3` remain valid; use `POLL CV3 READ ALL` or `SCHED 1 CV3 1HR HOBO` as documented. The rename does not require a firmware flash. The Castle Valley client/workspace and Castleton site name are unchanged.

**Updated December 7, 2026 (MST).** Choose hardware and sensor purpose first. This index distinguishes published packages, installation evidence and unfinished physical acceptance. A higher version number in another family is not an upgrade for your board.

## Which version to use

| Hardware / job | Version and status |
| --- | --- |
| Moab Heltec V4 OLED gateway, PMS5003 + AHT20 | [V20 R14](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v20): verified running OTA; CV3 targeted dual-HOBO polling and cloud schedule; wired AQ support. Full unattended acceptance pending. |
| Same gateway without wired AQ; rollback retaining missed-transmission timing | [V19 R1](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v19): prior verified signed OTA installation; elapsed per-station rescue polling. |
| Historical Cloudflare endpoint migration | [V18 R1](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v18): earlier clock-aligned rescue behavior. |
| RAK4631/RAK19007, MX2001 + MX2501 with optional ultrasonic | [V12](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v12): December 6 release; persistent case-insensitive WATER OFF/ON; build/package verified; DYP BLE/watchdog incident unresolved; bench validation before unattended use. |
| RAK4631/RAK19007, prior ultrasonic + two-HOBO release | [V11 corrected e8ee933](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v11): published, corrected build bench-tested and initially deployed at Pack Creek; rollback option; DYP2 returned to BLE on V11 but cause of incident unproven. |
| Original SEN0313/A01NYUB and MB7388 two-sensor reference | [Frozen V7](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v7): established working reference; V6 archive downloads are not V7. No public V7 binary directory verified. |
| RAK DYP-A08 / adaptive sampling | [V8 driver expansion](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v8) / [V9 adaptive/QC](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v9); [V10](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v10) adds rolling WATER READ. Use each station's confirmed setup. |
| RAK4631 HOBO only, one assigned logger | [Safe V7 R2](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v7): published corrected single-logger build; exact-build physical acceptance pending. |
| Chew can node: Seeed XIAO nRF52840 + Wio-SX1262, dual HOBO | [Original Safe V8](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v8): published configuration-journal build. R3 withdrawn; dual-logger reliability/power-cut acceptance pending. |
| Same Chew can hardware with optional AHT20-compatible air sensor | [Safe V9](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v9): packages published, exact-image field acceptance pending; CV3 dual-HOBO DM records observed. Uses AIR commands, not Heltec AQ commands; uppercase targeted HOBO commands. |
| Experimental pH decoding | [MX2501 Lab V1](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-MX2501-Lab-v1): laboratory reference, not a production recommendation. |
| Soil, standalone distance or drone updater | Choose the exact family from the catalog below. A drone Scout image belongs on its separate flasher, not the station. |

## Verified download entry points

Links below use immutable publication commits. Download the manifest alongside the matching application; compare SHA-256 before installation.

| Release | Application | Companion / OTA | Manifest |
| --- | --- | --- | --- |
| Heltec V20 R14 (current) | [Dated BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/33f9a6693e23ff903919ba645ccbb11e6a11eb37/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-07-26-r14.bin) | [Companion ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/33f9a6693e23ff903919ba645ccbb11e6a11eb37/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-07-26-r14.zip) | [BUILD.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/33f9a6693e23ff903919ba645ccbb11e6a11eb37/downloads/Heltec-Gateway-v20/BUILD.txt) |
| Heltec V20 R1 (historical) | [Dated BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3dd70821611a27a32c5c8013d94bdcb4913b46b0/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-02-26-r1.bin) | [Companion ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3dd70821611a27a32c5c8013d94bdcb4913b46b0/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-02-26-r1.zip) | [BUILD.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3dd70821611a27a32c5c8013d94bdcb4913b46b0/downloads/Heltec-Gateway-v20/BUILD.txt) |
| Heltec V19 R1 | [Dated BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/aa910202d4471aa591d7acab89eaaaa9e8eef73f/downloads/Heltec-Gateway-v19/Heltec-Gateway-v19-12-02-26-r1.bin) | [Companion ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/aa910202d4471aa591d7acab89eaaaa9e8eef73f/downloads/Heltec-Gateway-v19/Heltec-Gateway-v19-12-02-26-r1.zip) | [BUILD.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/aa910202d4471aa591d7acab89eaaaa9e8eef73f/downloads/Heltec-Gateway-v19/BUILD.txt) |
| RAK dual-HOBO V12, ultrasonic OFF/ON | [Dated UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a77d460b9f1ddf6f78b70374dc62a00e5b9b78db/downloads/RAK-HOBO-v12/field-rak-water-hobo-v12-12-06-26-987ae78-unified.uf2) | [Nordic OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a77d460b9f1ddf6f78b70374dc62a00e5b9b78db/downloads/RAK-HOBO-v12/field-rak-water-hobo-v12-12-06-26-987ae78-unified-OTA.zip) | [SHA256SUMS.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a77d460b9f1ddf6f78b70374dc62a00e5b9b78db/downloads/RAK-HOBO-v12/SHA256SUMS.txt) |
| RAK dual-HOBO water V11 corrected | [Dated UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/39f7a533c403869c464fa0174ece8e09ea06b6f5/downloads/RAK-HOBO-v11/field-rak-water-hobo-v11-12-01-26-e8ee933-unified.uf2) | [Nordic OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/39f7a533c403869c464fa0174ece8e09ea06b6f5/downloads/RAK-HOBO-v11/field-rak-water-hobo-v11-12-01-26-e8ee933-unified-OTA.zip) | [SHA256SUMS.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/39f7a533c403869c464fa0174ece8e09ea06b6f5/downloads/RAK-HOBO-v11/SHA256SUMS.txt) |
| RAK HOBO Safe V7 R2 | [Dated UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/RAK-HOBO-Safe-v7-2026-12-01.uf2) | [Nordic OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/RAK-HOBO-Safe-v7-2026-12-01-OTA.zip) | [BUILD.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/RAK-HOBO-Safe-v7-2026-12-01-BUILD.txt) |
| Seeed original V8 | [UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/Seeed-HOBO-Safe-v8.uf2) | [Nordic OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/Seeed-HOBO-Safe-v8-OTA.zip) | [BUILD.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/Seeed-HOBO-Safe-v8-BUILD.txt) |
| Seeed V9 AHT | [UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/Seeed-HOBO-Safe-v9.uf2) | [Nordic OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/Seeed-HOBO-Safe-v9-OTA.zip) | [BUILD.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/Seeed-HOBO-Safe-v9-BUILD.txt) |

Seeed V7's old UF2/ZIP/manifest targets were never published; they are no longer presented as usable download links. V8 is its published successor. This audit checked 147 distinct firmware-repository download references by GitHub directory metadata: 144 existed; three unpublished Seeed V7 references were removed. Existing file presence is not a new binary rehash or field test. Build manifests supply integrity values.

## Heltec operations now in use

Send `AQ AUTO 60` to Heltec Hub for **hourly wired-sensor uploads**. `AQ READ`, `AQ STATUS` and `AQ DIAG` return the same cached sensor summary; `AQ AUTO OFF` stops uploads, not sampling or the fan. The AHT20 is sampled about every 10 seconds; the PMS frame rate is sensor-controlled. Hourly reports are snapshots, not hourly averages.

Moab current temperature uses the **wired AHT20 in °F**, with relative humidity in %, PM1/PM2.5/PM10 in µg/m³, charts, tables and CSV. HOBO temperature history remains separate. AQ DM temperature is currently °C. Moab remains private; manual AQ READ does not itself write the cloud record.

V19/V20 Auto DM rescue uses each station's saved interval since its last valid automatic sensor report. No top-of-hour wait or additional 60-minute minimum. `AUTO DM PACK 1HR` sets the gateway's expected interval; it does not change the field logger. `AQ AUTO 60` is independent of those station rescue settings.

The [V20 README](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v20) contains exact wiring, SHA-256, a complete Windows/VS Code Wi-Fi update command and rollback. Use the current Meshtastic CLI's `--ota-update` on the existing CCA loader; do not use Arduino espota.py or factory erase. A local Wi-Fi flash can leave the cloud's applied OTA label on V19. `HELTEC-GATEWAY-V14` remains a compatibility string; `AQ V20` and the verified artifact identify this manual installation.

### Current field quick reference (December 7)

- **Heltec V20 R14:** [Monitor](https://monitor.canyoncountryecological.com/) > DM polling > Additional scheduled DM polls. CV3 stage/pH use All HOBOs at 1 hr (`SCHED 1 CV3 1HR HOBO` via radio). New slot polls on application when scheduler available, then repeats from cycle start; device and cloud revisions must match. The existing CV3 temperature-only rescue does not monitor both logger deadlines. Gateway preventive reboot control was 168 h in the latest checked configuration; distinct from station watchdogs.
- **Seeed V9:** for dual HOBO, lock and connect MX2001 first, then `LOCK MX2501 <actual MAC>`. Verify `READ MX2001`, `READ MX2501`, `READ ALL`. Use uppercase for targeted commands. `AIR AUTO OFF` for no wired AHT. Preventive reboot at 12 h plus 0–600 s stagger and drain; 90 s hardware watchdog.
- **RAK V12:** `WATER OFF` for logger-only, `HOBO BLE OFF` for ultrasonic-only, confirm both logger reads if assigned. V11 does not honor the V12 WATER OFF record. Both have 12 h preventive reboot (plus drain) and separate 90 s watchdog. The DYP BLE incident has no established cause; preserve settings and bench-check before unattended deployment. Safe V7 R2 is single-logger only.
- **Older branches:** retain historical version-specific downloads and instructions. Do not mistake an older branch's dated status for the current release. This December 7 update is documentation only, not a new binary build or deployment.

## Update formats and device boundaries

| Device | Normal application update |
| --- | --- |
| Heltec V4 OLED | Matching application BIN through its existing CCA signed/local OTA flow. Companion ZIP is not Nordic DFU. Preserve the independent loader. |
| RAK4631 | Matching application UF2 on USB bootloader, or intact Nordic application-only OTA ZIP for BLE DFU. |
| Seeed Chew can node | Matching application UF2 or intact Nordic OTA ZIP. See V8's operator-tested DFU → XIAO_DFU procedure and board-ID-specific bootloader notes. |
| Drone flasher | Matching separate Scout/flasher firmware and intended embedded target package. |

Application updates do not implicitly upgrade the bootloader. Preserve identity/PKI, channels, logger MAC locks, calibration and saved configuration. Confirm the custom VERSION reply after an update. Do not substitute an official stock application merely because its Meshtastic baseline version is similar.

## Complete version catalog

Each branch README retains its version-specific commands, wiring and historical notes. The December 2 release-status block takes precedence over earlier claims such as “current release.” Previous deployment descriptions mentioning Vercel/Neon are historical; current watershed ingestion runs on Cloudflare.

### Heltec gateways

| Branch | Version-specific documentation |
| --- | --- |
| [Heltec-Gateway-v1](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v1) | CCA Heltec Sensor Gateway |
| [Heltec-Gateway-v2](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v2) | CCA Heltec Sensor Gateway v2 |
| [Heltec-Gateway-v4](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v4) | CCA Heltec Sensor Gateway v4 |
| [Heltec-Gateway-v5](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v5) | CCA Heltec Sensor Gateway V5 |
| [Heltec-Gateway-v6](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v6) | CCA Heltec Sensor Gateway V6 |
| [Heltec-Gateway-v7](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v7) | CCA Heltec Sensor Gateway V7 |
| [Heltec-Gateway-v8](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v8) | CCA Heltec Sensor Gateway V8.2 |
| [Heltec-Gateway-v9-hour-boundary](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v9-hour-boundary) | CCA Heltec Gateway V9 Clock (historical label) |
| [Heltec-Gateway-v9-opt-in](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v9-opt-in) | CCA Heltec Sensor Gateway V9 (historical label) |
| [Heltec-Gateway-v10](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v10) | Heltec Gateway V10 — Cloudflare + Remote Management |
| [Heltec-Gateway-v11](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v11) | CCES Heltec Gateway V11 |
| [Heltec-Gateway-v12](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v12) | CCES Heltec Gateway V12 — Reset Diagnosis and Auto-DM Reporting |
| [Heltec-Gateway-v13](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v13) | Heltec Gateway V13 |
| [Heltec-Gateway-v14](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v14) | Heltec Gateway V14 — production candidate |
| [Heltec-Gateway-v15](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v15) | Heltec Gateway V15 — additive RAK V9 DQ1 telemetry support |
| [Heltec-Gateway-v16](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v16) | Heltec Gateway V16 — MX2501 PH1 ingest |
| [Heltec-Gateway-v17](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v17) | Heltec Gateway V17 R5 — targeted HOBO polling and watershed pH |
| [Heltec-Gateway-v18](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v18) | Heltec Gateway V18 — Cloudflare watershed uploads |
| [Heltec-Gateway-v19](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v19) | Heltec Gateway V19 — poll when a transmission is missed |
| [Heltec-Gateway-v20](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v20) | Heltec Gateway V20 — wired air quality (PMS5003 + AHT20) |

### RAK HOBO-only and laboratory

| Branch | Version-specific documentation |
| --- | --- |
| [RAK-HOBO-MX2501-Lab-v1](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-MX2501-Lab-v1) | RAK HOBO MX2501 Lab V1 — experimental decoding (2026-12-01) |
| [RAK-HOBO-Safe-v1](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v1) | RAK HOBO Safe v1 |
| [RAK-HOBO-Safe-v2](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v2) | RAK HOBO Safe v2 |
| [RAK-HOBO-Safe-v3](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v3) | RAK HOBO Safe v3 |
| [RAK-HOBO-Safe-v4](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v4) | RAK HOBO Safe v4 |
| [RAK-HOBO-Safe-v5](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v5) | RAK-HOBO-Safe-v5 — Field BLE Recovery V5.1 (2026-11-05) |
| [RAK-HOBO-Safe-v6](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v6) | RAK-HOBO-Safe-v6 — experimental four-model HOBO firmware |
| [RAK-HOBO-Safe-v7](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v7) | RAK-HOBO-Safe-v7 — four-model HOBO Safe release candidate |

### RAK water distance + HOBO

| Branch | Version-specific documentation |
| --- | --- |
| [RAK-Water-Distance-HOBO-v1](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v1) | RAK Water Distance + HOBO v1 |
| [RAK-Water-Distance-HOBO-v2](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v2) | RAK Water Distance + HOBO v2 |
| [RAK-Water-Distance-HOBO-v3](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v3) | RAK Water Distance + HOBO v3 |
| [RAK-Water-Distance-HOBO-v4](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v4) | RAK Water Distance + HOBO v4 |
| [RAK-Water-Distance-HOBO-v5](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v5) | RAK Water Distance + HOBO V5 |
| [RAK-Water-Distance-HOBO-v6](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v6) | CCA RAK Water Distance + HOBO V6 |
| [RAK-Water-Distance-HOBO-v7](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v7) | RAK Water Distance + HOBO V7 — FINAL WORKING RELEASE FOR THE TWO ORIGINAL SENSORS |
| [RAK-Water-Distance-HOBO-v8](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v8) | RAK Water Distance + HOBO V8 |
| [RAK-Water-Distance-HOBO-v9](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v9) | RAK Water Distance + HOBO V9 |
| [RAK-Water-Distance-HOBO-v10](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v10) | RAK Water Distance + HOBO V10 |
| [RAK-Water-Distance-HOBO-v11](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v11) | RAK Water Distance + Dual HOBO V11 |

### RAK soil and standalone distance

| Branch | Version-specific documentation |
| --- | --- |
| [RAK-Soil-Moisture-HOBO-v1](https://github.com/canyoncountryadventure/firmware/tree/RAK-Soil-Moisture-HOBO-v1) | RAK Soil Moisture + HOBO v1 |
| [RAK-Soil-Moisture-HOBO-v2](https://github.com/canyoncountryadventure/firmware/tree/RAK-Soil-Moisture-HOBO-v2) | RAK Soil Moisture + HOBO v2 |
| [RAK-Soil-Moisture-HOBO-v3](https://github.com/canyoncountryadventure/firmware/tree/RAK-Soil-Moisture-HOBO-v3) | RAK Soil Moisture + HOBO v3 |
| [RAK-Soil-Moisture-HOBO-v4](https://github.com/canyoncountryadventure/firmware/tree/RAK-Soil-Moisture-HOBO-v4) | RAK Soil Moisture + HOBO v4 |
| [RAK-Water-Distance-v1](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-v1) | RAK Water Distance v1 |
| [RAK-Water-Distance-v2](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-v2) | RAK Water Distance v2 |

### Seeed HOBO

| Branch | Version-specific documentation |
| --- | --- |
| [Seeed-HOBO-Safe-v1](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v1) | Seeed HOBO Safe v1 |
| [Seeed-HOBO-Safe-v2](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v2) | Seeed HOBO Safe v2 |
| [Seeed-HOBO-Safe-v3](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v3) | Seeed HOBO Safe v3 |
| [Seeed-HOBO-Safe-v4](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v4) | Seeed HOBO Safe v4 |
| [Seeed-HOBO-Safe-v5](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v5) | Seeed-HOBO-Safe-v5 — Field BLE Recovery V5.1 (2026-11-04) |
| [Seeed-HOBO-Safe-v6](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v6) | Seeed-HOBO-Safe-v6 — four-model HOBO Safe release candidate |
| [Seeed-HOBO-Safe-v7](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v7) | Seeed HOBO Safe V7 — persistent-configuration recovery |
| [Seeed-HOBO-Safe-v8](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v8) | Seeed HOBO Safe V8 — dual HOBO monitoring with V7 persistence |
| [Seeed-HOBO-Safe-v9](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v9) | Seeed HOBO Safe V9 — dual HOBO + AHT air temperature/humidity |

### Seeed distance variants

| Branch | Version-specific documentation |
| --- | --- |
| [Seeed-Water-Distance-HOBO-v1](https://github.com/canyoncountryadventure/firmware/tree/Seeed-Water-Distance-HOBO-v1) | Seeed Water Distance + HOBO v1 |
| [Seeed-Water-Distance-HOBO-v2](https://github.com/canyoncountryadventure/firmware/tree/Seeed-Water-Distance-HOBO-v2) | Seeed Water Distance + HOBO v2 |
| [Seeed-Water-Distance-HOBO-v3](https://github.com/canyoncountryadventure/firmware/tree/Seeed-Water-Distance-HOBO-v3) | Seeed Water Distance + HOBO v3 |
| [Seeed-Water-Distance-HOBO-v4](https://github.com/canyoncountryadventure/firmware/tree/Seeed-Water-Distance-HOBO-v4) | Seeed Water Distance + HOBO v4 |
| [Seeed-Water-Distance-v1](https://github.com/canyoncountryadventure/firmware/tree/Seeed-Water-Distance-v1) | Seeed Water Distance v1 |
| [Seeed-Water-Distance-v2](https://github.com/canyoncountryadventure/firmware/tree/Seeed-Water-Distance-v2) | Seeed Water Distance v2 |

### Drone flashing

| Branch | Version-specific documentation |
| --- | --- |
| [Remote-Drone-Flashing](https://github.com/canyoncountryadventure/firmware/tree/Remote-Drone-Flashing) | Remote Drone Flashing |
| [Remote-Drone-Flashing-v2](https://github.com/canyoncountryadventure/firmware/tree/Remote-Drone-Flashing-v2) | HOBO Drone Flashers — Current V5.1 |

## Historical recovery documentation

<details>
<summary>Earlier index and field-self-recovery implementation notes (historical; not current release selection)</summary>

# Meshtastic field firmware — current published releases

**Release index verified December 1, 2026.** Select the correct hardware and purpose. RAK water-distance V11 and RAK HOBO-only V7 are distinct applications. The source branches contain full installation, commands, recovery behavior and field acceptance notes. This index links immutable publication commits, not mutable generic filenames.

| Firmware | Intended hardware and scope | Release evidence |
|---|---|---|
| [RAK Water Distance + HOBO V11](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v11) | RAK4631/RAK19007; ultrasonic + two assigned HOBO loggers | CI passed; corrected build bench-tested and initially deployed at Pack Creek · [CI](https://github.com/canyoncountryadventure/firmware/actions/runs/46739911346) |
| [RAK HOBO Safe V7 R2](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v7) | RAK4631/RAK19007; HOBO only, one assigned logger | CI passed; specific release field acceptance pending · [CI](https://github.com/canyoncountryadventure/firmware/actions/runs/46741770827) |
| [Seeed HOBO Safe V8](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v8) | Seeed XIAO nRF52840 + Wio-SX1262; HOBO only, two assigned loggers, V7 configuration journal | Original V8 restored Dec 2; R3 withdrawn; CI/app-only verification passed; reliable dual-logger and power-cut acceptance pending · [CI](https://github.com/canyoncountryadventure/firmware/actions/runs/46780675980) |
| [Heltec Gateway V17 R5](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v17) | Heltec V4 OLED ESP32-S3; gateway, signed OTA, targeted polls, Neon pH | CI passed; verified OTA boot at Moab Dec 1 · [CI](https://github.com/canyoncountryadventure/firmware/actions/runs/46780926016) |

## Direct downloads

| Release | Application file | Update/companion ZIP | Integrity |
|---|---|---|---|
| RAK Water Distance + HOBO V11 | [USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/39f7a533c403869c464fa0174ece8e09ea06b6f5/downloads/RAK-HOBO-v11/field-rak-water-hobo-v11-12-01-26-e8ee933-unified.uf2) | [Nordic BLE OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/39f7a533c403869c464fa0174ece8e09ea06b6f5/downloads/RAK-HOBO-v11/field-rak-water-hobo-v11-12-01-26-e8ee933-unified-OTA.zip) | [SHA-256 sums](https://raw.githubusercontent.com/canyoncountryadventure/firmware/39f7a533c403869c464fa0174ece8e09ea06b6f5/downloads/RAK-HOBO-v11/SHA256SUMS.txt) |
| RAK HOBO Safe V7 R2 | [USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/RAK-HOBO-Safe-v7-2026-12-01.uf2) | [Nordic BLE OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/RAK-HOBO-Safe-v7-2026-12-01-OTA.zip) | [Build manifest / SHA-256](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/RAK-HOBO-Safe-v7-2026-12-01-BUILD.txt) |
| Seeed HOBO Safe V8 | [USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/Seeed-HOBO-Safe-v8.uf2) | [Nordic BLE OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/Seeed-HOBO-Safe-v8-OTA.zip) | [Build manifest / SHA-256](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/Seeed-HOBO-Safe-v8-BUILD.txt) |
| Heltec Gateway V17 R5 | [Signed OTA BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/Heltec-Gateway-v17-12-01-26-r5.bin) | [Companion ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/Heltec-Gateway-v17-12-01-26-r5.zip) | [Build manifest / SHA-256](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/BUILD.txt) |

Use the unopened Nordic ZIP for BLE DFU on the matching nRF52840 radio, or the USB application UF2. Heltec uses the application BIN for signed OTA, not a Nordic ZIP. Verify the manifest and SHA-256, record radio settings and logger MACs, and retain rollback files. No factory erase. Scout drone flasher images are separate and must be built/verified for the exact target; no new matching Scout builds are claimed here.

## Current station compatibility

- Pack Creek: RAK V11 corrected source e8ee933; MX2001 stage/temperature, SEN0313 ultrasonic, MX2501 pH. Existing V10 adaptive and rolling averaging retained.
- Mill Creek: Original Seeed V8 (MX2001 + MX2501, no ultrasonic) is restored; R3 is withdrawn and its experimental files must not be used. The pinned V8 downloads above are unchanged. V7 configuration recovery is retained; intermittent pH acquisition remains unresolved. The Seeed-only direct `DFU` / `XIAO_DFU` OTA procedure and bootloader 2.6.1 guidance are in the V8 branch README. Reliable dual-logger operation and physical power-cut validation remain pending.
- Moab gateway: Heltec V17 R5, verified boot December 1 at 19:02 MST. Cloudflare admin supports targeted polling; Pack/Mill pH routes to Neon. Both watershed tables have pH, separate MX2501 temperature and electrode mV. Combined scheduled polls still require field validation.
- Other HOBO-only RAK deployments: V7 R2, one logger at a time; not a dual-slot release. Do not assume it contains Seeed's V7/V8 journal.
- CI success verifies build/test/package gates, not long-duration field stability. A firmware upgrade cannot reconstruct already-erased settings. See each branch README for exact limitations.

## Historical branch documentation

The material below is retained for historical reference and rollback only. It is not the latest release index.

# Field Self-Recovery V4

V4 is the hardened canonical HOBO field-recovery firmware for Nordic nRF52 radios. This branch supports only these two targets:

- RAK4631.
- Seeed XIAO nRF52840 + Wio-SX1262.

Heltec is not a V4 target in this branch and is not modified by this work.

## Verified V4 downloads

The target files below are published by the V4 build workflow to the durable `field-self-recovery/downloads` catalog.

### RAK4631

- [V4 field-radio UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Field-Self-Recovery-v4-RAK4631.uf2)
- [V4 field-radio OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Field-Self-Recovery-v4-RAK4631-OTA.zip)
- [V4 build manifest](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Field-Self-Recovery-v4-RAK4631-BUILD.txt)
- V4 compressed drone Scout UF2: **unavailable**. No V4 RAK4631 Scout artifact is currently published on `Remote-Drone-Flashing-v2`.

### Seeed XIAO nRF52840 + Wio-SX1262

- [V4 field-radio UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Field-Self-Recovery-v4-Seeed.uf2)
- [V4 field-radio OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Field-Self-Recovery-v4-Seeed-OTA.zip)
- [V4 build manifest](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Field-Self-Recovery-v4-Seeed-BUILD.txt)
- V4 compressed drone Scout UF2: **unavailable**. No V4 Seeed Scout artifact is currently published on `Remote-Drone-Flashing-v2`.

Do not substitute a V2 or V3 Scout image and describe it as V4. A Scout image must be built for the exact target image and verified before remote drone flashing.

The durable filenames above are updated by successful V4 builds. The build manifest records the source commit and SHA-256 hashes for the published target files.

## V4 recovery diagnostics

V4 adds retained nRF52 field diagnostics in a `.noinit` RAM record. The record tracks:

- boot count;
- reset reason seen at boot;
- last recorded uptime;
- failing subsystem and operation;
- an associated error value.

The record is initialized only when its magic value is absent, so failure context remains available across watchdog and software resets while the retained RAM contents survive. It is not a substitute for nonvolatile storage and should not be expected to survive loss of power.

At every boot, V4 logs the reset reason and the retained field-diagnostic record to the local serial log. Normal loop uptime updates do not erase the last subsystem/operation failure context.

Direct-message diagnostics are also available through the HOBO self-recovery module:

- `DIAG` or `CRASHLOG` prints the retained diagnostic record to the local serial log.
- `CLEAR DIAG` clears retained failure context while preserving the boot count.
- `STATS` and `HEALTH` expose current recovery/reset summary information over the mesh.

## Watchdog and bounded recovery behavior

V4 is designed to reset instead of hanging forever when a recoverable nRF52 subsystem stops responding.

- BLE passkey waiting is bounded to 30 seconds and yields while waiting.
- BLE disconnect waiting is bounded to 5 seconds. A timeout is recorded for field diagnostics instead of blocking indefinitely.
- LPCOMP readiness before SYSTEM OFF is bounded to 1 second. If LPCOMP never becomes ready, V4 records the failure and resets instead of spinning forever.
- Exhausted SX1262/radio recovery records radio-specific failure context, then deliberately stops feeding the field watchdog so the hardware watchdog can reset the node.
- Exhausted HOBO BLE/telemetry recovery records telemetry-specific failure context, then uses the same watchdog-reset path.
- The watchdog-trip path preserves the caller's subsystem-specific diagnostic context so the following boot can report the actual recovery cause.

These safeguards are recovery boundaries, not proof that a reset will repair a physical wiring, power, antenna, logger, or RF problem.

## HOBO operation retained in V4

The canonical V4 images retain the established HOBO behavior:

- HOBO STATUS polling every 30 seconds.
- Automatic mesh telemetry only after a confirmed new logger write-pointer advance.
- Suppression of implausibly rapid repeated pointer advances so noisy STATUS responses do not create a one-second transmission flood.
- Manual `READ`, logger locking, reconnect/recovery, status, health, and DFU commands.
- Remote target `DFU` support remains present in the RAK4631 and Seeed nRF52840 targets.

The 30-second STATUS poll is an observation interval between the radio and logger. It does not change the HOBO logger's configured recording interval and does not itself cause a mesh transmission every 30 seconds.

## Verification scope

GitHub Actions verifies compilation and packaging for both supported targets. Before unattended deployment, verify the intended logger MAC, `READ`, `LOGGER`, `STATUS`, `DIAG`, `VERSION`, and `DFU` behavior on the actual hardware.

A successful CI build does not by itself prove physical BLE range, HOBO sensor behavior, LoRa delivery, power-system stability, or drone DFU operation. V4 Scout artifacts are therefore left explicitly unavailable until matching Scout images exist and are separately verified.

</details>
