"""Confirm the official chart JSON and HydroServer datastreams."""
import urllib.request as u,urllib.parse as p,concurrent.futures as cf,json
host='https://waterrights.utah.gov'
hs='https://hydroserver.waterrights.utah.gov'
def get(url):
 with u.urlopen(u.Request(url,headers={'User-Agent':'CCES public water data research','Accept':'application/json'}),timeout=15) as r:
  return json.loads(r.read(5000000))
def job(sid):
 for typ in ['realtime','daily']:
  try:
   params={'station_id':sid,'begin_date':'2026-11-20','end_date':'2026-11-29','f':'json'}
   if typ=='realtime':params['include_archive']='Y'
   j=get(host+'/dvrtdb/'+typ+'-chart.asp?'+p.urlencode(params))
   rows=j.get('values',[])
   print(sid,typ,json.dumps({'meta':{k:v for k,v in j.items() if k!='values'},'count':len(rows),'first':rows[:3],'last':rows[-5:]})[:15000],flush=True)
  except Exception as e:print(sid,typ,str(e),flush=True)
 try:
  j=get(hs+'/api/data/datastreams?'+p.urlencode({'tag':'STATION_ID:'+str(sid)}))
  print(sid,'datastreams',json.dumps(j)[:25000],flush=True)
  streams=j if isinstance(j,list) else j.get('value',j.get('items',[]))
  for d in streams[:12]:
   did=d.get('id')
   if not did:continue
   try:
    base=hs+'/api/sensorthings/v1.1/'
    queries=[('quoted',base+"Datastreams('"+str(did)+"')/Observations?"+p.urlencode({'$top':3,'$orderby':'phenomenonTime desc'})),('filter',base+'Observations?'+p.urlencode({'$filter':"Datastream/id eq '"+str(did)+"'",'$top':3,'$orderby':'phenomenonTime desc'})),('navigation',base+'Observations?'+p.urlencode({'$filter':"Datastream/@iot.id eq '"+str(did)+"'",'$top':3,'$orderby':'phenomenonTime desc'}))]
    for label,q in queries:
     try:
      j=get(q); print(sid,label,did,json.dumps(j)[:3500],flush=True)
      if j.get('value'):break
     except Exception as e:print(sid,label,did,str(e),flush=True)
    for suffix in ['/csv','/observations']:
     try:
      url=hs+'/api/data/datastreams/'+str(did)+suffix+'?'+p.urlencode({'start_time':'2026-11-27T00:00:00Z','end_time':'2026-11-29T00:00:00Z'})
      with u.urlopen(u.Request(url,headers={'User-Agent':'CCES public water data research'}),timeout=12) as rr:print(sid,suffix,did,rr.status,rr.read(1200).decode(errors='replace'),flush=True)
     except Exception as e:print(sid,suffix,did,str(e),flush=True)
   except Exception as e:print(sid,'observations',did,str(e),flush=True)
 except Exception as e:print(sid,'datastreams',str(e),flush=True)
with cf.ThreadPoolExecutor(max_workers=2) as pool:list(pool.map(job,[9920,9921]))

# Verify the exact production 48-hour request for both hourly streams.
from datetime import datetime, timezone, timedelta
now=datetime.now(timezone.utc)
streams={
 '9921':{'height_ft':'01a04875-f62c-7712-9b23-ebe4c620b55a','discharge_cfs':'01a04875-ee71-7c5e-93c0-694701ec8661'},
 '9920':{'height_ft':'01a04876-0e89-7b27-b497-36fda4478fe2','discharge_cfs':'01a04876-0669-7bf1-81f0-4186c13bb87d'}}
for station,fields in streams.items():
 series={}
 for field,uid in fields.items():
  url=hs+"/api/sensorthings/v1.1/Datastreams('"+uid+"')/Observations?"+p.urlencode({'$top':51,'$orderby':'phenomenonTime desc'})
  payload=get(url)
  rows={x['phenomenonTime']:x['result'] for x in payload['value'] if now-timedelta(hours=48)<=datetime.fromisoformat(x['phenomenonTime'])<=now and isinstance(x['result'],(int,float))}
  assert rows, (station,field,'no observations')
  series[field]=rows
  print('48H',station,field,'count',len(rows),'first',min(rows),'last',max(rows),'latest',rows[max(rows)],'nextLink',bool(payload.get('@iot.nextLink')),flush=True)
 print('48H paired',station,len(set(series['height_ft']) & set(series['discharge_cfs'])),flush=True)

 print('CCES_STATE_48_JSON',json.dumps({'station':station,'series':series},separators=(',',':')),flush=True)
