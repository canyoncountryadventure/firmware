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
