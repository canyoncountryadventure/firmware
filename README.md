# Seeed HOBO Safe V10 — field operator manual

**Hardware:** Seeed XIAO nRF52840 + Wio-SX1262 (Chew can), PlatformIO target `seeed_xiao_nrf52840_kit`. Not a RAK or Heltec image.

**Release status (December 7, 2026 MST):** engineering candidate, not field-qualified. The [V10 scheduler build](https://github.com/canyoncountryadventure/firmware/actions/runs/47993496287) at `dd89c3feace76763060cd1b6085121f269bcd247` passed host tests, full firmware compilation and application-package validation. That earlier artifact still reports V9 in VERSION; this README revision corrects the version label and on-radio HELP and triggers a fresh build. Use the newest successful V10 build containing those corrections, not the earlier mislabeled artifact. No physical dual-logger bench acceptance or CV3 deployment has occurred.

[Latest V10 CI runs](https://github.com/canyoncountryadventure/firmware/actions?query=branch%3ASeeed-HOBO-Safe-v10) · [Technical audit](docs/SEEED_HOBO_V10.md) · [V9 rollback reference](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v9) · [Firmware index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md)

## 1. Download and verify

Open the latest successful V10 Actions run, inspect its commit and download the **Seeed-HOBO-Safe-v10** artifact. It contains:

| File | Purpose |
|---|---|
| Seeed-HOBO-Safe-v10.uf2 | USB application update |
| Seeed-HOBO-Safe-v10-OTA.zip | BLE application DFU |
| Seeed-HOBO-Safe-v10-BUILD.txt | Exact source commit, package flags and individual SHA-256 hashes |

Artifacts are retained for 90 days; durable catalog publication is withheld until validation. Compare the chosen file with its manifest before flashing. Windows PowerShell: `Get-FileHash .\Seeed-HOBO-Safe-v10.uf2 -Algorithm SHA256`. Linux: `sha256sum Seeed-HOBO-Safe-v10.uf2`. Compare the ZIP separately if using OTA. Do not use a stock, factory-erase, RAK, or Heltec image.

## 2. What V10 changes

Two independently configured slots (MX2001 level/temperature and MX2501 pH/temperature/electrode) share one alternating BLE central link. Each slot has its own MAC, enable state, visit history, diagnostics and cooldown. Neither device must be connected before saving its address. Either order works. A missing logger should not starve its peer. Explicit MAC exclusion works even in legacy unlocked discovery.

Legacy standalone MX2001/MX2201/MX2203/MX2501 operation remains available before explicit managed configuration. V10 retains the V9 AHT driver, telemetry codecs, V7 journal and mesh recovery. It does not add an ultrasonic driver. It does not remotely change a HOBO's own recording configuration or shut down its BLE transmitter.

## 3. Quick start — Castle Valley 3 (node !26966f7a)

Use direct mesh DMs to the Seeed, **not** a channel broadcast and not the Heltec gateway. Use uppercase command words. Wait for the final application reply before the next command; a mesh ACK only establishes delivery. The following MACs are CV3-specific, not firmware defaults.

```text
VERSION
LOCK MX2001 D5:9C:23:C1:AE:7D
LOCK MX2501 E4:62:55:EF:45:37
LOGGER
HOBO DIAG
READ MX2001
READ MX2501
READ ALL
```

1. Verify VERSION says SEEED HOBO SAFE V10. Confirm both exact addresses and enabled states. Do not lock a different logger accidentally.
2. Each typed LOCK must report `HOBO lock saved`; an initial `HOBO control queued; wait for result` is not a save confirmation.
3. READ each independently; allow the full response/timeout before the next read. READ ALL may return two measurements or a partial result.
4. Verify automatic stage and pH in Cloudflare, not just in the phone. Confirm each actual HOBO recording interval (the gateway rescue interval is separate).
5. For HOBO-only nodes without AHT, use `AIR AUTO OFF` and verify AIR STATUS. This does not disable HOBO.
6. Reboot only on a bench or after a safe remote test plan. Verify both locks and enable states survive, then confirm each logger actually transmits.

If converting a legacy single lock whose identity has not been verified, V10 may reply `Legacy lock unknown; UNLOCK first`. Record its MAC/model before changing it. Once in managed mode, use typed commands only; removing both slots leaves the radio safely idle rather than entering arbitrary discovery. V9 dual locks migrate in RAM and are saved in V10 format on the next successful configuration edit.

## 4. Complete HOBO command reference

**Configuration and exclusion** (send directly to the station)

| Command | Effect | Persists on reboot? |
|---|---|---|
| LOCK MX2001 AA:BB:CC:DD:EE:FF | Save/enable level slot | Yes |
| LOCK MX2501 AA:BB:CC:DD:EE:FF | Save/enable pH slot | Yes |
| UNLOCK MX2001 / UNLOCK MX2501 | Remove only named slot | Yes |
| HOBO DISABLE MX2001 / MX2501 | Exclude slot without deleting MAC | Yes |
| HOBO ENABLE MX2001 / MX2501 | Reenable saved slot | Yes |
| HOBO PAUSE MX2501 120 | Exclude configured slot for 120 seconds | No |
| HOBO RESUME MX2501 | End timed pause, clear retry cooldown | No |
| HOBO IGNORE E4:62:55:EF:45:37 120 | Exclude any one MAC for 120 seconds, even in unlocked mode | No |
| HOBO UNIGNORE | Clear arbitrary MAC exclusion | No |
| HOBO RECOVER MX2001 / MX2501 | Prioritize reconnection of enabled, eligible slot | No |
| HOBO RESTART | BLE-only restart, cancel managed pending reads, retain configuration | No setting change |

Use one model in place of the slash-separated alternatives. For DISABLE, ENABLE, PAUSE, RESUME and RECOVER, a configured MAC may replace the model name. PAUSE and IGNORE accept 10–86400 seconds. Only one arbitrary IGNORE address is stored at a time; a later IGNORE replaces it. Resume does not enable a persistently disabled slot or cancel an independent IGNORE. Reboot clears timed exclusions, not persistent disables. A repeated LOCK saves/enables that slot and clears its pause/cooldown. All-zero, all-FF, malformed and duplicate slot MACs are rejected. These commands alter the bridge only, not HOBO logging.

**Reads and observation**

| Command | Effect |
|---|---|
| READ MX2001 | Target configured level logger |
| READ MX2501 | Target configured pH logger |
| READ ALL | Attempt both eligible configured slots |
| READ | Active slot in managed mode; connected logger in legacy mode |
| LOGGER / AUTO STATUS | Compact slot/record-pointer summary |
| HOBO DIAG / HOBO SLOTS | Five detailed V10 diagnostic replies |
| BLE DIAG / HOBO STATUS | Two aggregate BLE diagnostic replies |
| BLE RESET STATUS | Global timed BLE recovery state |
| BLE RESET AUTO | Current global recovery repeat interval |
| BLE RESET AUTO 120 | Set repeat interval in minutes (15–720) |
| BLE RESET AUTO OFF | Disable timed BLE escalation; ordinary slot retry and scheduled reboot remain |

In legacy unlocked mode, targeted reads only work if that model is connected; READ ALL requires managed slots. Generic LOCK/UNLOCK are legacy commands and rejected in managed mode. Direct reads return text to the requesting mesh node. Heltec ingests recognized replies when it is the requester; a manual phone DM does not guarantee cloud ingestion.

**Radio and system commands**

| Command | Effect |
|---|---|
| HELP | On-radio command reference |
| VERSION | Custom firmware label and hardware |
| PING / WAKE | Test radio reachability |
| UPTIME | Boot-local uptime in seconds |
| POWER / BATTERY | Power status |
| HEALTH / STATS | Radio health and statistics |
| WATCHDOG | Watchdog status |
| DIAG / CRASHLOG | Print retained diagnostics to local serial (not full log by DM) |
| CLEAR DIAG | Clear retained diagnostic record |
| NODES | Node information |
| RECOVER / REBOOT | Queue whole-node reboot in 15 seconds; settings retained |
| DFU | Enter BLE bootloader; requires nearby compatible flasher |

Avoid REBOOT while diagnosing BLE unless necessary; never send DFU without local recovery access. Operate configuration DMs only from trusted mesh participants; this firmware's direct-address check is not a separate command-level administrator allowlist.

## 5. Diagnostics: interpret the actual fields

`HOBO DIAG` produces two messages for each slot plus one controller summary. Example **illustrative only**, not a current CV3 observation:

```text
MX2001 D5:9C:23:C1:AE:7D cfg:1 en:1 pause:0s
adv:12 age:8s RSSI:-86 try:3 ready:2 fail:1
status:1 age:20s auto:1 dm:2 retry:0s visit:4
MX2001 detail: status count:4 auto age:30s dm age:20s error:connect age:70s drop:0x13
```

| Field | Interpretation |
|---|---|
| cfg / en | Saved address exists / persistent enable flag |
| pause / retry | Remaining temporary pause / failed-visit cooldown, seconds |
| adv / age / RSSI | Matching advertisements, most recent advertisement age, last observed BLE signal in dBm |
| try / ready | Connect attempts / BLE command-channel readiness (not proof of a decoded reading) |
| fail | Failure events, not necessarily distinct failed visits |
| status / age | Valid STATUS baseline present / age of most recent successful STATUS |
| auto / dm | Automatic TX count / successful manual-read count |
| visit | Slot handovers counted since boot/configuration |
| status count | Decoded STATUS count |
| auto age / dm age | Age of last successful corresponding operation |
| error / age | Last failure category and time since failure |
| drop | Last BLE disconnect reason in hexadecimal |
| managed / active / link / pending | Managed mode, selected slot, connected link, pending manual request bitmask (1=level, 2=pH, 3=both) |
| ignore | Temporarily excluded arbitrary MAC and remaining seconds |

Counters and ages are boot-local; resetting a slot's address resets its evidence. An age or RSSI of zero can mean no observation yet; use associated counts/flags. A connected link or ready count is not proof of STATUS or a water measurement. BLE RSSI is unrelated to the LoRa link RSSI. Aggregate BLE DIAG may look healthy while one logger fails.

LOGGER / AUTO STATUS: I = discovered logger interval seconds; TX = automatic TX count, not DM replies; P = last tracked record pointer. I:0 TX:0 P:0 can mean no initialization since boot, not necessarily logger failure.

## 6. Troubleshooting playbook

| Symptom | First action | Escalation |
|---|---|---|
| Only MX2501 works | HOBO DIAG; verify level cfg/en and address | HOBO RECOVER MX2001; READ MX2001 |
| Need to give MX2001 exclusive access | HOBO PAUSE MX2501 120 | READ MX2001; HOBO RESUME MX2501 |
| Radio unlocked and keeps connecting to MX2501 | HOBO IGNORE E4:62:55:EF:45:37 120 | LOGGER; typed LOCK MX2001 with known MAC |
| No matching advertisements | Check pause/ignore, MAC, adv/age; recover target | Investigate BLE advertising, water/metal attenuation and position locally |
| Advertisements but no ready | Inspect try/fail/error/drop | Targeted recovery, then physical BLE check |
| Ready but no STATUS | READ targeted model; inspect status count/error | Check initialization and logger recording state |
| Read works, automatic TX remains zero | Verify pointer advances and actual logger interval | Observe at least two record boundaries; inspect gateway fallback separately |
| HOBO read already in progress | Allow current request to finish | HOBO RESTART if genuinely stuck; no lock deletion |
| HOBO save failed; old config retained | Keep existing configuration; inspect power/storage | Retry under stable power; no factory erase |
| No mesh ACK / no PING | Diagnose radio power, mesh route and gateway | Do not classify as logger fault without evidence |

Use DIAG before and after any intervention; record both MACs, timestamps, firmware, and gateway results. Do not repeatedly issue READ or REBOOT. A successful recovery of one logger is not proof both are healthy.

## 7. Scheduling and data semantics

- Regular unsuccessful visit budget 45 s; targeted priority visit up to 110 s. Individual queued request deadline 120 s, READ ALL 240 s. These are firmware budgets, not end-to-end guarantees; LoRa contention, BLE setup and an admitted operation can add delay.
- Failed slot cooldown 60 s; retry disconnect roughly every 2 s while handover is pending. A healthy peer continues to receive service.
- Per-logger STATUS/measurement evidence prevents one healthy slot from hiding the other's visit failures. Timed shared escalation is eligible only when all eligible targets are stale; the inherited 15-minute initial stale threshold, 120-minute default repeat and one-shot watchdog guard remain. Physical reliability and battery impact are unverified.
- Automatic telemetry is tied to an observed recording-pointer advance, not the hourly Heltec poll. Initial baseline alone is not an automatic measurement; no historical replay/backfill. Short intervals are best effort.
- MX2001 uses standard Meshtastic telemetry; MX2501 uses PH1 private telemetry. Direct manual replies remain compatible with Heltec V21's separate READ MX2001 and READ MX2501 requests. CV3 gateway scheduling: 60-minute All HOBOs / missed-stream fallback; `POLL CV3 HOBO` goes to Heltec, not CV3. Gateway configuration is not changed by flashing V10.
- Preventive whole-node reboot inherited from V9: 12 h plus node-specific stagger up to 600 s and 15 s drain; core watchdog 90 s. Neither is a logger interval.

## 8. Install, rollback and acceptance

### USB application UF2 (preferred bench method)

Export radio configuration securely (identity, region, channels, keys, settings); record HOBO MACs and enable flags. Double-press reset, confirm mounted drive and INFO_UF2.TXT board ID. Copy the verified V10 application UF2 to the drive; allow restart. Verify VERSION and original mesh identity before setting up loggers. No factory erase. If drive/board ID differs, stop rather than cross-flash.

### BLE OTA (Seeed only; prior V9 operator procedure)

The operator reported one successful V9 direct DFU update on December 1, using Meshtastic bootloader 2.6.1 and S140 7.3.0 on the XIAO Sense. This is not a V10 physical validation. Bootloader update is separate: verify exact board ID and SoftDevice, use [official 2.6.1 release](https://github.com/meshtastic/nRF52_Bootloader/releases/tag/2.6.1), and only the matching no-SoftDevice image when applicable. Normal application updates do not require repeating the bootloader update.

1. Have a nearby BLE-capable phone/flasher and USB fallback. Verify the V10 OTA ZIP hash.
2. Disconnect the target from Meshtastic app. From another mesh radio send `DFU` directly to the target.
3. Connect in nRF Device Firmware Update to **XIAO_DFU**, not the normal app BLE name. Disable high MTU if exposed.
4. Select the V10 application OTA ZIP; finish upload, allow restart. Check VERSION, original identity/keys, both saved slots and actual readings.
5. If unsuccessful, use local USB recovery; do not repeatedly send DFU from miles away. Heltec's Wi-Fi OTA does not flash this nRF52 application by itself.

### Rollback

Keep verified [V9 application UF2, OTA and manifest](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v9) available. Export configuration before any downgrade. V10 writes its own two-slot journal at /prefs/hobo_slots_v10.bin (.a/.b); V9 does not read that record. Legacy lock files are retained but can be stale, so restore verified configuration and locks after rollback. Reinstalling V10 can reactivate its prior saved slots; inspect them explicitly. Do not erase preferences just to troubleshoot one logger.

### Acceptance checklist (all physical items pending)

- [ ] Both lock orders from blank managed configuration; no live BLE connection required.
- [ ] Independent reads and two automatic records from each logger; compare stage/pH/temperature/mV with HOBOconnect.
- [ ] Power-cycle and verify locks and enable flags; pause and ignore clear on reboot.
- [ ] Remove each logger in turn for 15+ minutes; peer continues reporting, absent target receives bounded retries, then reconnects.
- [ ] Test PAUSE expiration, RESUME, IGNORE and UNIGNORE in unlocked mode, DISABLE/ENABLE, targeted RECOVER.
- [ ] READ ALL partial result; read during failed discovery, delayed disconnect and stale callback; recovery without lock loss.
- [ ] Actual RF attenuation similar to CV3, including -86 to -88 dBm; check battery current and solar recovery.
- [ ] AHT installed/absent, AIR AUTO OFF and retained interval; LoRa routing, gateway ingest and 12-hour reboot.
- [ ] Interrupted configuration writes and rollback on spare hardware; verify no silent identity/config loss.
- [ ] Extended unattended dual-logger run before remote deployment.

CI includes captured MX2501 codec, four-model contracts, callback tests, journal interrupted-write simulation, AHT codec, V10 control/serialization tests, source integration checks, 12 simulated cases of the actual scheduler, firmware compilation and UF2/OTA package validation. Simulation is not hardware certification.

## 9. Local build (source)

```powershell
git fetch origin
git switch Seeed-HOBO-Safe-v10
git pull --ff-only origin Seeed-HOBO-Safe-v10
git submodule update --init --recursive
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run -e seeed_xiao_nrf52840_kit
```

Prefer CI's verified application packages over an unverified local build. Source: [HOBO worker](src/modules/Telemetry/HOBOMX2001MX2201MX2203/HOBOMX2001MX2201MX2203Telemetry.cpp), [V10 control](src/modules/Telemetry/HOBOMX2001MX2201MX2203/HoboControlV10.h), [scheduler tests](test/test_seeed_v10/test_scheduler.py), [CI workflow](.github/workflows/build_seeed_hobo_v10.yml).

## 10. Inherited air sensor support

## Air sensor wiring (large side pins)

| Sensor | Seeed |
|---|---|
| GND | GND |
| 3V3 | 3V3 |
| SDA | D6 |
| SCL | D7 |

Use 3.3 V logic and short wires. D4/D5 are LoRa pins; do not connect there. GPS UART moves to NFC pads: disconnect any GPS wired to D6/D7. The inherited V9 driver supports calibrated AHT20/AHT21-compatible address 0x38 seven-byte CRC frames. six-byte-only AHT10 and other chip types are not supported by this driver. No sensor required for HOBO operation. Invalid, absent or busy sensor yields no fabricated readings. Use a shaded ventilated enclosure; do not submerge.

## Air DM commands

| DM | Behavior |
|---|---|
| AIR READ | Fresh air temperature C/F and humidity reply |
| AIR STATUS | Interval, last valid sample and age, transmit/error counts |
| AIR AUTO | Current interval |
| AIR AUTO ON | Enable at 60 min |
| AIR AUTO OFF | Disable automatic air; manual still available |
| AIR AUTO 5–1440 | Interval in minutes, e.g. AIR AUTO 15 |
| AIR HELP | Reference |

Case-insensitive, addressed to this node only. Default hourly; settings saved through V7 CRC journal. Invalid saved settings fail closed. Independent from HOBO scheduler. One manual read at a time. Automatic packets use Meshtastic TELEMETRY_APP environment metrics, C and percent RH, without stage/distance; primary channel and airtime checks. Retry after congestion or failure. Manual replies are text, not extra automatic broadcasts. Native AHT registration remains disabled to prevent duplicate reads. Gateway/dashboard humidity retention may need a separate change.

## 11. Inherited storage protection

## V7 inherited configuration protection and limitations

### Root-cause audit and safeguards

Mill Creek stopped reporting November 30 at 09:23 MST. Last battery telemetry was 85% / 4.007 V. Owner subsequently found default name and unset region *before* attempting BLE flash. Exact trigger is not proven; no device serial log was available. Confirmed source risks: nRF52 SafeFile removes the original before writes and bypasses readback; NodeDB discarded close failures and formatted LittleFS on save retry; nRF52 corruption handler requested format on next boot; pinned Adafruit InternalFS erased seven pages on mount failure; legacy/factory install could erase /prefs.

V7 journals critical mesh protobufs (identity, security/region/config, channels, module/UI configuration) and HOBO lock/model/recovery interval in two alternating files under the existing paths with .a/.b suffixes. Header contains magic, generation, exact payload size and CRC32 covering header fields and payload. New writes only replace the inactive slot; they are read back and compared before success. An interrupted write leaves the last validated slot intact. Identical values with two valid slots do not write again. A failed or uncertain slot read prevents a write. Existing protobufs are migrated after successful decode; legacy files are retained as fallback, **not** continuously mirrored. HOBO unlock uses a saved tombstone and reports failure instead of falsely claiming it unlocked. A damaged/missing peer slot is seeded on subsequent successful mesh boot/save. Journal is bounded to 4096 bytes per critical protobuf, with no duplicate of the large node cache. Insufficient space or memory causes save failure, not formatting.

All ordinary save-retry and assertion-triggered filesystem formatting paths are suppressed for V7. A build-time patch to the pinned Adafruit framework allows automatic initialization only when every word in the seven-page filesystem is erased. Nonblank mount failure retries every 30 seconds without erasing or accessing unmounted storage. If evidence of a stored critical mesh file exists but no copy decodes, boot enters preservation mode rather than silently replacing it. Factory-install flag is forbidden at compile time; intentional administrative factory reset remains available on a bootable node.

**Limits:** the 28 KiB LittleFS is shared by both copies; total filesystem destruction, complete external erase, exhausted storage, or physical flash damage is not solved by logical redundancy. A separate raw-flash backup was deliberately not implemented: the bootloader's swap/erase boundaries are not verified and writing reserved flash could cause a worse failure. Legacy fallback may be stale after migration. Downgrade requires exporting/restoring current radio settings because V6 ignores journal files. An existing erased config cannot be reconstructed automatically. Noncritical node cache is not journaled. A permanent mount failure may require local USB recovery, and is deliberately preferable to automatic data loss. BLE final disconnect is controlled by the bootloader and is not fixed by this application-only image. One direct DFU OTA upload has been reported successful; repeated OTA and physical power-cut validation remain pending.


The V7 two-slot journal remains in use; V10 adds a single journaled record for both managed slots and persistent enable flags. Preserve exports and use a spare for power-cut and BLE testing. The separate bootloader upgrade and direct DFU procedure have one successful operator-reported OTA test; field and configuration-retention validation remain pending.

## 12. Known limitations

V10 cannot make a physically inaccessible or non-advertising HOBO connect. CV3's two earlier successful MX2001 reads were -86/-88 dBm versus Pack Creek's mean approximately -67 dBm; firmware and RF conditions both matter. The actual installed CV3 binary was not independently identified. V10 changes have not been flashed to CV3 or any other station. Do not treat a successful build, a mesh ACK, an OTA marker or this README as evidence of field acceptance.
