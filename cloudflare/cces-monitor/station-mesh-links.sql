-- Additive, existing radio records stay in their native tables.
CREATE TABLE IF NOT EXISTS station_mesh_links(
 station_id TEXT NOT NULL REFERENCES stations(id) ON DELETE CASCADE,
 node_num INTEGER NOT NULL UNIQUE REFERENCES mesh_stations(node_num) ON DELETE RESTRICT,
 PRIMARY KEY(station_id,node_num)
);
