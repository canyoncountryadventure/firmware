-- Separate test data; no writes to readings, stations, station_mesh_links, alerts or watershed tables.
CREATE TABLE IF NOT EXISTS fishlake_sentinel_config (
 gateway_id TEXT PRIMARY KEY CHECK(gateway_id='heltec-fishlake'),
 revision INTEGER NOT NULL DEFAULT 1 CHECK(revision>0),
 poll_enabled INTEGER NOT NULL DEFAULT 1 CHECK(poll_enabled IN (0,1)),
 poll_minutes INTEGER NOT NULL DEFAULT 5 CHECK(poll_minutes IN (5,10,15,30,60)),
 reboot_hours INTEGER NOT NULL DEFAULT 0 CHECK(reboot_hours IN (0,12,24,168)),
 verbose INTEGER NOT NULL DEFAULT 0 CHECK(verbose IN (0,1)),
 ota_enabled INTEGER NOT NULL DEFAULT 0 CHECK(ota_enabled IN (0,1)),
 ota_version TEXT, ota_url TEXT, ota_sha256 TEXT
);
INSERT OR IGNORE INTO fishlake_sentinel_config(gateway_id) VALUES('heltec-fishlake');
CREATE TABLE IF NOT EXISTS fishlake_sentinel_test_packets (
 id INTEGER PRIMARY KEY, node_num INTEGER NOT NULL CHECK(node_num=1222051909),
 packet_id INTEGER NOT NULL, node_uptime_ms INTEGER NOT NULL, seq INTEGER NOT NULL,
 state TEXT NOT NULL CHECK(state IN ('ALARM','NORMAL','UNKNOWN')),
 reason TEXT NOT NULL CHECK(reason IN ('BOOT','CHANGE','HEARTBEAT','DM')),
 raw INTEGER NOT NULL CHECK(raw IN (0,1)), received_at TEXT NOT NULL,
 gateway_rx_utc INTEGER, age_ms INTEGER NOT NULL, rssi INTEGER NOT NULL, snr REAL NOT NULL,
 changes INTEGER NOT NULL, node_lost INTEGER NOT NULL, gateway_dropped INTEGER NOT NULL,
 UNIQUE(node_num,packet_id,node_uptime_ms,seq)
);
CREATE INDEX IF NOT EXISTS fishlake_sentinel_test_received ON fishlake_sentinel_test_packets(received_at);
CREATE TABLE IF NOT EXISTS fishlake_sentinel_health (
 gateway_id TEXT PRIMARY KEY CHECK(gateway_id='heltec-fishlake'), received_at TEXT NOT NULL, body TEXT NOT NULL CHECK(json_valid(body))
);

CREATE TABLE IF NOT EXISTS fishlake_sentinel_seeed_test_packets (
 id INTEGER PRIMARY KEY, node_num INTEGER NOT NULL CHECK(node_num=3257761772),
 packet_id INTEGER NOT NULL, node_uptime_ms INTEGER NOT NULL, seq INTEGER NOT NULL,
 state TEXT NOT NULL CHECK(state IN ('ALARM','NORMAL','UNKNOWN')),
 reason TEXT NOT NULL CHECK(reason IN ('BOOT','CHANGE','HEARTBEAT','DM')),
 raw INTEGER NOT NULL CHECK(raw IN (0,1)), received_at TEXT NOT NULL,
 gateway_rx_utc INTEGER, age_ms INTEGER NOT NULL, rssi INTEGER NOT NULL, snr REAL NOT NULL,
 changes INTEGER NOT NULL, node_lost INTEGER NOT NULL, gateway_dropped INTEGER NOT NULL,
 UNIQUE(node_num,packet_id,node_uptime_ms,seq)
);
CREATE INDEX IF NOT EXISTS fishlake_sentinel_seeed_received ON fishlake_sentinel_seeed_test_packets(received_at);
