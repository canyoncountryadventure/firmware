# Fishlake Sentinel V1 — CCES infrastructure monitoring

## Current release status — December 11, 2026

**RAK4631/RAK19007 alarm-only historical release; not the pump-monitoring firmware.** Published build source `f35538c7d79ebafadf45b9451e9400acdebd28d8`, [CI run 48697368973](https://github.com/canyoncountryadventure/firmware/actions/runs/48697368973). [Download directory and checksums](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-v1/downloads/Fishlake-Sentinel-v1). Use the intact Nordic ZIP for BLE DFU or the matching UF2 for USB application flashing. The V1 input is IO1/P0.17; V2 moves to AIN1/P0.31. Never reuse V1 wiring instructions for V2.

The old RAK !48d70845 test identity is not approved in the current Fishlake registry. Current Heltec V2 acknowledges Seeed !c22d7fec. For a deliberate replacement save the actual RAK ID and make in Fishlake administration and confirm gateway acknowledgement; never assume a firmware flash authorizes a node. No RAK two-pump build or FLP2 sample is verified. See [V2 analog alarm-only source](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-v2) and [current gateway guide](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Gateway-v2).


**Target:** RAK4631 + RAK19007 only. Alarm-only bench candidate. Separate from HOBO, ultrasonic, Seeed and production Heltec firmware. No motor-current measurement in V1. No field deployment, email activation or electrical approval implied by a successful build.

## Downloads and build status

- [Build & source tests](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_fishlake_sentinel_v1.yml?query=branch%3AFishlake-Sentinel-v1)
- [Published downloads](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-v1/downloads/Fishlake-Sentinel-v1) (directory appears only after successful package verification and publication).
- Expected application-only files: `Fishlake-Sentinel-v1.uf2`, `Fishlake-Sentinel-v1-OTA.zip`, `SHA256SUMS.txt`, `BUILD.txt`. Do not use inherited watershed binaries. Verify the source SHA and checksums before flashing. Nordic BLE DFU uses the intact application ZIP; USB bootloader uses UF2. No factory erase, no bootloader overwrite.

## Electrical interface

IO1 = nRF52840 P0.17 / Arduino GPIO 17. Internal pull-up enabled. **Active LOW**: confirmed low-voltage optocoupler output sinking IO1 indicates an energized alarm; HIGH indicates no detected input, not proof that the facility is safe. Use only a verified 3.3 V-compatible isolated output. GND is the RAK-side ground. If the exact OP22B01 needs a supply, its verified 3.3 V-side supply is separate from USB power to the RAK; never feed 5 V or AC into IO1. Do not infer VCC configuration from the 5V silkscreen alone. The OP22B01 mains safety certification has not been verified. Use a certified, appropriately enclosed interface installed by qualified personnel for mains service. Do not connect mains during the firmware-only test.

No GPS, E-ink hardware, ultrasonic, HOBO or secondary sensor hardware on IO1. The dedicated target does not instantiate the HOBO reader/recovery or custom remote DFU module. Stock BLE and Meshtastic LoRa remain available; standard device telemetry remains separate.

## Initial setup (isolated low-voltage test only)

1. Preserve settings; install the verified application-only package. Attach appropriate US915 antenna. Pair by standard Meshtastic BLE.
2. Set region US, TX enabled, CLIENT role, power-saving/deep-sleep disabled, matching LongFast modem preset and frequency slot on the RAK and Heltec. The normal default channel works for DMs. Exchange NodeInfo/public keys with Fishlake FSLKBSN !92543130 before testing. Automatic telemetry is PKI-encrypted to that hub, never public chat. Keep private keys private.
3. Send direct messages to the node (not a broadcast). Wait at least 3 seconds between commands. Confirm VERSION and DIAG.
4. With **no mains connection**, use a simple isolated low-voltage switch or jumper between IO1 and RAK GND. Open = NORMAL after 2 seconds. Closed = ALARM after about 400 ms of sustained/recurring activity. Open again = NORMAL after 2 seconds without activity. Verify alarm and clear at the Fishlake gateway using STATUS and its test database, not public chat. Confirm READ and DIAG during both states.
5. Repeat boot with the input already active, a short noise pulse, and quick alarm/clear. Verify normal and active directed periodic telemetry and BLE/DM responsiveness. Observe actual RF timing. Test the AC detector separately in a verified enclosed fixture before connecting its isolated low-voltage output.

## DM commands

Case-insensitive, optional slash prefix, whitespace trimmed. DMs only; no remote setting changes or shutdown. Replies limited globally to one every 3 seconds. Decoded direct commands accept channel 0 for PKI or channel 0/1 for legacy channel encryption, as on Moab V20. Alarm ingest requires PKI.

| Command | Response |
| --- | --- |
| VERSION | Fishlake Sentinel V1 identification |
| READ / ALARM READ | Current filtered alarm state and raw GPIO |
| STATUS / ALARM STATUS | Same current state |
| DIAG / ALARM DIAG | State, raw input, queue-submission counter, state transitions, uptime |
| PING | PONG |
| HELP | Command list |
| TELEMETRY NOW | Immediate state reply to the requesting node (not a separate broadcast) |

## Sampling and automatic transmission

- Sample GPIO every 5 ms, no blocking sensor/BLE polling. Assert after 400 ms of recurring active samples (up to 120 ms gaps); clear after 2 seconds without activity. A scheduler gap exceeding 250 ms re-enters UNKNOWN; initial state is UNKNOWN until qualified.
- Automatically send a directed telemetry packet on qualified boot and each confirmed state change. A 16-entry RAM FIFO preserves short alarm/clear pairs during local submission delays. A full queue drops oldest and reports the cumulative lost count. Queue, state, and counters are volatile; no offline event persistence across reboots.
- Normal heartbeat every 300 s; alarm or unknown heartbeat every 60 s. Event submissions spaced at least 1 s; RF airtime, queue pressure and retransmissions can delay delivery. A local queue submission is NOT proof of RF reception. No email SLA claimed.
- Normal LongFast/default PSK is supported for direct commands. Automatic FLA1 telemetry explicitly requires the gateway public key and sender PKI key; it does not fall back to the public channel key. US region and TX must be configured.
- A disconnected/failed optocoupler or absent panel power can look NORMAL on this active-low circuit. A distinct power-loss input or supervised loop is future work. Communications loss must be evaluated separately by the server. The original local high-water alarm stays independent.

## Packet contract for next gateway/database work

Automatic reports use a 24-byte Meshtastic PRIVATE_APP packet: bytes 0–2 FLA, byte 3 protocol 1, bytes 4–6 state/reason/raw, byte 7 reserved zero, bytes 8–23 little-endian uint32 sequence, uptime, changes and lost. Only the designated PKI hub is the destination. READ/STATUS replies are direct TEXT_MESSAGE_APP. Example DM format (illustrative, not a real reading):

`FLA1 state=ALARM raw=0 reason=CHANGE seq=3 up_ms=12450 changes=2 lost=0`

state = ALARM, NORMAL, or UNKNOWN; raw = GPIO logic 0/1 at observation; reason = BOOT, CHANGE, HEARTBEAT, or DM; seq = per-boot submission counter; up_ms = unsigned event uptime (wraps); changes = state transition count including qualification; lost = RAM event FIFO overflow count. In text DM replies, numeric fields are decimal. In automatic binary packets, integers are encoded as described above. No device wall clock is asserted. Receiver must attach actual node ID, packet ID, gateway receive UTC time, RSSI/SNR where available. Validate source allowlist and authenticated upload, deduplicate on source and packet ID within bounded time, retain raw packets, handle uptime wrap/reboots and out-of-order packets. UNKNOWN must not clear an alarm; do not coerce to zero. DM replies are diagnostics, not independent new alarm events. Repeated ALARM heartbeat is not a new alarm transition.

Cloudflare check: `cces-monitor` already contains Fishlake NF / Fishlake / Doctor Creek (uncommissioned), with a readings.alarm integer field. No duplicate database, station or email rule created. Map FLA1 to that existing private tenant only after its actual RAK node ID and gateway are assigned and authorized. Preserve existing public/private settings. The gateway parser/ingestion, authenticated endpoint, UNKNOWN handling, notifications, and offline checks require separate integration and end-to-end validation before commissioning.

## Verification

The workflow compiles the actual RAK4631 target, runs native alarm-filter tests, checks that the UF2 and Nordic DFU ZIP contain the same application-only bytes, and publishes the manifest/checksums only on success. A successful CI build does not establish physical radio operation or electrical safety. Verify real bench transitions, DMs, reboot, RF loss, local alarm independence and cloud receipt before field use.

## In-place V1 routing correction (December 10, 2026)
Flash both updated V1 applications together. Automatic BOOT, CHANGE and HEARTBEAT now use the 24-byte FLA1 PRIVATE_APP binary format, addressed only to Fishlake Heltec FSLKBSN !92543130 (2454991152), with explicit PKI and requested mesh acknowledgment. No ordinary alarm chat broadcasts. Default LongFast channel works for DMs as in Moab V20 R14 (PKI channel 0 or legacy decoded channel 0/1; direct to this radio only). Exchange node public keys first; the RAK holds queued edges until the hub key is known, subject to the bounded FIFO. Diagnostic/read replies are ordinary direct text; the gateway only ingests a valid PKI read reply from the configured test RAK !48d70845. The RF ACK is not a Cloudflare delivery guarantee. This is a two-radio test mapping; future production hub ID changes require an explicit mapping update. No hardware acceptance yet.
