# CCES configurable station profiles

Dashboard: https://monitor.canyoncountryecological.com/

Administrative → Setup → Station & instrument builder. Choose a site, enter a station name, category, instrument model, connection type and notes. Add multiple templates or custom channels (up to 16). Each channel defines a JSON key, display label, numeric/boolean/text type and unit. Alarm and dual-pump options control client views. Existing stations without a profile retain the legacy alarm, level, battery and pump behavior. Existing station profile edits preserve credentials, site, report settings and historical channel identity.

Templates include HOBO temperature, MX2001 water level/temperature, flow/discharge, ultrasonic, groundwater, radar, dry contact alarms, lift/pump, equipment, weather, water quality, soil, air quality, battery/solar and custom. A template defines the data contract; it does not install drivers, connect a logger, configure a RAK, compute flow from stage, calibrate sensors or convert units. The gateway must send matching values to its station-specific HTTP endpoint. Alarm-enabled stations must send an explicit boolean alarm; numeric thresholds and custom boolean channels are not automatically alarm rules. Pump diagnostics retain the existing pumps format. Offline alarms use the configured report threshold.

## Example

POST to the existing ingest Worker /api/ingest/<station-id> using the station's bearer token and application/json.
```json
{"message_id":"sample_0001","observed_at":"2026-11-28T17:00:00Z","measurements":{"water_level_ft":1.25,"water_temperature_f":42.3}}
```
Only configured keys and matching value types are accepted. Missing/null values are not fabricated. Include "alarm":false or true for alarm-enabled stations. Existing legacy packets remain valid. Station summaries use the newest observed report; charts and CSV use actual received rows. Text fields are displayed in history and CSV; boolean channels use 0/1 plots.

## Deployment

Apply additive migration station-profiles.sql to cces-monitor D1 (check columns first), then deploy worker-ingest-profiles.js to cces-monitor-ingest and worker-workspaces.js to cces-monitor, preserving bindings/secrets/routes and existing ingestion cron. Never deploy to cces-mesh-remote. No Heltec or RAK firmware changes. Rollback dashboard version 6393c771-053c-4ad4-ad8e-6763c5c014af and ingest version c95ff617-b3ab-4cfe-b63e-c780769817b4; additive columns can remain.
