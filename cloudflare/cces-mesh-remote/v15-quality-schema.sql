-- Additive only. Apply to current D1 after schema inspection; no legacy data modification.
CREATE TABLE IF NOT EXISTS mesh_water_quality_nodes (node_num INTEGER PRIMARY KEY, enabled INTEGER NOT NULL DEFAULT 1 CHECK(enabled IN (0,1)));
CREATE TABLE IF NOT EXISTS mesh_water_quality (
 node_num INTEGER NOT NULL, packet_id INTEGER NOT NULL, received_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
 sequence INTEGER NOT NULL, state INTEGER NOT NULL, suspect INTEGER NOT NULL, missed INTEGER NOT NULL,
 point_offset INTEGER NOT NULL,total_points INTEGER NOT NULL,peak_distance_mm INTEGER,peak_timestamp INTEGER,
 points_json TEXT NOT NULL,raw_payload TEXT NOT NULL,PRIMARY KEY(node_num,packet_id)
);
CREATE INDEX IF NOT EXISTS mesh_water_quality_node_time ON mesh_water_quality(node_num,received_at);
