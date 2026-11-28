# Castle Valley external state diversion gauges

The Diversion station retains DYP-A08 sensor 2; Daystar is a separate station. Utah Division of Water Rights (DWRi) HydroServer observations are read-only, separate from CCES radio and HOBO records.

## Verified source identities

| Station | DWRi ID/name | Hourly discharge UUID | Hourly gauge height UUID | Daily discharge UUID |
|---|---|---|---|---|
| Diversion | 9921 / CVIC DIVERSION | 01a04875-ee71-7c5e-93c0-694701ec8661 | 01a04875-f62c-7712-9b23-ebe4c620b55a | 01a04875-fe2f-788e-8162-41312d0a01ff |
| Daystar | 9920 / QUAKIE POND | 01a04876-0669-7bf1-81f0-4186c13bb87d | 01a04876-0e89-7b27-b497-36fda4478fe2 | 01a04876-172d-7c98-825b-74dc359b43bc |

Hourly source record starts: July 7, 2025 (Diversion); June 20, 2025 (Daystar). Daily provisional discharge starts January 1, 2026 in HydroServer. The dashboard uses the existing 24-hour, 48-hour, 7-day and 30-day range selector; these are rolling windows. Hourly observations are raw, daily values provisional. Gauge height is relative to the state gauge's own datum, not CCES stage. Latest cards show published observation times, zero is valid, hourly data older than three hours is labeled stale, and unavailable series are not filled. State CSV export is separate. Data are requested on demand, with five-minute caching, no D1 duplication, no new cron or radio traffic.

Correct URL syntax (UUID must be single-quoted): https://hydroserver.waterrights.utah.gov/api/sensorthings/v1.1/Datastreams('01a04875-ee71-7c5e-93c0-694701ec8661')/Observations

[Live upstream verification](https://github.com/canyoncountryadventure/firmware/actions/runs/46176809563): Nov 28 2026 10:00 MST, CVIC 1.938 cfs / 0.632 ft; 11:00 MST, Daystar 0.000 cfs / 0.006 ft. Daily Nov 27: 1.897 and 0.020 cfs respectively.

API requires the existing authorized station-to-client assignment; fixed datastream IDs are not caller-supplied. Existing ArcGIS fallback endpoint remains unchanged. No changes to firmware, ingestion, gateway control, cron, station data or client credentials. Previous production dashboard version: b272b5d6-731b-4344-80f7-2aed409fb2b0.

Sources: [Utah state gauge portal](https://maps.waterrights.utah.gov/EsriMap/map.asp?layersToAdd=distribution), [HydroServer](https://hydroserver.waterrights.utah.gov), [Utah public station layer](https://services.arcgis.com/ZzrwjTRez6FJiOq4/ArcGIS/rest/services/Utah_Diversion_Measurement_Stations/FeatureServer/0).

## 48-hour station history

Diversion and Daystar now show rolling 48-hour charts directly on their station cards, default to 48 hours in Explore data, and provide a raw hourly table with height (ft) and discharge (cfs) matched by exact observation timestamp. The paired CSV retains the original numerical source values and UTC timestamps; missing observations remain blank. This is live state history, not a copy in D1. Other station defaults and firmware are unchanged.

## Stored fallback (2026-11-28)

Production D1 migration: `CREATE TABLE IF NOT EXISTS state_gauge_observations (source_key TEXT NOT NULL CHECK(source_key IN ('cvic','daystar')), series TEXT NOT NULL CHECK(series IN ('stage','flow','daily')), observed_at TEXT NOT NULL, value REAL NOT NULL, PRIMARY KEY(source_key,series,observed_at)) WITHOUT ROWID;`

Seeded directly from verified HydroServer observations: Diversion 47 paired hourly readings, Daystar 48 pairs (190 individual observations). Existing station history and firmware tables are untouched. Authorized history requests merge stored rows with live observations, writing only new or changed values; when the upstream request fails the stored state readings remain visible and labeled. The 48-hour raw tables are expanded by default. No fake zero values or interpolation. This small dedicated cache supersedes the earlier no-storage design; no new scheduled task or firmware change.
