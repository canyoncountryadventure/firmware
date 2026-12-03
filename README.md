# RAK-HOBO-Safe-v6 — experimental four-model HOBO firmware

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Version-specific historical or specialist reference. Keep its original hardware, logger, wiring and acceptance scope; do not substitute another family's firmware. See [RAK-HOBO-Safe-v7](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v7) for the later family documentation.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

**Target:** RAK4631 (rak4631). **Status:** CI build published; first physical MX2501 manual read confirmed; automatic telemetry and broader field validation pending. Derived from RAK-HOBO-Safe-v5 (Meshtastic 2.7.26), with MX2501 research retained. Existing production branches and radios unchanged.

## Models and commands

| Model | READ and automatic measurements |
|---|---|
| MX2001 | Stage and temperature; existing standard environment packet |
| MX2201 | Temperature; existing standard environment packet |
| MX2203 | Temperature; existing standard environment packet |
| MX2501 | pH, temperature, electrode mV; custom PH1 packet |

MX2501 discovery uses the observed MX2500/MX2501 name or Onset manufacturer signature C5 00 0B ... 00 25 (21-byte payload), or prior verified same-address identity. The shared INIT, NEWREAD64 and STATUS commands are unchanged. MX2501 requires two complete notifications; a recognized MX2501 is never passed to the MX2001 stage decoder. Persistent MAC locking and V5 BLE recovery/watchdog remain. Short MX2501 intervals (<60 seconds) use half-interval STATUS polling; other models retain 30 seconds. This observes pointer changes, not a guaranteed historical record download: missed records during disconnect or slow polling are not replayed.

Commands: VERSION (corrected V6 build reports RAK HOBO SAFE V6; verify manifest as well), LOGGER, LOCK, UNLOCK, READ, AUTO STATUS, BLE DIAG, BLE RESET STATUS, BLE RESET AUTO 120, BLE RESET AUTO OFF, HOBO RESTART, WATCHDOG, STATS, REBOOT. See [V5 documentation](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v5) for inherited commands and recovery details. Do not use destructive reset commands for an upgrade.

## Downloads

Only use after the [V6 workflow](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_hobo_v6.yml) succeeds and the manifest matches the intended source commit.

- [RAK4631 UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/RAK-HOBO-Safe-v6-2026-12-01.uf2)
- [RAK4631 Nordic OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/RAK-HOBO-Safe-v6-2026-12-01-OTA.zip)
- [Build manifest / SHA-256](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/RAK-HOBO-Safe-v6-2026-12-01-BUILD.txt)
- [V5 rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v5)

404 means not yet published. App-only upgrade preserves settings; do not erase flash. No drone scout or Seeed binary in this build. Use intact Nordic ZIP for BLE DFU.

## MX2501 protocol and validation

[Physical capture and SDK comparison](docs/mx2501-first-gatt-capture.md) and [research README](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-MX2501-Lab-v1). Two physical GATT reads and a near-time HOBOconnect comparison at pH 4 support pH float, default thermistor transfer and mV transfer. The second near-time comparison was 4.03 vs 4.03, 70.54 vs 70.47 F and 160.72 vs 160.57 mV. This does not establish full-range accuracy or calibration. Battery/packed status word is excluded; radio battery telemetry remains unchanged.

PH1 is a 23-byte PRIVATE_APP broadcast: bytes 0–1 ASCII PH, byte 2 version 1, bytes 3–6 pH IEEE float32 BE, 7–10 temperature C float32 BE, 11–14 electrode mV float32 BE, 15–20 human-order logger MAC, 21–22 boot-local sequence uint16 BE. No stage field, no battery estimate. Existing gateway and dashboard do NOT decode this packet yet. No Cloudflare/Vercel/Neon changes are part of V6.

Bench checklist: flash accessible RAK only; isolate intended HOBO; LOGGER must identify MX2501, LOCK, READ, compare to HOBOconnect at pH 4/7/10 and across temperatures, inspect AUTO STATUS and PH1 for several logging intervals, reboot/reconnect and verify persistent lock. Test legacy loggers before broad deployment. If discovery signature is not observed, collect advertisements rather than forcing an unverified decode. No production deployment until those tests and separate gateway/backend verification pass.

CI runs inherited V5 static contracts and native C++ physical-frame codec tests before compiling. Green CI does not certify field operation.

## Physical RAK bench milestone — December 1, 2026

Operator screenshot at 12:59:03 confirms a Meshtastic direct-message READ reply from the spare RAK: MX2501, BLE RSSI -40 dBm, pH 4.03, temperature 69.17 F, electrode 160.44 mV. Mesh SNR 5 dB, RSSI -101 dBm. This proves the RAK-to-logger read and mesh text reply path, not automatic PH1 delivery or absolute measurement accuracy. Corrected V6 binary was published from a06fd956cf9754906d24b18b69adbd324f98716c; screenshot alone does not distinguish the corrected version label. Next: verify LOCK, AUTO STATUS counter advancement and recovery across reboot, then gateway ingestion. No production deployment authorized by this test.
