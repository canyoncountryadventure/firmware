CREATE TABLE IF NOT EXISTS station_external_sources(
 station_id TEXT NOT NULL REFERENCES stations(id) ON DELETE CASCADE,
 source_key TEXT NOT NULL UNIQUE CHECK(source_key IN ('cvic','daystar')),
 PRIMARY KEY(station_id,source_key)
);