# Seeed-HOBO-Safe-v10 — engineering candidate

Base: V9, same XIAO/Wio-SX1262 build, AHT20, telemetry codecs and preference journal. Do not flash a remote unattended station until CI and bench tests pass. No change to existing V9 binary.

## Audit findings

- V9 makes MX2501 lock depend on a connected and initialized MX2001. No direct primary address lock, and generic UNLOCK blocked while secondary exists.
- V9 treats 45-second unsuccessful visit and manual priority inconsistently. A valid STATUS from either device refreshes shared recovery timer. Per-model progress and RSSI not visible. Unlocked discovery can attach to the first device indefinitely.
- Pack Creek RAK code has stronger lifecycle guards; do not transplant board-specific wake/sleep code into XIAO. CV3 measured -86/-88 dBm vs Pack Creek about -67 dBm, so software improvements do not guarantee RF connectivity.

## V10 commands (direct mesh DM)

- LOCK MX2001 D5:9C:23:C1:AE:7D
- LOCK MX2501 E4:62:55:EF:45:37
- UNLOCK MX2001 / UNLOCK MX2501: remove only that slot. Either order works, no active BLE link required. Same MAC cannot occupy both slots. Existing legacy lock with unknown model must be explicitly unlocked before converting.
- HOBO DISABLE MX2501 (or configured MAC): persistently stop visiting without removing lock. HOBO ENABLE MX2501 restores it. Applies only to radio, not logger recording.
- HOBO PAUSE MX2501 120 (or configured MAC): pause for 10–86400 seconds; HOBO RESUME MX2501 ends pause. Boot-local, expires automatically.
- HOBO IGNORE E4:62:55:EF:45:37 120: temporarily exclude one arbitrary MAC even in unlocked mode; HOBO UNIGNORE clears exclusion. Does not turn off logger BLE or stop its logging. One arbitrary MAC exclusion at a time, boot-local.
- HOBO DIAG / HOBO SLOTS: five replies, per-slot address, config/enabled state, pause, advertisements/age/RSSI, connection attempts/ready, failures, status, auto TX, manual successes, cooldown, last failure category and age, status count, last auto/manual ages, last disconnect reason, and active/ignore state.
- LOGGER / AUTO STATUS: legacy dual summary. READ MX2001 / READ MX2501 / READ ALL: unchanged syntax for Heltec. Targeted reads can use verified model before successful STATUS; automatic telemetry still pointer-gated. Missing/disabled targets produce explicit failure or partial status. 120s individual / 240s both; 45s regular visit, up to 110s targeted visit; failed regular visit cools down 60s while peer can work. The shared reset may escalate only if all enabled/unpaused targets have stale status and no recent manual reading; an individually failing logger cannot reboot a healthy peer. Actual peer MAC is checked on connect, lifecycle setup is guarded, and disconnect state is cleared before handover.
- HOBO RECOVER MX2001 (or configured MAC): clear that target's cooldown and prioritize a fresh connection; no flash or logger setting change. Does not enable a paused/disabled logger.
- HOBO RESTART: existing BLE-only restart. Legacy generic single-model operation retained until explicit slot configuration. Once configured, use typed locks; empty config remains safely idle. V9 dual addresses migrate into RAM and are persisted on the next configuration edit. Existing legacy flash files remain untouched for rollback; V10 config takes precedence on V10.

## Test and deployment gates

CI: existing codec/journal/callback/AIR tests, independent slot serialization, order independence, duplicate MAC, disable and pause expiry, rollover, selection tests, compiled actual scheduler with fake BLE for missing peers, pending disconnect, manual priority, partial READ ALL, pause and cooldown, integration assertions, then actual PlatformIO firmware build and package validation. Artifact only; durable download publication intentionally withheld until validation. Bench tests still required: both lock orders from empty, power cycle, one MAC absent for 15+ minutes, one disabled/paused, independent manual read, both reads, healthy peer auto TX, forced disconnect during probe/STATUS, stale callback, repeated reconnect, actual RF attenuation, journal power-loss, battery draw, LoRa and AHT regression. No OTA triggered by this change. Remote DFU requires a nearby BLE-capable flasher; do not enter DFU without one.
