# Castle Valley external state diversion gauge

Diversion (CVIC, Utah DWRi ID 9921) retains its linked DYP-A08 sensor 2. State measurements remain separate from CCES radio measurements. Daystar was retired on November 29, 2026: its station, site, external link, and 96 cached observations were removed from production D1; its source configuration is no longer supported. The 94 existing CVIC observations were preserved.

## Verified CVIC source

- Hourly discharge: `01a04875-ee71-7c5e-93c0-694701ec8661`
- Hourly gauge height: `01a04875-f62c-7712-9b23-ebe4c620b55a`
- Provisional daily discharge: `01a04875-fe2f-788e-8162-41312d0a01ff`

Correct [HydroServer observation endpoint](https://hydroserver.waterrights.utah.gov/api/sensorthings/v1.1/Datastreams('01a04875-ee71-7c5e-93c0-694701ec8661')/Observations). State observations are retrieved on demand and cached in D1 as a fallback. State gauge height is not CCES calibrated stage. Numeric zero is valid, missing values are not estimated, and hourly data older than three hours is labeled stale. The latest verified state observations and the raw historical CSV are independent of the CCES radio data. History has graph-adjacent range buttons (6, 12, 24, 48, 72, 168, 336 and 720 hours), measurement tabs and point inspection. The dashboard displays two decimal places but raw exports preserve source precision. Authorization is enforced by station-to-client assignment. No new scheduled synchronization was introduced.

[Utah state gauge portal](https://maps.waterrights.utah.gov/EsriMap/map.asp?layersToAdd=distribution) · [Castle Valley dashboard](https://castlevalley.canyoncountryecological.com/).
