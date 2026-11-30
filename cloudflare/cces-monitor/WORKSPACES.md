# CCES Monitor – Client workspaces

Dashboard: https://monitor.canyoncountryecological.com/

This branch is a dashboard-only redesign based on the published Heltec V14 R5 dashboard. No radio firmware, ingestion Worker, D1 schema, automatic DM schedules, station calibration or OTA state is changed.

## Navigation
- **Overview:** accessible workspaces, facility counts and alerts, and owner-only gateway status.
- **SE Utah Watersheds:** owner-only latest station summaries from Neon, including private stations, with separate field station and relay groups. Cloudflare DYP stations retain their native chart and CSV view. The full Vercel watershed site retains history, maps, calibration tools and its separate private-station login.
- **Client workspaces:** generated from existing client records, stable links using #client/<id>/alarms and #client/<id>/pumps. Fishlake NF has its own station/alarms and pump diagnostics; other existing clients are preserved. Each client sees only authorized facilities. Existing server-side permission checks are retained.
- **Administrative:** firmware, Auto DM, scheduled polls, gateway diagnostics and Setup. Creating a client automatically creates its workspace; sites, stations, contacts and credentials are managed in Setup. Cloudflare Access sign-in membership is still managed separately.

## Read-only watershed connection
The additive view in neon-station-summary.sql exposes only station metadata and latest supported sensor values, with original timestamps. The dedicated role cces_monitor_summary_reader has SELECT on the view, no raw creek_observations access, no write permissions, and no admin privileges. Its DSN is stored only as the Worker secret WATERSHED_PORTAL_DSN. No data is copied to D1. Only an authenticated CCES administrator may call /api/workspaces/watersheds. If Neon is unavailable, the existing public endpoint is used and marked explicitly as partial; private Vercel cookies and owner credentials are never forwarded.

## Deployment and rollback
Upload cloudflare/cces-monitor/worker-workspaces.js to the cces-monitor dashboard Worker only, preserving existing bindings, secrets, routes, compatibility date and settings, with the additional summary DSN secret. Do not deploy to cces-monitor-ingest or cces-mesh-remote. Previous dashboard Worker version: 8647e807-5c72-4af4-9058-fc5b97f9d0b1. The new read-only Neon view is additive; no D1 migration is required.

## Branded dashboard links

- https://monitor.canyoncountryecological.com/ — main overview.
- https://castlevalley.canyoncountryecological.com/ — Castle Valley workspace.
- https://fishlake.canyoncountryecological.com/ — Fishlake NF workspace.
- https://watersheds.canyoncountryecological.com/ — administrator-only watershed workspace.

All hostnames bind to the same cces-monitor dashboard Worker and the same existing Cloudflare Access application/audience and email allow policy. The hostname selects an initial view only after authentication and only among the client's authorized workspaces. Explicit hash navigation remains subject to the existing client and administrator authorization checks. An unauthorized workspace defaults to the user's permitted overview. No extra database, firmware changes, or permissions are created. The original workers.dev address is retained.

### Water display precision
Water levels, stage, sensor distance and discharge are displayed to two decimal places (including trailing zeros) throughout the client and watershed workspaces and history tables. Raw observations, CSV export precision, calibration, alert thresholds and battery/temperature formatting are unchanged. Invalid distance and uncalibrated stage remain missing.

### Compact client overview
Client workspaces show current readings, report timestamps, battery and status within compact responsive station cards. State-gauge cards show latest height, hourly discharge and daily mean to two decimals; full 48-hour charts, raw tables, refresh controls and CSV are available using **View history**. This is presentation only; source data, roles and alert settings are unchanged.

### Station detail redesign
Opening a station now replaces the overview with a dedicated observation page inspired by the Vercel watershed dashboard. Linked radio and state sources display current measurement cards, source timestamps, metric tabs, chart point inspection, paginated measurements and source-specific CSV exports. Empty HTTP logger summaries are hidden for linked stations; genuine HTTP logger data remain accessible. Water values retain two decimal places, while raw exports preserve precision. No rating is invented for an uncalibrated sensor, and invalid distance remains missing.

### November 29 station UI refinement
The Stations tab now has green/yellow/red status indicators, and history charts have period buttons and pointer/touch readouts. Battery percentage and voltage are taken from separate newest non-null reports, with independent timestamps. Low battery warning is 20% or less. Discharge placeholders never fabricate flow; state discharge remains its own source. Daystar station/site/cache removed, CVIC preserved. No firmware or alarm rules changed. See [state gauge notes](STATE-GAUGES.md).
