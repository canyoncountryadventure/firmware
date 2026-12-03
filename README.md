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

# Meshtastic Field Firmware Catalog — Current HOBO V5.1

This is the download catalog for the current HOBO BLE-recovery release. It separates the ordinary field-node install files from the separate RAK4631 drone Scout files so they cannot be confused.

## Current target and Scout pairs

| Field target | Field USB UF2 | Field Nordic OTA ZIP | Target manifest | Matching drone Scout UF2 | Scout manifest |
|---|---|---|---|---|---|
| **RAK HOBO Safe V5.1** — RAK4631 / RAK19007 | [USB UF2](downloads/RAK-HOBO-Safe-v5-2026-11-05.uf2) | [Nordic OTA ZIP](downloads/RAK-HOBO-Safe-v5-2026-11-05-OTA.zip) | [BUILD.txt](downloads/RAK-HOBO-Safe-v5-2026-11-05-BUILD.txt) | [Drone Scout UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/Remote-Drone-Flashing-v2/downloads/Drone-RAK-HOBO-Safe-v5-2026-11-05.uf2) | [Scout manifest](https://raw.githubusercontent.com/canyoncountryadventure/firmware/Remote-Drone-Flashing-v2/downloads/Drone-RAK-HOBO-Safe-v5-2026-11-05.uf2.txt) |
| **Chew can HOBO Safe V5.1** — Seeed XIAO nRF52840 + Wio-SX1262 | [USB UF2](downloads/Seeed-HOBO-Safe-v5-2026-11-04.uf2) | [Nordic OTA ZIP](downloads/Seeed-HOBO-Safe-v5-2026-11-04-OTA.zip) | [BUILD.txt](downloads/Seeed-HOBO-Safe-v5-2026-11-04-BUILD.txt) | [Drone Scout UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/Remote-Drone-Flashing-v2/downloads/Drone-Seeed-HOBO-Safe-v5-2026-11-05.uf2) | [Scout manifest](https://raw.githubusercontent.com/canyoncountryadventure/firmware/Remote-Drone-Flashing-v2/downloads/Drone-Seeed-HOBO-Safe-v5-2026-11-05.uf2.txt) |

The Scout manifests and target BUILD files must agree on the target source commit and target OTA SHA-256. A board label alone is not enough; RAK and Chew can payloads are different applications.

## Which file goes where

| File | Destination | Use |
|---|---|---|
| Target `*.uf2` | The field station | USB bootloader installation or recovery |
| Target `*-OTA.zip` | The field station | Nordic nRF Connect BLE update; choose the unopened ZIP |
| Dated `Drone-*.uf2` | The separate drone RAK4631 Scout | Autonomous nearby BLE update of its one matching target |
| `*-BUILD.txt` / `Drone-*.uf2.txt` | Bench checklist | Exact target/Scout pairing and checksums |

Never flash a `Drone-*.uf2` to a field station. The drone Scout is a dedicated BLE flasher and does not run the normal field-node application.

## Drone update sequence

1. Flash or verify the normal V5.1 target firmware on the field node first.
2. Flash the matching dated Scout UF2 to the separate RAK4631 that rides on the drone.
3. Put the Scout near the field target and direct-message the target `DFU`.
4. The target reboots into Nordic BLE DFU; the Scout transfers its exact embedded OTA application.
5. Wait for the Scout result and the target’s mesh callback. Keep the matching target USB UF2 ready for physical recovery.

The Scout protocol is application-only: it does not intentionally erase the target’s mesh configuration, keys, or locked HOBO assignment. An interrupted BLE transfer can still require USB recovery.

## What changed in V5.1

- A missing HOBO gets a two-minute active BLE acquisition scan at boot, disconnection, and bounded five-minute retry windows.
- The failed handshake cooldown is 30 seconds rather than five minutes.
- A valid HOBO `STATUS` reply—not a scanner flag, advertisement, LoRa response, or battery telemetry—is the health proof.
- Fifteen minutes without status rebuilds the BLE central; a further five minutes permits one retained-guard watchdog reset instead of a reboot loop.
- HOBO automatic readings use normal Meshtastic `TELEMETRY_APP` environmental metrics, matching the ordinary telemetry transport family used by battery data.

## Source and verification

- [RAK HOBO Safe V5.1 source](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v5)
- [Chew can HOBO Safe V5.1 source](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v5)
- [Drone Scout catalog and field procedure](https://github.com/canyoncountryadventure/firmware/tree/Remote-Drone-Flashing-v2)

The two dated Scout packages were CI-built from the pinned target OTA files and checked so their final UF2s contain the exact LZ4-compressed application and Nordic init packet. The Scout DFU protocol has been bench proven previously; run one accessible end-to-end V5.1 target/Scout test before trusting the new pair at an unreachable station.

## Legacy files

Older V2–V5 target files remain under [`downloads/`](downloads/) for rollback and forensic comparison. They are not the current release path. Use the dated V5.1 rows above unless you are deliberately reproducing an older deployment.
