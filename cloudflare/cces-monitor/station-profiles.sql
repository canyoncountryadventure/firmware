-- Additive. Apply each statement only if PRAGMA table_info confirms the column is absent.
ALTER TABLE stations ADD COLUMN profile_json TEXT;
ALTER TABLE readings ADD COLUMN measurements_json TEXT;
