# Fishlake V1-to-V2 OTA bridge

## Installation confirmation — December 11, 2026

December 11, 2026 MST: Fishlake gateway !92543130 reported `FISHLAKE-GATEWAY-V2`, installed release `fishlake-sentinel-gateway-v2-bridge1`, loader ready, polling protocol 4 and registry revision 11 acknowledged at 15:20:27 MST. Doctor Creek's sole applied station is Seeed !c22d7fec; gateway alarm rescue enabled at 5 min and pump rescue disabled. No new automatic or DM readings reported in that heartbeat; no FLP2 pump rows yet. The live server presently permits one station (or an empty registry); the firmware protocol supports up to four, but multi-station service is not commissioned.

The bridge is an artifact-only publication, not a separate firmware family. - [V2 application BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3e8d90dfbd5334092a084f9df737903cdf90a2f5/downloads/Fishlake-Sentinel-Gateway-v1/Fishlake-Sentinel-Gateway-v2.bin) (immutable V1-compatible OTA bridge; SHA-256 `f97f1a4a1a2df0130ea0bdc1af67d1c59525d5dca7ed837b64e0c56b66b2ed41`).
- [Native V2 packages and manifest](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Gateway-v2/downloads/Fishlake-Sentinel-Gateway-v2) (build source `cf9dfb538f7c9cef6b7ae6d23ae47f89b6c77ec6`, CI run [48882976253](https://github.com/canyoncountryadventure/firmware/actions/runs/48882976253)).
- [Protocol and FLP2 design](https://github.com/canyoncountryadventure/firmware/blob/Fishlake-Sentinel-Gateway-v2/docs/FISHLAKE_GATEWAY_V2.md).
- [Fishlake administration](https://fishlake.canyoncountryecological.com/#admin) and [email settings](https://fishlake.canyoncountryecological.com/#notifications).

Keep the existing signed loader; full alarm and pump field acceptance remains pending.

Artifact-only publication branch. The V2 application is byte-for-byte identical to the published V2 build at 6ebaa4422c11a3e8f259143f23e7055136762e83. The legacy directory name is required by the installed V1 application's signed-manifest URL validator. This is not a V1 build; never overwrite the protected loader. Physical acceptance pending. SHA-256: f97f1a4a1a2df0130ea0bdc1af67d1c59525d5dca7ed837b64e0c56b66b2ed41
