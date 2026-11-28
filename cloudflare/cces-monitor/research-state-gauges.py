"""Read-only diagnostic: discover public state gauges and time-series API."""
import concurrent.futures as cf
import urllib.request as u
import urllib.parse as p
import json,re
ROOT='https://services.arcgis.com/ZzrwjTRez6FJiOq4/arcgis/rest/services/'
HYDRO='https://udwri.hydroserver.org/api/sensorthings/v1.1/'
Q="UPPER(STATION_NAME) LIKE '%CASTLE%' OR UPPER(STATION_NAME) LIKE '%DAYSTAR%'"
def url(base,params): return base+'?'+p.urlencode(params)
jobs={
 'arcgis latest':url(ROOT+'Utah_Diversion_Measurement_Stations/FeatureServer/0/query',{'where':Q,'outFields':'*','returnGeometry':'true','outSR':4326,'f':'json'}),
 'arcgis network':url(ROOT+'Utah_Water_Right_Distribution_Network/FeatureServer/6/query',{'where':Q,'outFields':'*','returnGeometry':'true','outSR':4326,'f':'json'}),
 'hydro things':url(HYDRO+'Things',{'$filter':"contains(name,'Castle') or contains(name,'CASTLE') or contains(name,'Daystar') or contains(name,'DAYSTAR') or contains(name,'DayStar')",'$expand':'Locations,Datastreams','$top':100}),
 'hydro root':HYDRO,
 'state api':'https://waterrights.utah.gov/api/measurement/openapi.json',
 'state records':'https://waterrights.utah.gov/distribution/WaterRecords.asp?system_name=CASTLE+CREEK'
}
for key,lat,lon in [('cvic',38.65077,-109.41620),('daystar',38.63375,-109.36712)]:
 for service,layer in [('Utah_Diversion_Measurement_Stations',0),('Utah_Water_Right_Distribution_Network',6)]:
  jobs[key+' '+service]=url(ROOT+service+'/FeatureServer/'+str(layer)+'/query',{'where':'1=1','geometry':f'{lon-.007},{lat-.006},{lon+.007},{lat+.006}','geometryType':'esriGeometryEnvelope','inSR':4326,'outSR':4326,'spatialRel':'esriSpatialRelIntersects','outFields':'*','returnGeometry':'true','f':'json'})

for sid in [9920,9921]:
 for year in [2026,2027]:
  jobs[f'station {sid} year {year}']=url(f'https://waterrights.utah.gov/api/measurement/stations/{sid}',{'record_year':year})
 jobs[f'collection {sid}']=url('https://waterrights.utah.gov/api/measurement/scrape/dvrt-collection-data',{'station_id':sid,'fromDateTime':'2026-11-20T00:00:00','toDateTime':'2026-11-28T23:59:59'})
 jobs[f'legacy {sid}']=url('https://www.waterrights.utah.gov/cgi-bin/dvrtview.exe',{'Modinfo':'StationView','STATION_ID':sid,'RECORD_YEAR':2026})
jobs={k:v for k,v in jobs.items() if k.startswith(('station ','collection ','legacy '))}

def fetch(item):
 name,uri=item
 try:
  with u.urlopen(u.Request(uri,headers={'User-Agent':'CCES-Public-Water-Data-Research/1.0','Accept':'application/json,text/html'}),timeout=20) as r:
   data=r.read(2000000).decode('utf-8','replace')
   try:
    j=json.loads(data)
    if 'features' in j: j={'features':j['features'],'exceededTransferLimit':j.get('exceededTransferLimit')}
    if name=='state api': j={'paths':j.get('paths',{})}
    if name=='hydro things':
     j={'value':j.get('value',[]),'next':j.get('@iot.nextLink'),'error':j.get('error')}
    if name.startswith(('station ','collection ')):
     def summarize(x,depth=0):
      if isinstance(x,list):
       return {'count':len(x),'first':summarize(x[0],depth+1) if x else None,'last':summarize(x[-1],depth+1) if x else None,'sample': [summarize(v,depth+1) for v in x[-3:]] if depth<2 else []}
      if isinstance(x,dict):return {k:summarize(v,depth+1) for k,v in x.items()}
      return x
     j=summarize(j)
    result=json.dumps(j,ensure_ascii=True)
   except ValueError:
    result=' '.join(re.findall(r'.{0,120}(?:castle|daystar|station_id|gageview|dvrtview).{0,180}',data,re.I)[:35]) or data[:250]
   return name, f'HTTP {r.status} {result[:22000]}'
 except Exception as e:return name,str(e)
with cf.ThreadPoolExecutor(max_workers=5) as pool:
 for name,result in pool.map(fetch,jobs.items()):print(name,':',result,flush=True)
