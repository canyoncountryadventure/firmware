# CCES watershed alert scheduler

Deployed Worker: `cces-watershed-alert-scheduler`. Cron: `*/15 * * * *` (UTC). No public Worker or preview URL. Source in this directory; apply schema.sql to the existing cces-monitor D1 database before deployment. The only D1 write is a single updated health row; no telemetry or alerts are copied.

The Worker calls the fixed Vercel watershed-heartbeat endpoint using its own scoped SCHEDULER_SECRET. The matching production-only Vercel secret is CCES_WATERSHED_SCHEDULER_SECRET. It cannot authorize emergency telemetry backfill. Do not commit credentials. The actual alert rules, atomic state transitions and email outbox remain in Neon moab_watersheds, and the Vercel endpoint retains the existing email encryption and sending logic.

## Acceptance and cutover
The legacy Meshtastic-only GitHub schedule was retired November 28, 2026, after all five rules were migrated to the active watershed database. The repaired watershed GitHub heartbeat passed a real rerun. Cloudflare's new 15-minute schedule is configured; the first scheduled invocation must still be verified. Keep the existing watershed GitHub 30-minute schedule and Vercel daily fallback until Cloudflare returns HTTP 200, configured=true and the expected rule count in at least two scheduled executions. Query D1: SELECT * FROM watershed_scheduler_health WHERE id=1. The current row records checked_at, status, HTTP result, rule count, created and dispatched counts, and last successful execution. Verify Resend acceptance on a real or intentionally generated test notification separately. The existing outbox's row locks and idempotency prevent duplicate claims during overlap.

After successful acceptance, remove only the watershed GitHub cron schedule (retain manual dispatch), and optionally the redundant Vercel daily cron; retain the Vercel alert endpoint while Cloudflare invokes it. This is a scheduler migration, not a migration of the Neon alert database or the email-delivery engine. To roll back, keep/reinstate GitHub schedule and remove this Worker's cron. No firmware, gateway config, station data, client Access policy, or existing Cloudflare ingest schedules should be modified.

[Meshtastic source](https://github.com/canyoncountryadventure/Meshtastic) · [Watershed alerts](https://seutahwatersheds.vercel.app/notifications)
