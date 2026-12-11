# Fishlake Heltec Gateway V2 — protocol design and commissioning

## Deployment update — December 11, 2026

The V2 bridge application is installed and reported protocol 4 / registry revision 11 at 15:20:27 MST. The authenticated FLP2 receiver and single-station registry editor are deployed; the active station is Seeed !c22d7fec. The server accepts one station or an empty registry today, despite the gateway's four-slot design. Actual radio replies and pump records are not yet verified. RAK V3 acquisition and remote calibration are still outstanding. See the [current README](../README.md). The remainder is the original design record; statements about absent server deployment and no authorized update are historical.

Dedicated industrial gateway; no air-quality/HOBO/ultrasonic sensor functionality enabled. Retains the existing FLA1 alarm packet, PKI routing, dedicated Fishlake credential and TLS, recovery supervisor, and independent signed OTA loader. No device deployment authorized by this commit.

### Current registry and relay operation

- In [Fishlake administration](https://fishlake.canyoncountryecological.com/#admin), use **Approved node registry** to add a node ID and radio make, select an existing desired node and remove it, or edit its make. The separate commissioning form does not add or remove nodes.
- The live receiver supports one assigned station, or an empty registry. Removal is pending until the gateway acknowledges the new revision; adding never silently replaces an existing desired station. Historical observations are preserved. Check the desired and applied revisions; use `SYNC` followed by `HEALTH` to request an earlier fetch and status report. The heartbeat alone does not push a change.
- Relay-only radios do not belong in the station registry. Standard Meshtastic RF forwarding is separate from Fishlake's application-level allowlist; the original station's source ID and PKI destination remain the basis for accepting FLA1/FLP2. Configure any necessary relay with compatible region, modem preset, frequency slot, appropriate rebroadcast mode and sufficient hop limit; verify RF delivery in both directions. Do not assign a relay-only radio as the Doctor Creek station.

### Heltec V2 private DM reference

Send to `!92543130`, case-insensitive; wait at least three seconds between commands.

| Command | Result |
|---|---|
| `VERSION` | Running gateway firmware identity |
| `STATUS` / `DIAG` | Last known registry and station status, queue, dropped count, HTTP, Wi-Fi, configuration and loader state |
| `PING` | PONG |
| `SYNC` | Request a cloud configuration fetch, rate limited |
| `HEALTH` | Request heartbeat |
| `HELP` | Supported commands |
| `POLL` / `POLL ALARM` | Request ALARM READ if exactly one station is assigned |
| `POLL !c22d7fec` | Target an approved node for alarm reading; substitute the current ID |
| `STATUS !c22d7fec` | Cached status of the specified approved node |
| `POLL PUMP !c22d7fec` | Request PUMP READ replay from the specified approved node; requires compatible field firmware, not yet released for the two-pump RAK |

A submitted poll is not proof of a station reply or cloud receipt. Pump rescue and alarm rescue are independent V2 commissioning settings; the legacy gateway polling fields only apply to V1. Station commands are sent directly to the field radio: `VERSION`, `READ`, `ALARM READ`, `STATUS`, `DIAG`, `PING`, `HELP`; `VOLTAGE` is available on the analog alarm builds. Confirm the station version before using V2 threshold commands. No remote pump calibration is claimed.

## Protocol 4
GET /v10/config with X-CCA-Gateway-Version: fishlake-v2-dynamic. The server must return an authenticated complete, monotonically revised nodes array (0–4 distinct valid node IDs) and per-node auto_dm settings. Empty is meaningful. Disabled/omitted auto_dm means no rescue polling; alarm acceptance remains enabled for a listed node. Invalid, duplicate, gateway/self or broadcast IDs and stale revisions are rejected. Equal revision must have identical registry contents. Registry persisted and read back before application; boot without valid V2 registry is empty until authenticated sync. Old V1 identity is not silently restored.

Health firmware FISHLAKE-GATEWAY-V2; auto_dm_state.poll_protocol=4, registry_revision, stations[] keyed by ID; node=0 for empty, first occupied slot otherwise. Server must verify the full reported set and revision, not just first ID. No server migration in this commit. Old receiver rejects V2 health/new-node alarms. Preserve V1 production path until compatible receiver and admin controls have been deployed and verified. Existing single-target force_poll_revision is supported only with exactly one configured station. Targeted mesh commands POLL !xxxxxxxx and STATUS !xxxxxxxx work for approved IDs; status/diag and SYNC/HEALTH retained.

## Still required before bench release
- Compile and verify CI artifacts; confirm actual firmware ID and read-back config revision.
- Server-side revisioned multi-node editor, explicit empty list, per-node alarm histories and commissioning state, removal/pending queue policy, full health acknowledgement; do not mix multiple sources into one alarm state.
- The gateway decodes and queues FLP2 pump summaries and has independent optional pump rescue polling. The RAK V3 encoder and authenticated /v2/pumps cloud ingest are not yet implemented/deployed. Authenticated remote calibration/diagnostic writes, targeted cloud polls and durable event spool are follow-on work. Both alarm and pump queues are bounded RAM only; health exposes their depth and drops.
- Bench-test add/remove/reorder/empty, reboot with and without Wi-Fi, invalid configuration, PKI rejection, alarms and OTA recovery before enabling any notifications or field deployment.

## FLP2 pump wire contract

140 bytes, little endian, on PKI PRIVATE_APP to the Fishlake gateway. Header: bytes 0–3 F,L,P,2; uint32 boot ID, interval sequence, interval start uptime ms, end uptime ms, and age of interval end at radio submission; byte 24 reason (0 automatic, 1 replay), remaining three bytes zero. Two fixed 56-byte pump groups: running state (0 unknown, 1 off, 2 on), fault state (0 unknown, 1 no fault, 2 fault), quality bitmask (1 clipped, 2 uncalibrated), reserved zero, then 13 uint32 metrics in FishlakePumpProtocol.h order. 0xffffffff means unavailable. Current units mA; durations ms except cumulative runtime seconds; counts unscaled. Retransmits retain boot/seq/start/end and update age. A replay must not reset the automatic freshness watch. No new fake measurements on manual reads. Reboot-buffered records without a reliable age must not be marked fresh.

Gateway prioritizes alarm upload, then separately uploads FLP2 JSON to /v2/pumps. The receiver must authenticate, check configured source and quality, deduplicate by node/boot/seq, preserve interval boundaries, reject overlaps and avoid counting replay twice. Before field use, reconcile quality flags and time uncertainty in the dashboard, and prove actual packet payload size, ADC sampling, calibration, and RF airtime on RAK V3. Optional pump_auto_dm config entries (id, enabled, interval_minutes) are independently persisted and default disabled. PUMP READ asks the node to replay its last completed interval.
