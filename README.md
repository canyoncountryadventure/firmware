# RAK HOBO Only V13 — Mill Creek engineering candidate

**RAK4631 / RAK19007; MX2001 + MX2501, no ultrasonic driver or distance sampling.** Separate candidate branch. Do not flash Pack Creek or any ultrasonic station. Existing V11, V12.1 and Seeed V10 unchanged.

## Downloads (only after green CI and publication)
- [V13 Actions build and tests](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_rak_hobo_v13.yml?query=branch%3ARAK-HOBO-Only-v13)
- [USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/RAK-HOBO-Only-v13/downloads/RAK-HOBO-v13/field-rak-hobo-v13-hobo-only.uf2)
- [Nordic OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/RAK-HOBO-Only-v13/downloads/RAK-HOBO-v13/field-rak-hobo-v13-hobo-only-OTA.zip)
- [BUILD.txt, SHA256SUMS and binaries](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Only-v13/downloads/RAK-HOBO-v13)
- [V11 rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v11) | [V12.1 rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v12)

404 means not published. CI checks app-only UF2/OTA parity, nRF52840 family, address range and source SHA. No inherited binaries are V13. USB: double-tap reset and copy UF2 to RAK bootloader drive. OTA: select ZIP unmodified using nRF Connect with radio locally reachable. Preserve preferences, bootloader and SoftDevice. Confirm VERSION, checksum and BUILD.txt commit. Candidate only; no unattended installation until bench tests pass.

## Audit and changes
- Pack Creek reference [V11 e8ee933](https://github.com/canyoncountryadventure/firmware/tree/e8ee933383a41c52e84de8ae98ac7db573e4110d): same RAK board and pointer-gated shared central scheduling as V12.1. Exact current deployed Pack Creek SHA unverified. V12.1 fault not established by telemetry alone.
- Castle Creek reference [Seeed V10 b18b2fe](https://github.com/canyoncountryadventure/firmware/tree/b18b2fed00557e1ce6a01a52027abe6a92d90249): independent slots, actual peer validation, missing-link reconciliation, per-logger pause, disable, ignore, cooldown, targeted recovery, checked MX2501 fragments. Reported functional, installed SHA not independently confirmed.
- Port Seeed V10 logger module, independent control and A/B journal to RAK V12.1 board/core. Keep original RAK MX2 stage packet and PH1 packet and HUB routing. No Seeed board/AHT/power implementation copied.
- Compile out ultrasonic module and distance drivers. No WATER OFF needed. Preserve old water preferences for rollback. No GPS/serial exclusion changes.
- Legacy dual locks migrate in RAM; next typed edit saves managed slots in a separate A/B journal. Existing legacy files retained. Single unknown legacy lock may require UNLOCK before typed setup. Previous global HOBO BLE OFF mode is not migrated; use individual disable.
- Setup/disconnect callback deadline 60 s, pending handover deadline 180 s. If exceeded while worker runs, schedule hardware watchdog reset with retained safe latch. Warm boot with latch inhibits HOBO central while mesh and diagnostics may operate. HOBO SAFE STATUS and HOBO SAFE CLEAR (explicit reboot). Latch is retained RAM, not guaranteed after power loss. If main loop itself is blocked, the existing hardware watchdog must act; synchronous GATT and lifecycle lock waits remain. Do not claim complete deadlock elimination. Inherited stale-STATUS guarded recovery only when both eligible slots stale. LAST RESORT remote factory erase disabled.
- No changes to station mappings, logger recording intervals, stage datum, network settings or gateway. No automatic historical backfill. 30-second pointer checks retained.

## Mill Creek setup (direct DMs)
```
VERSION
LOCK MX2001 F3:D3:B4:A2:51:EB
LOCK MX2501 F4:5E:4C:E3:AF:48
HOBO SLOTS
READ MX2001
READ MX2501
READ ALL
AUTO STATUS
HUB
HEALTH
WATCHDOG
```
Either lock order works. Wait for final result, not queued ACK. READ ALL can take four minutes. Use actual MACs for other radios.

| Command | Purpose |
|---|---|
| LOGGER / AUTO STATUS | Connected logger / reporting status |
| HOBO DIAG / HOBO SLOTS | Per-slot diagnostics |
| LOCK MX2001 MAC / LOCK MX2501 MAC | Typed lock in either order |
| UNLOCK MX2001 / UNLOCK MX2501 | Remove one slot |
| HOBO DISABLE MX2501 / HOBO ENABLE MX2501 | Persistent individual disable/enable |
| HOBO PAUSE MX2501 120 / HOBO RESUME MX2501 | Temporary pause in seconds (10–86400) |
| HOBO IGNORE MAC 120 / HOBO UNIGNORE | Temporary MAC exclusion |
| HOBO RECOVER MX2001 / MX2501 | Targeted retry |
| HOBO RESTART | BLE-only restart |
| BLE RESET STATUS / BLE RESET AUTO 120 | Recovery status/repeat interval; OFF disables |
| HOBO SAFE STATUS / HOBO SAFE CLEAR | Retained latch / clear and reboot |
| PING / HEALTH / DIAG / POWER / WATCHDOG / VERSION | Radio diagnostics |
| HUB / HUB SET !12345678 / HUB AUTO | Telemetry destination |
| REBOOT / SOFT REBOOT | Watchdog/CPU reset |
| WATER STATUS | Ultrasonic excluded |

## Acceptance tests
CI: codec, independent configuration, scheduler with fake BLE, journal interruption, lifecycle latch/deadlines, source assertions, real PlatformIO target build and package verification. Physical validation not done. Test both lock orders, legacy update, both logger reads, missing each logger separately, both missing, forced disconnect, repeated handovers, watchdog safe boot, power cycle, phone BLE and LoRa DMs. Run at least 48 h at real hourly logger intervals off USB power; check automatic reports, reset evidence and gateway receipts. No physical radio flash or OTA approval by this source change.

Build target: `rak4631_hobo_only_v13`. Verify the source SHA against the firmware's VERSION response; old V12 binaries are not compatible candidates for this validation.
