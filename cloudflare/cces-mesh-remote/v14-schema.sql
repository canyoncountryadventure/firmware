-- Additive migration. Apply each ALTER only if PRAGMA table_info shows the column absent.
-- Existing V13 reads, writes, firmware approvals and station tables remain unchanged.
ALTER TABLE mesh_gateway_health ADD COLUMN v14_json TEXT;
ALTER TABLE mesh_gateway_reset_diag ADD COLUMN boot_token TEXT;
ALTER TABLE mesh_gateway_tls_diag ADD COLUMN trace_key TEXT;
CREATE UNIQUE INDEX IF NOT EXISTS idx_v14_reset_boot ON mesh_gateway_reset_diag(gateway_id,boot_token) WHERE boot_token IS NOT NULL;
CREATE UNIQUE INDEX IF NOT EXISTS idx_v14_trace_key ON mesh_gateway_tls_diag(gateway_id,trace_key) WHERE trace_key IS NOT NULL;
CREATE TABLE IF NOT EXISTS mesh_gateway_v14_controls (
  gateway_id TEXT PRIMARY KEY,
  schedule_revision INTEGER NOT NULL DEFAULT 1 CHECK(schedule_revision>0),
  force_revision INTEGER NOT NULL DEFAULT 0,
  slots_json TEXT NOT NULL,
  control_revision INTEGER NOT NULL DEFAULT 1,
  verbose_diagnostics INTEGER NOT NULL DEFAULT 0 CHECK(verbose_diagnostics IN (0,1)),
  preventive_reboot_hours INTEGER NOT NULL DEFAULT 12 CHECK(preventive_reboot_hours IN (0,12,24,168)),
  updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
);
INSERT OR IGNORE INTO mesh_gateway_v14_controls(gateway_id,slots_json)
VALUES('heltec-moab','[{"node":0,"interval_minutes":0,"mode":0},{"node":0,"interval_minutes":0,"mode":0},{"node":0,"interval_minutes":0,"mode":0},{"node":0,"interval_minutes":0,"mode":0}]');
