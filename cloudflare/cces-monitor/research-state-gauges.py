"""Inspect documented public record viewer and API surfaces, read only."""
import urllib.request as u,urllib.parse as p,concurrent.futures as cf,json,re
from html.parser import HTMLParser
host='https://waterrights.utah.gov'
jobs={'distribution api':host+'/api/distribution-accounting/openapi.json','root api':host+'/api/openapi.json','dvrt app':host+'/dvrtDB/app/','system':host+'/distribution/WaterRecords.asp?system_name=CASTLE+CREEK'}
for sid in (9920,9921):
 jobs[f'legacy {sid}']=host+f'/cgi-bin/dvrtview.exe?Modinfo=StationView&STATION_ID={sid}&RECORD_YEAR=2026'
 jobs[f'legacy www {sid}']='https://www.waterrights.utah.gov'+f'/cgi-bin/dvrtview.exe?Modinfo=StationView&STATION_ID={sid}&RECORD_YEAR=2026'
 jobs[f'collection default {sid}']=host+f'/api/measurement/scrape/dvrt-collection-data?station_id={sid}'
class Extract(HTMLParser):
 def __init__(self):
  super().__init__();self.tags=[];self.lines=[];self.scripts=[];self.inscript=False
 def handle_starttag(self,tag,attrs):
  a=dict(attrs)
  if tag in ['a','form','input','select','script','iframe','button','link']:self.tags.append((tag,a))
  if tag=='script':self.inscript=True
 def handle_endtag(self,tag):
  if tag=='script':self.inscript=False
 def handle_data(self,data):
  if self.inscript:self.scripts.append(data.strip()[:10000])
  elif data.strip():self.lines.append(data.strip())
def fetch(item):
 k,v=item
 try:
  with u.urlopen(u.Request(v,headers={'User-Agent':'Mozilla/5.0 CCES Public Data Research','Accept':'application/json,text/html'}),timeout=20) as r:
   t=r.read(2000000).decode('utf-8','replace')
   try:
    a=json.loads(t)
    if 'paths' in a:
     a={path:{m:{'summary':z.get('summary'),'parameters':z.get('parameters'),'requestBody':z.get('requestBody')} for m,z in ops.items() if isinstance(z,dict)} for path,ops in a['paths'].items()}
    result=json.dumps(a,ensure_ascii=True)
   except ValueError:
    x=Extract();x.feed(t);result=json.dumps({'tags':x.tags,'text':x.lines[:180],'scripts':x.scripts[:12]},ensure_ascii=True)
   return k,'HTTP '+str(r.status)+' '+r.geturl()+' '+result[:36000]
 except Exception as e:return k,str(e)
with cf.ThreadPoolExecutor(max_workers=6) as pool:
 for k,r in pool.map(fetch,jobs.items()):print(k,':',r,flush=True)
