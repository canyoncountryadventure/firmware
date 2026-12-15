# RAK HOBO Only V13 — Mill Creek engineering candidate

**RAK4631 / RAK19007; MX2001 + MX2501, no ultrasonic driver or distance sampling.** Separate candidate branch. Do not flash Pack Creek or any ultrasonic station. Existing V11, V12.1 and Seeed V10 unchanged.

## Downloads — published December 15, 2026

**Build passed; engineering candidate for bench testing, not field-qualified.** Source commit `f925f150c350ee2aa1a5f714174f9313a668fd79`. Both packages were published after verification of application-only contents and matching firmware.
- [Successful December 15 build and test logs](https://github.com/canyoncountryadventure/firmware/actions/runs/49589619356)
- [V13 Actions build and tests](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_rak_hobo_v13.yml?query=branch%3ARAK-HOBO-Only-v13)
- [USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/RAK-HOBO-Only-v13/downloads/RAK-HOBO-v13/field-rak-hobo-v13-hobo-only.uf2)
- [Nordic OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/RAK-HOBO-Only-v13/downloads/RAK-HOBO-v13/field-rak-hobo-v13-hobo-only-OTA.zip)
- [Build manifest](https://github.com/canyoncountryadventure/firmware/blob/RAK-HOBO-Only-v13/downloads/RAK-HOBO-v13/BUILD.txt) | [SHA256 checksums](https://github.com/canyoncountryadventure/firmware/blob/RAK-HOBO-Only-v13/downloads/RAK-HOBO-v13/SHA256SUMS.txt) | [All binaries](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Only-v13/downloads/RAK-HOBO-v13)
- [V11 rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v11) | [V12.1 rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v12)

CI checks app-only UF2/OTA parity, nRF52840 family, address range and source SHA. No inherited binaries are V13. USB: double-tap reset and copy UF2 to RAK bootloader drive. OTA: select ZIP unmodified using nRF Connect with radio locally reachable. Preserve preferences, bootloader and SoftDevice. Confirm VERSION, checksum and BUILD.txt commit. Candidate only; no unattended installation until bench tests pass.

## December 15 recovery revision

The old V13 attempt failed at link time because a legacy RAK wrapper compiled the same HOBO implementation twice. This revision builds one reader. Check Actions and BUILD.txt for the exact compiled source. Treat any build as a bench candidate.

- The HOBO worker processes short, copied S140 events, validates the peer and connection generation, discovers characteristics in pages and waits for the notification subscription response. It never sleeps inside a Bluetooth callback. Setup has a 15 s total budget. A failed exchange closes only that central link, with retries every 2 s and a 12 s close limit. A wedged close arms the hardware watchdog with a retained safe latch. The latch may be lost when power is removed.
- The phone link is peripheral-only. A logger reusing its numeric handle no longer passes the phone connection check. BLE logging uses notifications to avoid unbounded indication waits.
- Failed local mesh submissions retain the pending logger pointer. Local acceptance does not guarantee a LoRa ACK or a gateway/database receipt. A stuck TX is checked even with an empty queue. The V13 target removes the inherited scheduled 12 h restart to preserve healthy sessions and make uptime meaningful.
- The RAK MX2 and PH1 packets, hub destination, logging intervals and station calibration remain compatible. Neither logger needs a WATER command. No automatic historical backfill. No firmware was installed on a field station.
- Pack Creek [RAK V11](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v11) and Castleton [Seeed V10](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v10) were code references. The installed revisions and cause of the Mill Creek outage remain unconfirmed. Legacy paired locks migrate in RAM. An explicit typed edit saves the new two-slot journal. A single unknown legacy lock may require UNLOCK before setup. Check both slots after an upgrade or rollback.

## Mill Creek setup (direct DMs)
```
VERSION
HOBO SLOTS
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
| HOBO TRACE | Uptime, safe latch, link phase, setup timeouts, event overflow and local mesh queue failures |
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
CI run 49589619356 passed: codec, independent configuration, scheduler with fake BLE, journal interruption, lifecycle latch/deadlines, source assertions, 10,000 simulated handovers and 72 simulated hourly records per slot, stale handles, full queue, missed callbacks, TX watchdog, real PlatformIO target build and app-only package verification. These are host tests and source assertions, not physical radio or over-the-air tests. Physical validation not done. Test both lock orders, legacy update, both logger reads, missing each logger separately, both missing, forced disconnect, repeated handovers, watchdog safe boot, power cycle, phone BLE and LoRa DMs. Run at least 48 h at real hourly logger intervals off USB power; check automatic reports, reset evidence and gateway receipts. No physical radio flash or OTA approval by this source change.

### Field test checklist
- At boot, record `VERSION`, `HOBO SLOTS`, `AUTO STATUS`, `HUB`, `HEALTH`, `WATCHDOG`, and `HOBO TRACE`.
- Read both loggers individually and verify the actual resulting packets at the gateway, not just the queued acknowledgment.
- Check uptime and both LoRa DMs and phone BLE after the first and second hourly cycles, then at 6, 12, 24 and 48 hours. Verify each logger's records at the database against logger timestamps. Record battery voltage and any reset or safe-latch events.
- If a logger stops responding, collect `HOBO TRACE`, `HOBO DIAG`, `WATCHDOG` and `HEALTH` before restarting. If all interfaces fail, capture serial output and supply voltage if possible, then recover locally with the known-good V11 package. Do not declare the outage resolved until this test succeeds.

Build target: `rak4631_hobo_only_v13`. Verify the source SHA against the firmware's VERSION response; old V12 binaries are not compatible candidates for this validation.
