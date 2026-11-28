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
    result=json.dumps(j,ensure_ascii=True)
   except ValueError:
    result=' '.join(re.findall(r'.{0,120}(?:castle|daystar|station_id|gageview|dvrtview).{0,180}',data,re.I)[:35]) or data[:250]
   return name, f'HTTP {r.status} {result[:22000]}'
 except Exception as e:return name,str(e)
with cf.ThreadPoolExecutor(max_workers=5) as pool:
 for name,result in pool.map(fetch,jobs.items()):print(name,':',result,flush=True)
