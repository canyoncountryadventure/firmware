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
    q=hs+'/api/sensorthings/v1.1/Datastreams('+str(did)+')/Observations?'+p.urlencode({'$top':3,'$orderby':'phenomenonTime desc'})
    print(sid,'observations',did,json.dumps(get(q))[:10000],flush=True)
   except Exception as e:print(sid,'observations',did,str(e),flush=True)
 except Exception as e:print(sid,'datastreams',str(e),flush=True)
with cf.ThreadPoolExecutor(max_workers=2) as pool:list(pool.map(job,[9920,9921]))
