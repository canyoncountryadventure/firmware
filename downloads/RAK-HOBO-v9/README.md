# RAK Water Distance + HOBO V9 downloads

**Published November 30, 2026; initial DYP-A08 bench deployment completed. Field validation remains ongoing.** For RAK4631 / RAK19007 only.

- [Nordic BLE DFU OTA ZIP](field-rak-water-hobo-v9-unified-OTA.zip) — select the ZIP directly in the Nordic DFU app; do not extract it.
- [USB UF2](field-rak-water-hobo-v9-unified.uf2) — use the existing compatible USB bootloader.
- [Build and tests](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_rak_water_v9.yml) — consult the published checksum files in this directory and verify the exact release before flashing.
- [Complete V9 README, DM commands, operating modes and QC](../../README.md)
- [V8 rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v8) | [V7 rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v7)

Use an application-only update, not a factory reset. After flashing, verify `VERSION`, `ADAPT STATUS` and `QC STATUS`. INSTANT is the migration default; previously saved legacy interval, sample count and calibration are retained. QA/QC is active in all modes. Enable ADAPTIVE only when desired. Keep `ADAPT EXTENDED OFF` until the live Cloudflare DQ1 intake and end-to-end validation are complete. Heltec V15 R2 supports forwarding the companion packets but does not itself complete backend deployment.
