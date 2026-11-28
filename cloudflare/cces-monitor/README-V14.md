# V14 dashboard and remote gateway coordination

Source is based on the actual live November 28 dashboard, preserving the lift, pump, water monitoring, home and firmware pages. `worker-v14.js` adds admin-only four-slot scheduling, desired/device reconciliation, independent controls, boot-time correction, installed revision, and compact memory trend history. Device replies are labelled queued, not falsely described as accepted backend readings.

Deploy schema first (inspect PRAGMA; ALTER only absent columns), then compatible cces-mesh-remote Worker and cces-monitor Worker, retaining all existing bindings, secrets, domains, compatibility settings and cron schedules. R12 does not send the V14 config header; its protocol and existing controls remain unchanged. Do not deploy a stale dashboard source over a newer live version. Save exact pre-deploy Worker versions and compare live source hashes first. No table deletions, no manual reset of gateway config, no OTA approval until full CI and deployment checks pass.

V14 default: all four slots OFF; normal 15-minute health; full hourly or new failure/boot/on demand; 5-minute config; optional verbose 5-minute diagnostics; preventive reboot 12h. Schedule edits use separate revision from legacy AUTO overrides. Radio edits reconcile by compare-and-swap. Admin explicitly adopts pending device changes or forces a new cloud revision to resolve a conflict.

Deployment and firmware release links: [V14 root](../../README.md), [V14 CI](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_cca_heltec_gateway_v14.yml), [R12 rollback BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/18847a4b324325e8ccdaa0590a14f1e25813cf9a/downloads/Heltec-Gateway-v13/Heltec-Gateway-v13-11-27-26-r12.bin).
