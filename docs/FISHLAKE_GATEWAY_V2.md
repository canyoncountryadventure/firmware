# Fishlake Heltec Gateway V2 — development candidate

Dedicated industrial gateway; no air-quality/HOBO/ultrasonic sensor functionality enabled. Retains the existing FLA1 alarm packet, PKI routing, dedicated Fishlake credential and TLS, recovery supervisor, and independent signed OTA loader. No device deployment authorized by this commit.

## Protocol 4
GET /v10/config with X-CCA-Gateway-Version: fishlake-v2-dynamic. The server must return an authenticated complete, monotonically revised nodes array (0–4 distinct valid node IDs) and per-node auto_dm settings. Empty is meaningful. Disabled/omitted auto_dm means no rescue polling; alarm acceptance remains enabled for a listed node. Invalid, duplicate, gateway/self or broadcast IDs and stale revisions are rejected. Equal revision must have identical registry contents. Registry persisted and read back before application; boot without valid V2 registry is empty until authenticated sync. Old V1 identity is not silently restored.

Health firmware FISHLAKE-GATEWAY-V2; auto_dm_state.poll_protocol=4, registry_revision, stations[] keyed by ID; node=0 for empty, first occupied slot otherwise. Server must verify the full reported set and revision, not just first ID. No server migration in this commit. Old receiver rejects V2 health/new-node alarms. Preserve V1 production path until compatible receiver and admin controls have been deployed and verified. Existing single-target force_poll_revision is supported only with exactly one configured station. Targeted mesh commands POLL !xxxxxxxx and STATUS !xxxxxxxx work for approved IDs; status/diag and SYNC/HEALTH retained.

## Still required before bench release
- Compile and verify CI artifacts; confirm actual firmware ID and read-back config revision.
- Server-side revisioned multi-node editor, explicit empty list, per-node alarm histories and commissioning state, removal/pending queue policy, full health acknowledgement; do not mix multiple sources into one alarm state.
- Pump telemetry wire/ingest integration with the forthcoming RAK V3, authenticated remote calibration/diagnostic commands, separate pump timers, targeted cloud polls, durable event spool and loss counters are follow-on work. This candidate still has the V1 RAM alarm queue.
- Bench-test add/remove/reorder/empty, reboot with and without Wi-Fi, invalid configuration, PKI rejection, alarms and OTA recovery before enabling any notifications or field deployment.
