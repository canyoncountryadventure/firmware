-- Additive, read-only bridge. Create only in moab_watersheds.
CREATE SCHEMA IF NOT EXISTS cces_monitor_portal;
CREATE OR REPLACE VIEW cces_monitor_portal.station_summary WITH (security_barrier=true) AS
SELECT s.node_num,s.station_name,s.waterbody,s.station_type,
COALESCE((
 SELECT jsonb_agg(jsonb_build_object(
   'telemetry_type',r.telemetry_type,'observed_at',r.observed_at,'received_at',r.received_at,
   'temperature_c',COALESCE(to_jsonb(r.temperature_c),r.metrics->'temperature_c'),
   'metrics',jsonb_build_object(
    'water_level_ft',r.metrics->'water_level_ft','stage_mm',r.metrics->'stage_mm',
    'distance_mm',r.metrics->'distance_mm','stage_calibrated',r.metrics->'stage_calibrated',
    'distance_valid',r.metrics->'distance_valid','battery_level',r.metrics->'battery_level',
    'soil_moisture_percent',r.metrics->'soil_moisture_percent')
 ) ORDER BY r.telemetry_type)
 FROM (
  SELECT DISTINCT ON (o.telemetry_type) o.telemetry_type,o.observed_at,o.received_at,o.temperature_c,o.metrics
  FROM public.creek_observations o
  WHERE o.node_num=s.node_num
   AND o.telemetry_type IN ('device','environment','mx2001','rugged_troll','soil','water_distance')
   AND (o.node_num<>1252758033 OR o.observed_at>=TIMESTAMPTZ '2026-10-29T00:00:00Z')
  ORDER BY o.telemetry_type,o.observed_at DESC NULLS LAST,o.source_id DESC
 ) r
),'[]'::jsonb) AS latest
FROM public.creek_stations s WHERE s.enabled;
-- Provision cces_monitor_summary_reader using Neon read_only access scoped ONLY
-- to schema cces_monitor_portal. Verify SELECT on the view and no raw-table rights.
-- Store its DSN only as the Worker secret WATERSHED_PORTAL_DSN.
