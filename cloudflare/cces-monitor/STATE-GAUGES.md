# Castle Valley external state diversion gauges

The existing Diversion station retains DYP-A08 sensor 2 and receives a separate Utah DWRi gauge card for Castle Valley Irrigation Company. Daystar is a new station for Castle Valley Incorporated. The state gauge identity is provisional until the active ArcGIS public feed returns a unique matching name and location within 500 meters of the documented inventory coordinates. The state portal link remains available regardless of API availability. Values and timestamps are displayed as published, with no inferred units, no synthetic readings, no mixing with the CCES ultrasonic measurements and no historical import until the upstream identifiers are verified. No cron, firmware, gateway control or ingestion changes.

Sources:
- https://www.utah.gov/pmn/files/1510877.pdf (automated gauges at both diversions)
- https://www.ucrcommission.com/wp-content/uploads/2025/04/UCRC-BIL-DCP-Diversion-Measurement-and-Telemetry-Needs-FINAL.pdf (approximate coordinates)
- https://services.arcgis.com/ZzrwjTRez6FJiOq4/ArcGIS/rest/services/Utah_Diversion_Measurement_Stations/FeatureServer/0 (public latest value service)
- https://maps.waterrights.utah.gov/EsriMap/map.asp?layersToAdd=distribution

Apply station-external-sources.sql first. Assign only the two intended station/source pairs. Dashboard endpoint checks client access and station assignment before making a fixed-host, read-only query. Previous dashboard version: d6315e2c-ffea-4f08-b69e-ac4cdf36ee3d.