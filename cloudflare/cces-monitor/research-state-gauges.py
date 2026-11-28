"""Trace official public chart and data-download endpoints."""
import urllib.request as u,urllib.parse as p,concurrent.futures as cf,json,re
from html.parser import HTMLParser
host='https://waterrights.utah.gov'
def get(url):
 with u.urlopen(u.Request(url,headers={'User-Agent':'Mozilla/5.0 CCES Public Data Research','Accept':'*/*'}),timeout=15) as r:return r.read(5000000).decode('utf-8','replace')
def snippets(t,pattern,n=25,r=400):
 return [t[max(0,m.start()-r):m.end()+r] for m in list(re.finditer(pattern,t,re.I))[:n]]
class Parse(HTMLParser):
 def __init__(self):super().__init__();self.options=[];self.scripts=[];self.opt=None
 def handle_starttag(self,t,a):
  d=dict(a)
  if t=='option':self.opt=d;self.options.append(d)
  if t=='script' and d.get('src'):self.scripts.append(d['src'])
 def handle_data(self,t):
  if self.opt is not None:self.opt['label']=self.opt.get('label','')+t
 def handle_endtag(self,t):
  if t=='option':self.opt=None
def fetch(name,url):
 try:
  t=get(url);q=Parse();q.feed(t)
  print(name,'options',json.dumps(q.options),'scripts',json.dumps(q.scripts),flush=True)
  print(name,'details',json.dumps(snippets(t,r'https?://[^"''\s<>]*(?:hydroserver|sensorthings)|HS_querySites|HS_queryRealtimeData|fetch\s*\(|(?:url|dataURL|dataUrl)\s*[:=]|/api/|\.asp\?',35,500))[:24000],flush=True)
  for src in q.scripts:
   if re.search(r'hydro|chart|dvrt',src,re.I) and not re.search(r'jquery|highchart|chart\.js|bootstrap|arcgis',src,re.I):
    try:
     js=get(p.urljoin(url,src));print(name,'external',src,json.dumps(snippets(js,r'https?://[^"''\s<>]*(?:hydroserver|sensorthings)|HS_querySites|HS_queryRealtimeData|fetch\s*\(|(?:url|dataURL|dataUrl)\s*[:=]|/api/',40,600))[:20000],flush=True)
    except Exception as e:print('script error',str(e),flush=True)
  if name=='legacy':
   for op in q.options:
    val=op.get('value','');label=op.get('label','')
    if 'Comma Delimited' in label and val:
     for sid in [9920,9921]:
      try:
       h=get(host+'/cgi-bin/dvrtview.exe?'+p.urlencode({'STATION_ID':sid,'RECORD_YEAR':2026,'Modinfo':val,'Startup':'1'}))
       print('DOWNLOAD',sid,val,'first',h[:3500],'last',h[-3500:],flush=True)
      except Exception as e:print('download error',sid,val,str(e),flush=True)
 except Exception as e:print(name,str(e),flush=True)
jobs={'legacy':host+'/cgi-bin/dvrtview.exe?Modinfo=StationView&STATION_ID=9921&RECORD_YEAR=2026','realtime chart':host+'/dvrtdb/realtime-chart.asp?STATION_ID=9921','daily chart':host+'/dvrtdb/daily-chart.asp?STATION_ID=9921','system':host+'/distribution/WaterRecords.asp?system_name=CASTLE+CREEK','new app JS':host+'/dvrtDB/app/assets/index-BMf6tpoB.js'}
with cf.ThreadPoolExecutor(max_workers=5) as pool:list(pool.map(lambda v:fetch(*v),jobs.items()))
