# CCES Monitor – Client workspaces

Dashboard: https://monitor.canyoncountryecological.com/

This branch contains the dashboard-only workspace redesign based on the published Heltec V14 R5 dashboard. No radio firmware, gateway ingestion Worker, schema migration, schedules or OTA controls are changed.

## Navigation
- Overview: all workspaces accessible to the signed-in account, facility counts and alerts; owner sees gateway health.
- SE Utah Watersheds: owner-only public Vercel/Neon station summaries plus separate D1 water-distance stations. The full watershed dashboard retains its own private-station authentication and historical charts. No private login cookies or credentials are forwarded.
- Client workspaces: generated from existing client records, stable links using #client/<id>/alarms and #client/<id>/pumps. Each client sees only authorized facilities; server-side permission checks remain unchanged.
- Administrative: firmware, Auto DM, scheduled polls and diagnostics, and Setup. Create clients, sites, stations, contacts, and manage tokens; access policy membership is managed separately.

## Deployment
Source: cloudflare/cces-monitor/worker-workspaces.js. Upload to the cces-monitor dashboard Worker only, retaining existing bindings, secrets, compatibility date, routes and settings. Do not deploy to cces-monitor-ingest or cces-mesh-remote. Rollback Worker version 8647e807-5c72-4af4-9058-fc5b97f9d0b1. No database migration needed.
