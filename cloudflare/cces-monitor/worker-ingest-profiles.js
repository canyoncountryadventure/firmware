const dashboard = `<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>CCES Monitor</title>
<style>
:root{font-family:Inter,ui-sans-serif,system-ui,Arial,sans-serif;color:#eaf2f1;background:#071519;--panel:#102329;--line:#274047;--muted:#92aaa9;--aqua:#6ee1c7;--red:#ff786e;--amber:#f3c57c}*{box-sizing:border-box}body{margin:0}button,input,select{font:inherit}button{cursor:pointer}.shell{max-width:1320px;margin:auto;padding:24px 30px 80px}.top{display:flex;align-items:center;justify-content:space-between;gap:20px;padding:15px 0 38px}.brand{font-weight:800;letter-spacing:.11em;font-size:15px}.brand b{color:var(--aqua)}.top small{color:var(--muted)}.eyebrow{color:var(--aqua);text-transform:uppercase;letter-spacing:.14em;font-size:11px;font-weight:800}h1{font-size:clamp(32px,4vw,56px);line-height:1.04;margin:12px 0 12px;letter-spacing:-.05em}h2{font-size:20px;margin:0}p{color:var(--muted);line-height:1.6}.hero{display:flex;align-items:end;justify-content:space-between;gap:20px;margin-bottom:28px}.hero p{margin:0}.refresh{background:var(--aqua);border:0;color:#06211c;padding:12px 16px;border-radius:9px;font-weight:800}.stats{display:grid;grid-template-columns:repeat(4,1fr);gap:14px;margin:28px 0 38px}.stat,.card,.admin-panel,.history{background:var(--panel);border:1px solid var(--line);border-radius:14px}.stat{padding:20px}.stat span{color:var(--muted);font-size:12px}.stat strong{display:block;font-size:32px;margin-top:8px;letter-spacing:-.04em}.sectionhead{display:flex;justify-content:space-between;align-items:center;margin:0 0 16px}.sectionhead span{color:var(--muted);font-size:12px}.grid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:16px}.card{padding:19px;transition:border-color .2s}.card:hover{border-color:#5a8984}.card h3{margin:15px 0 6px;font-size:20px}.card small{color:var(--muted)}.cardtop{display:flex;justify-content:space-between;align-items:center}.pill{display:inline-flex;align-items:center;border-radius:30px;padding:6px 10px;font-size:11px;font-weight:800;text-transform:uppercase;letter-spacing:.05em;background:#163a33;color:var(--aqua)}.pill.bad{background:#482824;color:var(--red)}.pill.warn{background:#433621;color:var(--amber)}.metrics{display:flex;gap:22px;border-top:1px solid var(--line);margin-top:20px;padding-top:17px}.metrics div{flex:1}.metrics span{display:block;color:var(--muted);font-size:11px;margin-bottom:6px}.metrics b{font-size:14px}.link{color:var(--aqua);background:none;border:0;padding:0;font-weight:700}.notice{padding:13px 16px;margin:18px 0;border:1px solid #806738;border-radius:10px;color:var(--amber);background:#30291c}.empty{border:1px dashed var(--line);border-radius:14px;padding:42px;text-align:center;color:var(--muted)}.admin-panel{margin-top:40px;padding:24px}.admin-panel p{margin:8px 0 22px}.admin-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:20px}.formbox{padding:16px;border:1px solid var(--line);border-radius:11px}.formbox h3{margin:0 0 15px}.fields{display:grid;grid-template-columns:repeat(2,1fr);gap:10px}.fields label{display:block;color:var(--muted);font-size:12px}.fields input,.fields select{display:block;margin-top:6px;width:100%;background:#091a1e;color:#eaf2f1;border:1px solid #3c5559;border-radius:7px;padding:10px}.formbox button[type=submit]{margin-top:16px;border:0;border-radius:7px;background:var(--aqua);color:#06211c;font-weight:800;padding:9px 15px}.key{word-break:break-all;background:#071519;border:1px solid var(--aqua);padding:14px;border-radius:8px;margin-top:16px}.history{margin-top:22px;padding:22px;display:none}.history.show{display:block}.history table{border-collapse:collapse;width:100%;margin-top:15px;font-size:13px}td,th{text-align:left;padding:10px;border-bottom:1px solid var(--line)}th{color:var(--muted)}.footer{color:var(--muted);font-size:12px;margin-top:35px}#message{color:var(--aqua);min-height:22px}@media(max-width:950px){.grid{grid-template-columns:repeat(2,1fr)}.stats{grid-template-columns:repeat(2,1fr)}}@media(max-width:650px){.shell{padding:18px 16px 60px}.top{padding-bottom:25px}.hero{display:block}.hero button{margin-top:18px}.grid,.admin-grid{grid-template-columns:1fr}.stats{gap:8px}.stat{padding:14px}.stat strong{font-size:26px}.fields{grid-template-columns:1fr}.history{overflow-x:auto}}
</style><style>
.nav{display:flex;gap:8px;border-bottom:1px solid var(--line);margin:-14px 0 45px;padding-bottom:13px}.nav button{border:0;border-radius:8px;background:transparent;color:var(--muted);font-weight:700;padding:10px 14px}.nav button[aria-current=page]{background:#17342f;color:var(--aqua)}[hidden]{display:none!important}.hub-intro{max-width:760px;margin:8px 0 30px}.hub-intro p{font-size:17px}.project-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:18px}.project{background:var(--panel);border:1px solid var(--line);border-radius:16px;padding:26px;min-height:235px;display:flex;flex-direction:column;align-items:flex-start;text-align:left;color:inherit}.project.action:hover{border-color:var(--aqua)}.project h2{font-size:26px;margin:25px 0 7px}.project p{margin:0}.project .project-foot{margin-top:auto;padding-top:24px;font-size:13px;color:var(--aqua);font-weight:800}.project .project-foot.muted{color:var(--muted)}.hub-note{margin-top:24px;color:var(--muted);font-size:13px}.back{background:none;border:0;color:var(--aqua);padding:0;margin-bottom:18px;font-weight:800}.lift-intro{max-width:720px;margin-bottom:26px}.admin-panel details{border-top:1px solid var(--line);padding-top:18px}.admin-panel summary{cursor:pointer;font-weight:800;color:var(--aqua)}.admin-panel details[open] summary{margin-bottom:18px}.tools{display:flex;gap:12px;margin-top:15px}.tools button,.access-row button{background:none;border:0;color:var(--aqua);padding:0;font-weight:700}.access-row{display:flex;justify-content:space-between;gap:15px;border-top:1px solid var(--line);padding:12px 0}.access-row small{display:block;color:var(--muted)}#access-list{margin-top:20px}.key{white-space:pre-wrap}
.filters{display:flex;gap:8px;align-items:center}.filters input,.filters select,.range select{background:#0a1d21;border:1px solid var(--line);color:inherit;padding:9px 11px;border-radius:9px}.filters input{width:170px}.sr-only{position:absolute;width:1px;height:1px;padding:0;margin:-1px;overflow:hidden;clip:rect(0,0,0,0);white-space:nowrap;border:0}.metrics.three{gap:12px}.metrics.three b{font-size:13px}.history{display:none}.history.show{display:block}.history-head{display:flex;align-items:center;justify-content:space-between;gap:15px;flex-wrap:wrap}.history-actions{display:flex;align-items:center;gap:12px;flex-wrap:wrap}.history-actions button{border:1px solid var(--line);background:#17342f;color:var(--aqua);border-radius:8px;padding:8px 12px;font-weight:700}.history-actions .link{border:0;background:none}.trend-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:14px;margin-top:20px}.trend{border:1px solid var(--line);background:#0b1e23;border-radius:12px;padding:16px;min-width:0}.trend h3{margin:0 0 4px;font-size:16px}.trend small,.chart-foot{color:var(--muted);font-size:12px}.trend svg{display:block;width:100%;height:165px;margin-top:12px}.chart-foot{display:flex;justify-content:space-between;gap:10px}.reading-summary{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin-top:18px}.reading-summary div{background:#0b1e23;border:1px solid var(--line);border-radius:10px;padding:13px}.reading-summary small{color:var(--muted);display:block}.reading-summary strong{display:block;font-size:19px;margin-top:6px}.event-list{margin:17px 0 0;padding:0;list-style:none}.event-list li{padding:10px 0;border-bottom:1px solid var(--line);font-size:13px;color:var(--muted)}.event-list b{color:var(--amber)}.readings-table{overflow:auto;max-height:400px;margin-top:15px}.readings-table table{margin-top:0;min-width:620px}.readings-table caption{text-align:left;color:var(--muted);margin:12px 0}.readings-table th{position:sticky;top:0;background:#102329}.trend-empty{display:grid;place-items:center;height:165px;color:var(--muted);font-size:13px}
@media(max-width:650px){.nav{margin:0 0 30px}.project-grid{grid-template-columns:1fr}.project{min-height:200px}.filters{width:100%;flex-wrap:wrap}.filters input{flex:1;min-width:130px}.sectionhead{flex-wrap:wrap;gap:10px}.trend-grid{grid-template-columns:1fr}.reading-summary{grid-template-columns:1fr 1fr}}
.diagnostic-toolbar{display:flex;align-items:end;gap:12px;flex-wrap:wrap;margin:26px 0}.diagnostic-toolbar label{color:var(--muted);font-size:12px;font-weight:700}.diagnostic-toolbar select{display:block;margin-top:6px;min-width:170px;background:#0a1d21;border:1px solid var(--line);color:var(--aqua);padding:11px;border-radius:9px}.diagnostic-toolbar button{border:0;background:var(--aqua);color:#06211c;border-radius:9px;padding:11px 15px;font-weight:800}.diagnostic-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:16px;margin:20px 0}.diagnostic-card,.diagnostic-guide,.answer-card{background:var(--panel);border:1px solid var(--line);border-radius:13px;padding:20px}.diagnostic-card h3{font-size:20px;margin:3px 0 16px}.diagnostic-card dl{display:grid;grid-template-columns:1fr auto;gap:10px;margin:0}.diagnostic-card dt{color:var(--muted)}.diagnostic-card dd{margin:0;text-align:right;font-weight:800}.diagnostic-guide{margin:25px 0}.diagnostic-guide ol{padding-left:22px;color:var(--muted);line-height:1.7}.diagnostic-guide li{margin:8px 0}.diagnostic-guide b{color:#eaf2f1}.diagnostic-guide p{margin-bottom:0}.answer-card{margin-top:16px}.answer-card h2{margin-bottom:15px}.answer-row{padding:12px 0;border-top:1px solid var(--line)}.answer-row b{display:block}.answer-row span{display:block;color:var(--muted);margin-top:4px;line-height:1.5}.diagnostic-caveat{color:var(--muted);font-size:13px;margin-top:14px}@media(max-width:650px){.diagnostic-grid{grid-template-columns:1fr}.diagnostic-toolbar label,.diagnostic-toolbar select{width:100%}}
</style></head><body><main class="shell"><header class="top"><div class="brand">CANYON COUNTRY <b>·</b> ECOLOGICAL SERVICES</div><small id="signedin">Loading account…</small></header>
<nav class="nav" aria-label="Projects"><button type="button" data-view="home" aria-current="page">Overview</button><button type="button" data-view="lift">Lift stations</button><button type="button" data-view="pumps">Pump diagnostics</button></nav>
<section id="home-view"><div class="eyebrow">CCES monitoring</div><div class="hub-intro"><h1>Your projects<span style="color:var(--aqua)">.</span></h1><p>One place for your monitoring systems. Open a project to see its stations and data.</p></div>
<div class="project-grid"><button type="button" class="project action" data-view="lift"><span class="pill">Setup underway · no stations connected</span><h2>Lift stations</h2><p>Alarm contacts, station heartbeat, recent readings and client access.</p><span class="project-foot">Open lift stations →</span></button>
<article class="project"><span class="pill warn">Not connected yet</span><h2>SE Utah mesh</h2><p>Your existing mesh dashboard is still hosted separately. We will bring it here after the lift-station system.</p><span class="project-foot muted">Next project</span></article></div>
<p class="hub-note">The CCES account can manage every project. Clients will see only the systems you give them access to.</p></section>
<section id="lift-view" hidden><button type="button" class="back" data-view="home">← All projects</button>
<section class="hero"><div><div class="eyebrow">Lift station monitoring</div><h1>Station overview<span style="color:var(--aqua)">.</span></h1><p class="lift-intro">A station appears here after it is set up. Its status becomes live when the gateway sends the first report.</p></div><button class="refresh" id="refresh">Refresh status</button></section>
<div id="banner"></div><section class="stats"><div class="stat"><span>Stations</span><strong id="total">—</strong></div><div class="stat"><span>Normal</span><strong id="normal">—</strong></div><div class="stat"><span>Active alarms</span><strong id="alarms" style="color:var(--red)">—</strong></div><div class="stat"><span>Offline</span><strong id="offline" style="color:var(--amber)">—</strong></div></section>
<section><div class="sectionhead"><div><h2>Sites & stations</h2><span id="updated"></span></div><div class="filters"><label><span class="sr-only">Search stations</span><input id="station-search" type="search" placeholder="Search stations" aria-label="Search stations"></label><select id="site-filter" aria-label="Filter by site"><option value="">All sites</option></select></div></div><div class="grid" id="stations"></div></section>
<section id="history" class="history" aria-live="polite"><div class="history-head"><div><div class="eyebrow">Station details</div><h2 id="history-title">Recent readings</h2></div><div class="history-actions"><label class="range">Period <select id="history-range"><option value="24">24 hours</option><option value="168">7 days</option><option value="720">30 days</option></select></label><button type="button" id="export-readings">Download CSV</button><button type="button" class="link" id="close-history">Close</button></div></div><div id="history-content"></div></section>
<section class="admin-panel" id="admin" hidden><div class="sectionhead"><h2>Station setup</h2><span>Administrator</span></div><p>When you are ready to connect a lift station, create its owner, facility and station in that order. You can give the client access later.</p><details><summary>Open setup forms</summary><div class="admin-grid">
<form class="formbox" data-route="clients"><h3>1 · New client</h3><div class="fields"><label>Client name<input name="name" required maxlength="120"></label><label>Alert recipient email<input name="alert_email" type="email" required></label></div><button type="submit">Create client</button></form>
<form class="formbox" data-route="sites"><h3>2 · New site</h3><div class="fields"><label>Client<select name="client_id" data-clients required></select></label><label>Site name<input name="name" required maxlength="120"></label><label>Details<input name="description" maxlength="240"></label></div><button type="submit">Create site</button></form>
<form class="formbox" data-route="stations"><h3>3 · New station</h3><div class="fields"><label>Site<select name="site_id" data-sites required></select></label><label>Station name<input name="name" required maxlength="120"></label><label>Report interval, minutes<input name="report_interval_minutes" type="number" min="1" max="60" value="5"></label><label>Offline after, minutes<input name="offline_after_minutes" type="number" min="10" max="240" value="15"></label></div><button type="submit">Create station</button></form>
<form class="formbox" data-route="users"><h3>4 · Client contact</h3><p>Save their name and email here. Add the same email to the Cloudflare Access policy separately before they can sign in.</p><div class="fields"><label>Client<select name="client_id" data-clients required></select></label><label>Person's name<input name="name" required maxlength="120"></label><label>Email<input name="email" type="email" required></label></div><button type="submit">Save client contact</button></form></div><div id="access-list"></div><div id="key"></div><div id="message" role="status"></div></details></section>
<div class="footer">Data reflects reports received by the gateway. Loss of radio, power or internet can delay alarms. Keep the facility's local alarm and operating procedures in place.</div></section>
<section id="pumps-view" hidden><div class="eyebrow">Lift station diagnostics</div><h1>Which pump is failing<span style="color:var(--aqua)">?</span></h1><p class="lift-intro">Compare the two motors using run feedback, accumulated runtime, starts, faults and measured phase currents. The existing alarm contact does not identify which motor ran or why it stopped.</p><div class="diagnostic-toolbar"><label>Station <select id="pump-station" aria-label="Station for pump diagnostics"></select></label><label>Period <select id="pump-range"><option value="24">24 hours</option><option value="168" selected>7 days</option><option value="720">30 days</option></select></label><button type="button" id="pump-refresh">Refresh diagnostics</button></div><div id="pump-results" aria-live="polite"></div><section class="diagnostic-guide"><h2>Signals needed to solve this</h2><ol><li><b>Run feedback for each pump</b> from its contactor auxiliary or controller output: proves whether Pump 2 is commanded and actually energized.</li><li><b>Persistent runtime and start counters for each pump</b> from the controller or gateway: compares duty accurately even when a cycle is shorter than the reporting interval.</li><li><b>Individual fault or overload contacts</b>: ties a trip to the motor instead of the shared high-level alarm.</li><li><b>Phase A/B/C current under load</b> for each three-phase motor, if applicable: shows an imbalance or loss of current. Voltage, overload history and onsite electrical testing are still needed to determine a cause.</li></ol><p>Do not infer motor runtime from five-minute status snapshots. A pump can start and stop between reports.</p></section></section></main>
<script>
let state={clients:[],sites:[],stations:[],alerts:[]},me=null,assigned=[],selectedStation=null,readingCache=[];
const $=s=>document.querySelector(s), el=(tag,cls,text)=>{const n=document.createElement(tag);if(cls)n.className=cls;if(text!=null)n.textContent=text;return n};
const stamp=t=>t?new Date(t).toLocaleString(): 'Never';
const minutes=t=>t?Math.floor((Date.now()-Date.parse(t))/60000):Infinity;
async function request(path,options={}){const r=await fetch(path,{credentials:'same-origin',...options});const v=await r.json();if(!r.ok)throw Error(v.error||'Request failed');return v}
function selectOptions(selector,values,label){document.querySelectorAll(selector).forEach(s=>{const previous=s.value;s.replaceChildren(el('option','',label));for(const item of values){const o=el('option','',item.name);o.value=item.id;s.append(o)}if(values.some(x=>x.id===previous))s.value=previous})}
function draw(){let alarm=0,offline=0,normal=0,shown=0;const wrap=$('#stations'),siteFilter=$('#site-filter').value,q=$('#station-search').value.trim().toLowerCase();wrap.replaceChildren();for(const station of state.stations){const site=state.sites.find(x=>x.id===station.site_id),client=state.clients.find(x=>x.id===station.client_id);const age=minutes(station.last_seen_at);const down=!!station.commissioned&&age>=station.offline_after_minutes;const active=state.alerts.some(x=>x.station_id===station.id&&x.kind==='alarm');let status=!station.commissioned?'Awaiting first report':down?'Offline':active?'Alarm active':'Normal';if(down)offline++;else if(active)alarm++;else if(station.commissioned)normal++;if((siteFilter&&station.site_id!==siteFilter)||(q&&!(station.name+' '+(site?.name||'')+' '+(client?.name||'')).toLowerCase().includes(q)))continue;shown++;
const card=el('article','card'),top=el('div','cardtop');top.append(el('span','eyebrow',client?.name||'Client'),el('span','pill'+(down?' warn':active?' bad':''),status));card.append(top,el('h3','',station.name),el('small','',site?.name||'Site'));
const metrics=el('div','metrics three');for(const [title,value] of [['Last report',stamp(station.last_seen_at)],['Level',station.latest_level??'—'],['Battery',station.latest_battery??'—']]){const block=el('div');block.append(el('span','',title),el('b','',String(value)));metrics.append(block)}card.append(metrics);const tools=el('div','tools'),more=el('button','link','Explore data →');more.onclick=()=>showReadings(station);tools.append(more);if(me?.role==='admin'){const reveal=el('button','','Reveal token'),rotate=el('button','','Replace token');reveal.onclick=()=>stationToken(station,'reveal');rotate.onclick=()=>stationToken(station,'rotate');tools.append(reveal,rotate)}card.append(tools);wrap.append(card)}
if(!shown)wrap.append(el('div','empty',state.stations.length?'No stations match these filters.':'No stations yet. Add a client, site and station below.'));
$('#total').textContent=state.stations.length;$('#normal').textContent=normal;$('#alarms').textContent=alarm;$('#offline').textContent=offline;$('#updated').textContent='Updated '+new Date().toLocaleTimeString();
const banner=$('#banner');banner.replaceChildren();if(alarm||offline)banner.append(el('div','notice',alarm+' active alarm(s), '+offline+' station(s) offline. Confirm conditions onsite.'));
selectOptions('[data-clients]',state.clients,'Select a client');selectOptions('[data-sites]',state.sites.map(x=>({...x,name:(state.clients.find(c=>c.id===x.client_id)?.name||'Client')+' · '+x.name})),'Select a site');selectOptions('#site-filter',state.sites,'All sites')}
function showView(view){if(view==='home'&&me?.role!=='admin')view='lift';if(!['home','lift','pumps'].includes(view))view='lift';$('#home-view').hidden=view!=='home';$('#lift-view').hidden=view!=='lift';$('#pumps-view').hidden=view!=='pumps';document.querySelectorAll('.nav [data-view]').forEach(b=>{if(b.dataset.view===view)b.setAttribute('aria-current','page');else b.removeAttribute('aria-current')});if(location.hash!=='#'+view)history.replaceState(null,'','#'+view);if(view==='pumps'&&me&&state.stations.length)loadPumpDiagnostics()}
document.querySelectorAll('[data-view]').forEach(b=>b.addEventListener('click',()=>showView(b.dataset.view)));
addEventListener('hashchange',()=>showView(location.hash.slice(1)));
function showToken(label,token){const box=$('#key');box.closest('details').open=true;box.replaceChildren(el('strong','',label),el('div','key',token),el('p','','Keep this token in your gateway configuration. Anyone with it can submit readings.'));box.scrollIntoView({behavior:'smooth'})}
async function stationToken(station,action){if(action==='rotate'&&!confirm('Replace the token for '+station.name+'? The old gateway token will stop working immediately.'))return;try{const result=await request('/api/stations/'+station.id+'/'+action,{method:'POST',headers:{'content-type':'application/json'},body:'{}'});showToken(station.name+' · Station '+station.id+' · gateway token',result.token)}catch(e){$('#admin details').open=true;$('#message').textContent=e.message;$('#admin').scrollIntoView({behavior:'smooth'})}}
function drawAccess(){const box=$('#access-list');box.replaceChildren(el('h3','','Client contacts'),el('p','','Cloudflare sign-in permission is managed separately.'));if(!assigned.length){box.append(el('p','','No client contacts saved.'));return}for(const person of assigned){const row=el('div','access-row'),name=el('div');name.append(el('strong','',person.display_name||person.email),el('small','',person.email+' · '+(state.clients.find(c=>c.id===person.client_id)?.name||'Client')));const remove=el('button','','Remove contact');remove.onclick=async()=>{if(!confirm('Remove '+person.email+' from this client? Also remove their email from Cloudflare Access manually if they should no longer reach the login page.'))return;try{await request('/api/users',{method:'DELETE',headers:{'content-type':'application/json'},body:JSON.stringify({email:person.email,client_id:person.client_id})});$('#message').textContent='Contact removed from the monitor. Check Cloudflare Access separately.';await load()}catch(e){$('#message').textContent=e.message}};row.append(name,remove);box.append(row)}}
async function load(){try{if(!me){me=await request('/api/me');$('#signedin').textContent=me.email+' · '+(me.role==='admin'?'Administrator':'Client');$('#admin').hidden=me.role!=='admin';document.querySelectorAll('[data-view="home"]').forEach(b=>b.hidden=me.role!=='admin');showView(location.hash.slice(1)||'home')}state=await request('/api/overview');if(me.role==='admin'){assigned=(await request('/api/users')).users;drawAccess()}draw();selectOptions('#pump-station',state.stations.map(s=>({...s,name:(state.sites.find(site=>site.id===s.site_id)?.name||'Site')+' · '+s.name})),'Select station');if(!$('#pump-station').value&&state.stations.length)$('#pump-station').value=state.stations[0].id;if(!$('#pumps-view').hidden)loadPumpDiagnostics()}catch(e){showView('lift');$('#banner').replaceChildren(el('div','notice',e.message))}}
const svgEl=(tag,attrs={})=>{const n=document.createElementNS('http://www.w3.org/2000/svg',tag);for(const [key,value] of Object.entries(attrs))n.setAttribute(key,String(value));return n};
function sampledPoints(points){if(points.length<=450)return points;const size=Math.ceil(points.length/180),selected=[];for(let i=0;i<points.length;i+=size){const group=points.slice(i,i+size),low=group.reduce((a,b)=>a.value<b.value?a:b),high=group.reduce((a,b)=>a.value>b.value?a:b);selected.push(...[group[0],low,high,group[group.length-1]].filter((v,j,a)=>a.indexOf(v)===j).sort((a,b)=>a.time-b.time))}return selected}
function trendChart(readings,field,title,color,station,hours){const panel=el('div','trend'),head=el('h3','',title);panel.append(head,el('small','','Reported values · units not specified'));const valid=readings.map(r=>({time:Date.parse(r.received_at),value:Number(r[field])})).filter((p,i)=>readings[i][field]!=null&&Number.isFinite(p.time)&&Number.isFinite(p.value));if(!valid.length){panel.append(el('div','trend-empty','No '+title.toLowerCase()+' readings in this period'));return panel}const min=Math.min(...valid.map(p=>p.value)),max=Math.max(...valid.map(p=>p.value)),spread=max-min||1,now=Date.now(),start=now-hours*3600000,svg=svgEl('svg',{viewBox:'0 0 600 165',role:'img','aria-label':title+' history from '+stamp(readings[0]?.received_at)+' to '+stamp(readings.at(-1)?.received_at)});for(const y of [16,82,148])svg.append(svgEl('line',{x1:0,y1:y,x2:600,y2:y,stroke:'#28444a','stroke-dasharray':'3 5'}));const points=sampledPoints(valid),gapMs=Math.max(station.report_interval_minutes*3,20)*60000;let part=[],last=null;function flush(){if(part.length){svg.append(svgEl('polyline',{points:part.join(' '),fill:'none',stroke:color,'stroke-width':2.5,'stroke-linecap':'round','stroke-linejoin':'round'}));part=[]}}for(const p of points){if(last&&p.time-last.time>gapMs)flush();const x=Math.max(0,Math.min(600,(p.time-start)/(hours*3600000)*600)),y=148-(p.value-min)/spread*132;part.push(x.toFixed(1)+','+y.toFixed(1));last=p}flush();panel.append(svg);const foot=el('div','chart-foot');foot.append(el('span','','Min '+min.toFixed(2)),el('span','','Max '+max.toFixed(2)));panel.append(foot);const times=el('div','chart-foot');times.append(el('span','',stamp(new Date(start).toISOString())),el('span','',stamp(new Date(now).toISOString())));panel.append(times);return panel}
function renderReadings(station,readings,hours,truncated){const content=$('#history-content');content.replaceChildren();const summary=el('div','reading-summary'),alarmCount=readings.filter(r=>r.alarm).length,gaps=[];for(let i=1;i<readings.length;i++){const interval=(Date.parse(readings[i].received_at)-Date.parse(readings[i-1].received_at))/60000;if(interval>Math.max(3*station.report_interval_minutes,20))gaps.push({at:readings[i].received_at,minutes:Math.round(interval)})}for(const [label,value] of [['Reports received',readings.length.toLocaleString()],['Alarm reports',alarmCount.toLocaleString()],['Reporting gaps',gaps.length.toLocaleString()]]){const card=el('div');card.append(el('small','',label),el('strong','',value));summary.append(card)}content.append(summary);if(truncated)content.append(el('div','notice','This period has more than 12,000 reports. Showing the latest 12,000; CSV has the same limit.'));if(!readings.length){content.append(el('div','empty','No reports received during this period. Check the station status and try a longer range.'));return}const charts=el('div','trend-grid');charts.append(trendChart(readings,'level','Level','#6ee1c7',station,hours),trendChart(readings,'battery','Battery','#f3c57c',station,hours));content.append(charts);const events=el('div');events.append(el('h3','','Notable reports'));const list=el('ul','event-list'),items=[],gapByTime=new Map(gaps.map(g=>[g.at,g]));for(let i=0;i<readings.length;i++){const r=readings[i];if(r.alarm&&(!i||!readings[i-1].alarm))items.push({at:r.received_at,label:'Alarm reported'});const gap=gapByTime.get(r.received_at);if(gap)items.push({at:r.received_at,label:'Report gap of '+gap.minutes+' minutes'})}items.sort((a,b)=>Date.parse(b.at)-Date.parse(a.at));for(const item of items.slice(0,8)){const li=el('li');li.append(el('b','',item.label+' · '),document.createTextNode(stamp(item.at)));list.append(li)}if(!items.length)list.append(el('li','','No alarm transitions or large report gaps in these received readings.'));events.append(list);content.append(events);const details=document.createElement('details');details.append(el('summary','','Recent raw reports (latest 250)'));details.append(el('p','','Download CSV for all '+readings.length.toLocaleString()+' reports in this selection.'));const wrap=el('div','readings-table'),table=el('table'),head=el('tr');for(const title of ['Received','Observed','Alarm','Level','Battery','Notes'])head.append(el('th','',title));table.append(head);for(const r of readings.slice(-250).reverse()){const row=el('tr');for(const value of [stamp(r.received_at),stamp(r.observed_at),r.alarm?'Active':'Clear',r.level??'—',r.battery??'—',r.note||'—'])row.append(el('td','',String(value)));table.append(row)}wrap.append(table);details.append(wrap);content.append(details)}
async function showReadings(station,scroll=true){selectedStation=station;readingCache=[];$('#export-readings').disabled=true;const box=$('#history'),content=$('#history-content'),hours=Number($('#history-range').value);$('#history-title').textContent=station.name+' · '+(state.sites.find(s=>s.id===station.site_id)?.name||'Site');box.classList.add('show');content.replaceChildren(el('p','','Loading reports…'));try{const data=await request('/api/readings?station='+encodeURIComponent(station.id)+'&hours='+hours);if(selectedStation?.id!==station.id||Number($('#history-range').value)!==hours)return;readingCache=data.readings;$('#export-readings').disabled=false;renderReadings(station,data.readings,hours,data.truncated)}catch(e){content.textContent=e.message}if(scroll)box.scrollIntoView({behavior:'smooth',block:'start'})}
function downloadReadings(){if(!selectedStation)return;const lines=[['received_at','observed_at','alarm','level','battery','note'],...readingCache.map(r=>[r.received_at,r.observed_at||'',r.alarm?'1':'0',r.level??'',r.battery??'',['=','+','@'].includes((r.note||'')[0])||[9,13].includes((r.note||'').charCodeAt(0))?"'"+r.note:r.note||''])],csv=lines.map(row=>row.map(value=>'"'+String(value).replaceAll('"','""')+'"').join(',')).join(String.fromCharCode(13,10)),blob=new Blob([csv],{type:'text/csv;charset=utf-8'}),url=URL.createObjectURL(blob),link=document.createElement('a');link.href=url;link.download='cces-'+selectedStation.name.toLowerCase().replace(/[^a-z0-9]+/g,'-')+'-'+$('#history-range').value+'h.csv';document.body.append(link);link.click();link.remove();setTimeout(()=>URL.revokeObjectURL(url),1000)}
function answer(box,question,value){const row=el('div','answer-row');row.append(el('b','',question),el('span','',value));box.append(row)}
function phaseText(pump){const values=pump.latest?.phase_amps;if(!values)return 'Not measured';const text=values.map((n,i)=>'ABC'[i]+': '+n.toFixed(1)+' A').join(' · '),mean=values.reduce((a,b)=>a+b,0)/3;return text+(mean>0&&pump.latest.running===true?' · spread '+((Math.max(...values)-Math.min(...values))/mean*100).toFixed(0)+'% of mean':' · not confirmed under load')}
function renderPumpDiagnostics(data,station){
  const box=$('#pump-results');box.replaceChildren();
  if(!data.sample_count){box.append(el('div','notice','Pump run, fault and phase signals are not connected yet. The shared alarm cannot reveal which motor ran or failed.'));return}
  const p1=data.pumps['1'],p2=data.pumps['2'];
  box.append(el('p','diagnostic-caveat',data.sample_count.toLocaleString()+' pump telemetry reports · '+stamp(data.first_at)+' to '+stamp(data.last_at)+(data.truncated?' · latest 12,000 reports only':'')));
  const grid=el('div','diagnostic-grid');
  for(const [name,pump] of [['Pump 1',p1],['Pump 2',p2]]){
    const card=el('article','diagnostic-card');card.append(el('div','eyebrow','Motor evidence'),el('h3','',name));
    const dl=el('dl'),fresh=pump.latest_at&&minutes(pump.latest_at)<station.offline_after_minutes;
    for(const [label,value] of [
      ['Run feedback',pump.latest?.running==null?'Not measured':!fresh?'Stale · last '+stamp(pump.latest_at):pump.latest.running?'Running':'Stopped'],
      ['Runtime counter increase',pump.runtime_intervals?(pump.runtime_seconds/3600).toFixed(2)+' hours':'Not measured'],
      ['Start counter increase',pump.starts_intervals?String(pump.starts_count):'Not measured'],
      ['Observed running reports',String(pump.running_samples)],
      ['Fault reports',pump.latest?.fault==null&&pump.fault_samples===0?'Not measured':String(pump.fault_samples)],
      ['Phase currents',phaseText(pump)]
    ])dl.append(el('dt','',label),el('dd','',value));
    card.append(dl);grid.append(card)
  }
  box.append(grid);
  const answers=el('section','answer-card');answers.append(el('h2','','What the data says'));
  answer(answers,'Does Pump 2 come on?',p2.running_samples>0||p2.starts_count>0?'Yes. Run feedback or the start counter recorded Pump 2 activity in this period.':p2.starts_intervals?'No Pump 2 starts were counted in the available counter interval. This does not prove it never runs.':'Unknown. Connect Pump 2 run feedback and a start counter.');
  answer(answers,'Is one pump running longer?',p1.runtime_intervals&&p2.runtime_intervals?'Recorded runtime increases: Pump 1 '+(p1.runtime_seconds/3600).toFixed(2)+' h; Pump 2 '+(p2.runtime_seconds/3600).toFixed(2)+' h. Verify that both counters cover the same interval before treating this as a duty comparison.':'Unknown. Five-minute run snapshots miss short cycles; persistent runtime counters are needed for both pumps.');
  answer(answers,'Are both pumps running together?',data.both_running_samples?'Yes, in '+data.both_running_samples+' report(s).':'No simultaneous running was observed. Short overlaps between reports can be missed.');
  answer(answers,'Which pump reports a fault?',p1.fault_samples||p2.fault_samples?'Pump 1: '+p1.fault_samples+' fault reports; Pump 2: '+p2.fault_samples+' fault reports. Check the panel fault history for the actual trip cause.':'No fault reported by the supplied contacts. If fault inputs are unwired, this result is inconclusive.');
  answer(answers,'Are the electrical phases balanced?',p1.latest?.phase_amps||p2.latest?.phase_amps?'Latest phase currents appear on the pump cards. Compare under-load readings and investigate any recurring spread with onsite voltage and overload measurements.':'Unknown. Phase A/B/C current has not been supplied.');
  box.append(answers);
  const timeline=el('section','answer-card');timeline.append(el('h2','','Observed motor transitions'));
  if(!data.events.length)timeline.append(el('p','','No run or fault transitions were captured. A motor can cycle between reports.'));
  else{const list=el('ul','event-list');for(const event of data.events.slice(0,20)){const item=el('li');item.append(el('b','','Pump '+event.pump+' · '+event.kind+' · '),document.createTextNode(stamp(event.at)+(event.phase_amps?' · A/B/C '+event.phase_amps.map(n=>n.toFixed(1)).join('/')+' A':'')));list.append(item)}timeline.append(list)}
  box.append(timeline);
  if(p1.counter_resets||p2.counter_resets)box.append(el('div','notice','One or more counters decreased. A controller reset, rollover or counter replacement may make runtime/start totals incomplete.'));
  box.append(el('p','diagnostic-caveat','A running feedback signal shows the contactor or controller state, not proof of flow or motor health. Fault diagnosis still needs panel logs and onsite electrical checks.'))
}
async function loadPumpDiagnostics(){
  const station=state.stations.find(s=>s.id===$('#pump-station').value),box=$('#pump-results');
  if(!station){box.replaceChildren(el('div','empty','No station is available for pump diagnostics.'));return}
  const hours=Number($('#pump-range').value);box.replaceChildren(el('p','','Loading motor evidence…'));
  try{const data=await request('/api/pump-diagnostics?station='+encodeURIComponent(station.id)+'&hours='+hours);if($('#pump-station').value===station.id&&Number($('#pump-range').value)===hours)renderPumpDiagnostics(data,station)}catch(e){box.replaceChildren(el('div','notice',e.message))}
}
document.querySelectorAll('form[data-route]').forEach(form=>form.addEventListener('submit',async event=>{event.preventDefault();const route=form.dataset.route,payload=Object.fromEntries(new FormData(form));$('#message').textContent='Saving…';try{const result=await request('/api/'+route,{method:'POST',headers:{'content-type':'application/json'},body:JSON.stringify(payload)});$('#message').textContent=route==='users'?'Client contact saved. Add this email to Cloudflare Access manually before they can sign in.':'Saved.';if(result.token)showToken('Station '+result.id+' · gateway token',result.token);form.reset();await load()}catch(e){$('#message').textContent=e.message}}));
$('#pump-station').onchange=loadPumpDiagnostics;$('#pump-range').onchange=loadPumpDiagnostics;$('#pump-refresh').onclick=loadPumpDiagnostics;$('#refresh').onclick=()=>{load();if(selectedStation&&$('#history').classList.contains('show'))showReadings(selectedStation,false)};$('#close-history').onclick=()=>$('#history').classList.remove('show');$('#history-range').onchange=()=>{if(selectedStation)showReadings(selectedStation,false)};$('#export-readings').onclick=downloadReadings;$('#station-search').oninput=draw;$('#site-filter').onchange=draw;load();setInterval(load,60_000);
</script></body></html>`;

function analyzePumps(rows) {
  const samples = rows.map(row => {
    let pumps = null;
    try { pumps = row.pump_telemetry ? JSON.parse(row.pump_telemetry) : null; } catch { /* Ignore malformed historical values. */ }
    return { at: row.observed_at || row.received_at, pumps };
  }).filter(row => row.pumps && Number.isFinite(Date.parse(row.at))).sort((a, b) => Date.parse(a.at) - Date.parse(b.at));
  const result = { sample_count: samples.length, first_at: samples[0]?.at || null, last_at: samples.at(-1)?.at || null, both_running_samples: 0, pumps: {}, events: [] };
  const previous = { '1': null, '2': null };
  for (const key of ['1', '2']) result.pumps[key] = {
    running_samples: 0, stopped_samples: 0, fault_samples: 0, observed_starts: 0,
    runtime_seconds: 0, runtime_intervals: 0, starts_count: 0, starts_intervals: 0,
    counter_resets: 0, latest: null, latest_at: null
  };
  for (const sample of samples) {
    if (sample.pumps['1']?.running === true && sample.pumps['2']?.running === true) result.both_running_samples++;
    for (const key of ['1', '2']) {
      const current = sample.pumps[key];
      if (!current) continue;
      const out = result.pumps[key], prior = previous[key];
      if (current.running === true) out.running_samples++;
      if (current.running === false) out.stopped_samples++;
      if (current.fault === true) out.fault_samples++;
      if (current.running === true && prior?.running === false) out.observed_starts++;
      if (prior && current.running != null && prior.running != null && current.running !== prior.running)
        result.events.push({ at: sample.at, pump: key, kind: current.running ? 'Run feedback on' : 'Run feedback off', phase_amps: current.phase_amps || null });
      if (current.fault === true && prior?.fault === false)
        result.events.push({ at: sample.at, pump: key, kind: 'Fault contact on', phase_amps: current.phase_amps || null });
      for (const [field, sum, intervals] of [
        ['runtime_seconds_total', 'runtime_seconds', 'runtime_intervals'],
        ['starts_total', 'starts_count', 'starts_intervals']
      ]) {
        if (current[field] != null && prior?.[field] != null) {
          const delta = current[field] - prior[field];
          if (delta >= 0) { out[sum] += delta; out[intervals]++; }
          else out.counter_resets++;
        }
      }
      out.latest = current;
      out.latest_at = sample.at;
      previous[key] = current;
    }
  }
  result.events = result.events.slice(-100).reverse();
  return result;
}


const json = (data, status = 200) => new Response(JSON.stringify(data), { status, headers: { 'content-type': 'application/json; charset=utf-8', 'cache-control': 'no-store', 'x-content-type-options': 'nosniff' } });
const fail = (message, status = 400) => json({ error: message }, status);
const clean = (value, max = 120) => typeof value === 'string' ? value.trim().slice(0, max) : '';
const email = value => /^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(value) && value.length <= 254;
const id = () => crypto.randomUUID();
const hash = async value => Array.from(new Uint8Array(await crypto.subtle.digest('SHA-256', new TextEncoder().encode(value)))).map(b => b.toString(16).padStart(2, '0')).join('');
const base64url = str => Uint8Array.from(atob(str.replace(/-/g, '+').replace(/_/g, '/') + '='.repeat((4 - str.length % 4) % 4)), c => c.charCodeAt(0));
const b64 = bytes => btoa(String.fromCharCode(...bytes)).replace(/\+/g, '-').replace(/\//g, '_').replace(/=+$/g, '');
async function vaultKey(env) {
  if (!env.TOKEN_VAULT_KEY) throw Error('Token vault is not configured');
  const raw = Uint8Array.from(atob(env.TOKEN_VAULT_KEY), c => c.charCodeAt(0));
  if (raw.length !== 32) throw Error('Invalid token vault key');
  return crypto.subtle.importKey('raw', raw, 'AES-GCM', false, ['encrypt', 'decrypt']);
}
export async function sealToken(token, stationId, env) {
  const iv = crypto.getRandomValues(new Uint8Array(12));
  const ciphertext = await crypto.subtle.encrypt({ name: 'AES-GCM', iv, additionalData: new TextEncoder().encode(stationId) }, await vaultKey(env), new TextEncoder().encode(token));
  return `${b64(iv)}.${b64(new Uint8Array(ciphertext))}`;
}
export async function openToken(sealed, stationId, env) {
  const [iv, ciphertext] = sealed.split('.');
  if (!iv || !ciphertext) throw Error('Invalid stored token');
  const raw = await crypto.subtle.decrypt({ name: 'AES-GCM', iv: base64url(iv), additionalData: new TextEncoder().encode(stationId) }, await vaultKey(env), base64url(ciphertext));
  return new TextDecoder().decode(raw);
}
const newToken = () => Array.from(crypto.getRandomValues(new Uint8Array(32))).map(b => b.toString(16).padStart(2, '0')).join('');
function pumpTelemetry(value) {
  if (value == null) return null;
  if (!value || typeof value !== 'object' || Array.isArray(value) || Object.keys(value).some(key => !['1','2'].includes(key))) throw Error('Invalid pump telemetry');
  const result = {};
  for (const [key, pump] of Object.entries(value)) {
    if (!pump || typeof pump !== 'object' || Array.isArray(pump) || Object.keys(pump).some(field => !['running','fault','runtime_seconds_total','starts_total','current_a','phase_amps'].includes(field))) throw Error('Invalid pump telemetry');
    const out = {};
    for (const field of ['running','fault']) if (pump[field] != null) {
      if (typeof pump[field] !== 'boolean') throw Error('Invalid pump '+field);
      out[field] = pump[field];
    }
    for (const field of ['runtime_seconds_total','starts_total','current_a']) if (pump[field] != null) {
      const n = pump[field];
      if (typeof n !== 'number' || !Number.isFinite(n) || n < 0 || (field === 'starts_total' && !Number.isSafeInteger(n)) || (field === 'current_a' && n > 1000)) throw Error('Invalid pump '+field);
      out[field] = n;
    }
    if (pump.phase_amps != null) {
      if (!Array.isArray(pump.phase_amps) || pump.phase_amps.length !== 3 || pump.phase_amps.some(n => typeof n !== 'number' || !Number.isFinite(n) || n < 0 || n > 1000)) throw Error('Invalid pump phase currents');
      out.phase_amps = pump.phase_amps;
    }
    result[key] = out;
  }
  return JSON.stringify(result);
}
let cachedKeys = null;
let keysUntil = 0;

export async function verifiedIdentity(request, env) {
  if (!env.ACCESS_ISSUER?.startsWith('https://') || !env.ACCESS_ISSUER.endsWith('.cloudflareaccess.com') || !env.ACCESS_AUD || env.ACCESS_AUD.startsWith('REPLACE_')) return null;
  const token = request.headers.get('Cf-Access-Jwt-Assertion');
  if (!token) return null;
  const parts = token.split('.');
  if (parts.length !== 3) return null;
  try {
    const header = JSON.parse(new TextDecoder().decode(base64url(parts[0])));
    const payload = JSON.parse(new TextDecoder().decode(base64url(parts[1])));
    if (header.alg !== 'RS256' || !header.kid || payload.iss !== env.ACCESS_ISSUER ||
        !(Array.isArray(payload.aud) ? payload.aud.includes(env.ACCESS_AUD) : payload.aud === env.ACCESS_AUD) ||
        !Number.isFinite(payload.exp) || payload.exp <= Date.now() / 1000 ||
        (payload.nbf && payload.nbf > Date.now() / 1000) || !email(payload.email)) return null;
    if (!cachedKeys || Date.now() > keysUntil) {
      const response = await fetch(`${env.ACCESS_ISSUER}/cdn-cgi/access/certs`);
      if (!response.ok) return null;
      cachedKeys = (await response.json()).keys;
      keysUntil = Date.now() + 300_000;
    }
    let keyData = cachedKeys.find(k => k.kid === header.kid);
    if (!keyData) {
      cachedKeys = null; keysUntil = 0;
      return null; // Next request refreshes after signing-key rotation.
    }
    const key = await crypto.subtle.importKey('jwk', keyData, { name: 'RSASSA-PKCS1-v1_5', hash: 'SHA-256' }, false, ['verify']);
    const signature = base64url(parts[2]);
    const valid = await crypto.subtle.verify('RSASSA-PKCS1-v1_5', key, signature, new TextEncoder().encode(`${parts[0]}.${parts[1]}`));
    return valid ? payload.email.toLowerCase() : null;
  } catch { return null; }
}

async function body(request) {
  if (!request.headers.get('content-type')?.toLowerCase().startsWith('application/json')) throw Error('Expected JSON');
  if (Number(request.headers.get('content-length') || 0) > 4096) throw Error('Request too large');
  const text = await request.text();
  if (text.length > 4096) throw Error('Request too large');
  const parsed = JSON.parse(text);
  if (!parsed || Array.isArray(parsed) || typeof parsed !== 'object') throw Error('Expected object');
  return parsed;
}

async function sendEmail(env, clientId, stationId, kind, recovery = false) {
  if (!env.RESEND_API_KEY || !email(env.ALERT_FROM?.match(/<([^>]+)>/)?.[1] || env.ALERT_FROM)) return false;
  const row = await env.DB.prepare(`SELECT c.alert_email, s.name station, p.name site, c.name client
    FROM stations s JOIN sites p ON p.id=s.site_id JOIN clients c ON c.id=s.client_id
    WHERE s.id=? AND c.id=?`).bind(stationId, clientId).first();
  if (!row || !email(row.alert_email)) return false;
  const issue = kind === 'offline' ? 'station stopped reporting' : 'lift-station alarm contact active';
  const subject = `${recovery ? 'RESTORED' : 'ALERT'}: ${row.site} / ${row.station}`;
  const text = `${row.client}: ${row.site} / ${row.station} — ${recovery ? 'recovered from' : issue} (${kind}).\n\nCheck the dashboard and confirm conditions at the station. The radio and internet link can delay reporting; this email is not a substitute for onsite alarm equipment.`;
  const response = await fetch('https://api.resend.com/emails', {
    method: 'POST', headers: { authorization: `Bearer ${env.RESEND_API_KEY}`, 'content-type': 'application/json' },
    body: JSON.stringify({ from: env.ALERT_FROM, to: [row.alert_email], subject, text, tags: [{ name: 'station', value: stationId }, { name: 'kind', value: kind }] })
  });
  return response.ok;
}

async function deliverPending(env, alertId) {
  const alert = await env.DB.prepare('SELECT id,client_id,station_id,kind,status,sent_at,recovery_sent_at FROM alerts WHERE id=?').bind(alertId).first();
  if (!alert) return;
  if (!alert.sent_at) {
    if (await sendEmail(env, alert.client_id, alert.station_id, alert.kind))
      await env.DB.prepare('UPDATE alerts SET sent_at=? WHERE id=? AND sent_at IS NULL').bind(new Date().toISOString(), alert.id).run();
  } else if (alert.status === 'closed' && !alert.recovery_sent_at) {
    if (await sendEmail(env, alert.client_id, alert.station_id, alert.kind, true))
      await env.DB.prepare('UPDATE alerts SET recovery_sent_at=? WHERE id=? AND recovery_sent_at IS NULL').bind(new Date().toISOString(), alert.id).run();
  }
}

async function openAlert(env, station, kind, now) {
  await env.DB.prepare('INSERT OR IGNORE INTO alerts(id,station_id,client_id,kind,opened_at) VALUES(?,?,?,?,?)')
    .bind(id(), station.id, station.client_id, kind, now).run();
  const row = await env.DB.prepare("SELECT id FROM alerts WHERE station_id=? AND kind=? AND status='open'").bind(station.id, kind).first();
  if (row) await deliverPending(env, row.id);
}

async function closeAlert(env, stationId, kind, now) {
  const result = await env.DB.prepare("SELECT id FROM alerts WHERE station_id=? AND kind=? AND status='open'").bind(stationId, kind).first();
  if (!result) return;
  await env.DB.prepare("UPDATE alerts SET status='closed', closed_at=? WHERE id=? AND status='open'").bind(now, result.id).run();
  await deliverPending(env, result.id);
}


const stationKinds=new Set(['number','boolean','text']);
function stationProfile(value){
 if(!value||typeof value!=='object'||Array.isArray(value))throw Error('Station profile required');
 const category=clean(value.category,80),model=clean(value.model,120),connection=clean(value.connection,100),notes=clean(value.notes,240);
 if(!category||typeof value.alarm_enabled!=='boolean'||typeof value.pump_enabled!=='boolean')throw Error('Choose or enter a station type and alarm/pump options');
 if(!Array.isArray(value.channels)||value.channels.length>16)throw Error('Configure up to 16 measurement channels');
 const keys=new Set(),channels=value.channels.map(c=>{
  const key=typeof c?.key==='string'?c.key.trim():'',label=clean(c?.label,80),kind=c?.kind,unit=clean(c?.unit,30);
  if(!/^[a-z][a-z0-9_]{0,39}$/.test(key)||['constructor','prototype','__proto__'].includes(key)||keys.has(key)||!label||!stationKinds.has(kind))throw Error('Each channel needs a unique lowercase key, label and valid data type');
  keys.add(key);return {key,label,kind,unit:kind==='number'?unit:''};
 });
 if(!channels.length&&!value.alarm_enabled&&!value.pump_enabled)throw Error('Add a measurement, alarm indicator or pump monitor');
 if(value.pump_enabled&&!value.alarm_enabled)throw Error('Pump monitoring requires the alarm indicator');
 return {schema:1,category,model,connection,notes,alarm_enabled:value.alarm_enabled,pump_enabled:value.pump_enabled,channels};
}
function storedProfile(value){
 if(!value)return null;
 try{return stationProfile(typeof value==='string'?JSON.parse(value):value)}catch{return null}
}
function stationMeasurements(value,profile){
 if(value==null)return null;
 if(!profile)throw Error('Station has no configured measurement channels');
 if(typeof value!=='object'||Array.isArray(value))throw Error('Measurements must be a JSON object');
 const keys=new Map(profile.channels.map(c=>[c.key,c])),out=Object.create(null);
 for(const [key,val] of Object.entries(value)){
  const channel=keys.get(key);
  if(!channel)throw Error('Unconfigured measurement: '+key);
  if(val===null)continue;
  if(channel.kind==='number'&&(typeof val!=='number'||!Number.isFinite(val)))throw Error('Numeric value required: '+key);
  if(channel.kind==='boolean'&&typeof val!=='boolean')throw Error('Boolean value required: '+key);
  if(channel.kind==='text'&&(typeof val!=='string'||val.length>160))throw Error('Text value (max 160 characters) required: '+key);
  out[key]=val;
 }
 return Object.keys(out).length?JSON.stringify(out):null;
}

async function ingest(request, env, stationId) {
  const token = request.headers.get('authorization')?.match(/^Bearer ([A-Za-z0-9_-]{32,128})$/)?.[1];
  if (!token) return fail('Unauthorized', 401);
  const station = await env.DB.prepare('SELECT id,client_id,token_hash,last_seen_at,profile_json,last_status FROM stations WHERE id=?').bind(stationId).first();
  if (!station || await hash(token) !== station.token_hash) return fail('Unauthorized', 401);
  let data;
  try { data = await body(request); } catch { return fail('Invalid JSON'); }
  const profile=storedProfile(station.profile_json);
  if(station.profile_json&&!profile)return fail('Invalid station profile',503);
  const requiresAlarm=!profile||profile.alarm_enabled;
  if ((requiresAlarm&&typeof data.alarm!=='boolean')||(!requiresAlarm&&data.alarm!=null&&typeof data.alarm!=='boolean') || typeof data.message_id !== 'string' || !/^[A-Za-z0-9_-]{8,80}$/.test(data.message_id) ||
      (data.level != null && (typeof data.level !== 'number' || !Number.isFinite(data.level))) ||
      (data.battery != null && (typeof data.battery !== 'number' || !Number.isFinite(data.battery)))) return fail('Invalid telemetry');
  let pumps,measurements;
  try {
    pumps=pumpTelemetry(data.pumps);
    if(profile&&!profile.pump_enabled&&pumps)return fail('Pump monitoring is not configured');
    measurements=stationMeasurements(data.measurements,profile);
  } catch(e){return fail(e.message)}
  if(profile&&!requiresAlarm&&!measurements&&data.level==null&&data.battery==null)return fail('Configured measurement or heartbeat value required');
  if(!requiresAlarm&&data.alarm===true)return fail('Alarm monitoring is not configured');
  const alarm=requiresAlarm?data.alarm:false;
  const note = clean(data.note, 240);
  const observed = typeof data.observed_at === 'string' ? new Date(data.observed_at) : null;
  if (!observed || !Number.isFinite(observed.getTime()) || observed.getTime() > Date.now() + 5 * 60_000) return fail('Valid observed_at required (gateway UTC clock)');
  const now = new Date().toISOString();
  // The gateway retries with the same message_id; the row key prevents duplicate readings.
  const readingId = `${stationId}:${data.message_id}`;
  const inserted = await env.DB.prepare('INSERT OR IGNORE INTO readings(id,station_id,client_id,received_at,observed_at,alarm,level,battery,note,pump_telemetry,measurements_json) VALUES(?,?,?,?,?,?,?,?,?,?,?)')
    .bind(readingId, stationId, station.client_id, now, observed?.toISOString() || null, Number(alarm), data.level ?? null, data.battery ?? null, note, pumps, measurements).run();
  if (!inserted.meta?.changes) return json({ ok: true, duplicate: true });
  // Delayed packets cannot reset the current alarm state. Only the newest observed time wins.
  const latest = await env.DB.prepare('SELECT MAX(observed_at) AS observed_at FROM readings WHERE station_id=? AND id<>?').bind(stationId, readingId).first();
  const isNewest = Date.now() - observed.getTime() <= 10 * 60_000 && (!latest?.observed_at || observed.toISOString() >= latest.observed_at);
  if (isNewest) {
    await env.DB.prepare('UPDATE stations SET last_seen_at=?,last_status=?,commissioned=1 WHERE id=?').bind(now, alarm ? 'alarm' : 'normal', stationId).run();
    await closeAlert(env, stationId, 'offline', now);
    if(requiresAlarm){if(alarm)await openAlert(env,station,'alarm',now);else await closeAlert(env,stationId,'alarm',now);}
  }
  return json({ ok: true, duplicate: false });
}

async function permission(env, address) {
  if (address === env.ADMIN_EMAIL?.toLowerCase() && !env.ADMIN_EMAIL?.startsWith('REPLACE_')) return { role: 'admin', email: address };
  const rows = await env.DB.prepare('SELECT client_id FROM users WHERE email=?').bind(address).all();
  return rows.results.length ? { role: 'client', email: address, clients: rows.results.map(r => r.client_id) } : null;
}

export function mayAccess(actor, clientId) { return actor.role === 'admin' || actor.clients.includes(clientId); }

async function api(request, env, actor, url) {
  const path = url.pathname, method = request.method;
  if (method !== 'GET' && (request.headers.get('origin') !== url.origin)) return fail('Origin mismatch', 403);
  if (path === '/api/me' && method === 'GET') return json(actor);
  if (path === '/api/overview' && method === 'GET') {
    const requested = url.searchParams.get('client');
    if (requested && !mayAccess(actor, requested)) return fail('Forbidden', 403);
    const scope = requested ? [requested] : actor.role === 'admin' ? null : actor.clients;
    let clients, sites, stations, alerts;
    if (scope === null) {
      [clients, sites, stations, alerts] = await Promise.all([
        env.DB.prepare('SELECT id,name,alert_email FROM clients ORDER BY name').all(),
        env.DB.prepare('SELECT id,client_id,name,description FROM sites ORDER BY name').all(),
        env.DB.prepare('SELECT id,client_id,site_id,name,report_interval_minutes,offline_after_minutes,commissioned,last_seen_at,last_status,(SELECT level FROM readings WHERE station_id=stations.id ORDER BY received_at DESC LIMIT 1) AS latest_level,(SELECT battery FROM readings WHERE station_id=stations.id ORDER BY received_at DESC LIMIT 1) AS latest_battery FROM stations ORDER BY name').all(),
        env.DB.prepare("SELECT id,client_id,station_id,kind,status,opened_at,closed_at,sent_at FROM alerts WHERE status='open' ORDER BY opened_at DESC LIMIT 100").all()
      ]);
    } else {
      const q = scope.map(() => '?').join(',');
      [clients, sites, stations, alerts] = await Promise.all([
        env.DB.prepare(`SELECT id,name,alert_email FROM clients WHERE id IN (${q}) ORDER BY name`).bind(...scope).all(),
        env.DB.prepare(`SELECT id,client_id,name,description FROM sites WHERE client_id IN (${q}) ORDER BY name`).bind(...scope).all(),
        env.DB.prepare(`SELECT id,client_id,site_id,name,report_interval_minutes,offline_after_minutes,commissioned,last_seen_at,last_status,(SELECT level FROM readings WHERE station_id=stations.id ORDER BY received_at DESC LIMIT 1) AS latest_level,(SELECT battery FROM readings WHERE station_id=stations.id ORDER BY received_at DESC LIMIT 1) AS latest_battery FROM stations WHERE client_id IN (${q}) ORDER BY name`).bind(...scope).all(),
        env.DB.prepare(`SELECT id,client_id,station_id,kind,status,opened_at,closed_at,sent_at FROM alerts WHERE client_id IN (${q}) AND status='open' ORDER BY opened_at DESC LIMIT 100`).bind(...scope).all()
      ]);
    }
    return json({ clients: clients.results, sites: sites.results, stations: stations.results, alerts: alerts.results });
  }
  if (path === '/api/readings' && method === 'GET') {
    const stationId = url.searchParams.get('station');
    const hours = Number(url.searchParams.get('hours') || 24);
    if (![24, 168, 720].includes(hours)) return fail('Choose 24 hours, 7 days or 30 days');
    const station = await env.DB.prepare('SELECT client_id FROM stations WHERE id=?').bind(stationId).first();
    if (!station || !mayAccess(actor, station.client_id)) return fail('Not found', 404);
    const cutoff = new Date(Date.now() - hours * 3_600_000).toISOString();
    const rows = await env.DB.prepare('SELECT received_at,observed_at,alarm,level,battery,note,pump_telemetry FROM readings WHERE station_id=? AND client_id=? AND received_at>=? ORDER BY received_at DESC LIMIT 12001').bind(stationId, station.client_id, cutoff).all();
    return json({ readings: rows.results.slice(0, 12000).reverse(), truncated: rows.results.length > 12000, hours });
  }
  if (path === '/api/pump-diagnostics' && method === 'GET') {
    const stationId = url.searchParams.get('station'), hours = Number(url.searchParams.get('hours') || 168);
    if (![24, 168, 720].includes(hours)) return fail('Choose 24 hours, 7 days or 30 days');
    const station = await env.DB.prepare('SELECT client_id FROM stations WHERE id=?').bind(stationId).first();
    if (!station || !mayAccess(actor, station.client_id)) return fail('Not found', 404);
    const cutoff = new Date(Date.now() - hours * 3_600_000).toISOString();
    const rows = await env.DB.prepare('SELECT received_at,observed_at,pump_telemetry FROM readings WHERE station_id=? AND client_id=? AND received_at>=? ORDER BY received_at DESC LIMIT 12001').bind(stationId, station.client_id, cutoff).all();
    return json({ ...analyzePumps(rows.results.slice(0, 12000)), truncated: rows.results.length > 12000, hours });
  }
  if (actor.role !== 'admin') return fail('Forbidden', 403);
  if (path === '/api/users' && method === 'GET') {
    const rows = await env.DB.prepare('SELECT email,client_id,display_name FROM users ORDER BY display_name,email').all();
    return json({ users: rows.results });
  }
  if (path === '/api/clients' && method === 'POST') {
    const v = await body(request), name = clean(v.name), alertEmail = clean(v.alert_email, 254).toLowerCase();
    if (!name || !email(alertEmail)) return fail('Name and alert email required');
    const key = id();
    await env.DB.prepare('INSERT INTO clients(id,name,alert_email) VALUES(?,?,?)').bind(key, name, alertEmail).run();
    return json({ id: key }, 201);
  }
  if (path === '/api/users' && method === 'POST') {
    const v = await body(request), address = clean(v.email, 254).toLowerCase(), name = clean(v.name);
    if (!name || !email(address) || !await env.DB.prepare('SELECT id FROM clients WHERE id=?').bind(v.client_id).first()) return fail('Name, valid email and client required');
    await env.DB.prepare('INSERT INTO users(email,client_id,display_name) VALUES(?,?,?) ON CONFLICT(email,client_id) DO UPDATE SET display_name=excluded.display_name').bind(address, v.client_id, name).run();
    return json({ ok: true }, 201);
  }
  if (path === '/api/users' && method === 'DELETE') {
    const v = await body(request), address = clean(v.email, 254).toLowerCase();
    if (!email(address) || address === env.ADMIN_EMAIL?.toLowerCase()) return fail('Invalid client email');
    await env.DB.prepare('DELETE FROM users WHERE email=? AND client_id=?').bind(address, v.client_id).run();
    return json({ ok: true });
  }
  if (path === '/api/sites' && method === 'POST') {
    const v = await body(request), name = clean(v.name);
    if (!name || !await env.DB.prepare('SELECT id FROM clients WHERE id=?').bind(v.client_id).first()) return fail('Name and client required');
    const key = id();
    await env.DB.prepare('INSERT INTO sites(id,client_id,name,description) VALUES(?,?,?,?)').bind(key, v.client_id, name, clean(v.description, 240)).run();
    return json({ id: key }, 201);
  }
  if (path === '/api/stations' && method === 'POST') {
    const v = await body(request), name = clean(v.name);
    const site = await env.DB.prepare('SELECT client_id FROM sites WHERE id=?').bind(v.site_id).first();
    if (!name || !site) return fail('Name and site required');
    const interval = Number(v.report_interval_minutes || 5), offline = Number(v.offline_after_minutes || 15);
    if (!Number.isInteger(interval) || interval < 1 || interval > 60 || !Number.isInteger(offline) || offline < 10 || offline > 240 || offline < interval * 2) return fail('Invalid heartbeat settings');
    const key = id(), token = newToken();
    let sealed; try { sealed = await sealToken(token, key, env); } catch { return fail('Token vault is not configured', 503); }
    await env.DB.prepare('INSERT INTO stations(id,client_id,site_id,name,token_hash,token_ciphertext,report_interval_minutes,offline_after_minutes) VALUES(?,?,?,?,?,?,?,?)')
      .bind(key, site.client_id, v.site_id, name, await hash(token), sealed, interval, offline).run();
    return json({ id: key, token, warning: 'The token can be revealed later by the CCES administrator.' }, 201);
  }
  const tokenRoute = path.match(/^\/api\/stations\/([a-f0-9-]{36})\/(reveal|rotate)$/);
  if (tokenRoute && method === 'POST') {
    const station = await env.DB.prepare('SELECT id,token_ciphertext FROM stations WHERE id=?').bind(tokenRoute[1]).first();
    if (!station) return fail('Station not found', 404);
    if (tokenRoute[2] === 'reveal') {
      if (!station.token_ciphertext) return fail('Old token cannot be recovered. Replace it to save an encrypted copy.', 409);
      try { return json({ token: await openToken(station.token_ciphertext, station.id, env) }); } catch { return fail('Token vault unavailable', 503); }
    }
    const token = newToken();
    let sealed; try { sealed = await sealToken(token, station.id, env); } catch { return fail('Token vault unavailable', 503); }
    await env.DB.prepare('UPDATE stations SET token_hash=?,token_ciphertext=? WHERE id=?').bind(await hash(token), sealed, station.id).run();
    return json({ token, warning: 'Previous gateway token is now invalid. Update the gateway.' });
  }
  return fail('Not found', 404);
}

export default {
  async fetch(request, env) {
    const url = new URL(request.url);
    try {
      if (url.pathname === '/api/health' && request.method === 'GET') return json({ ok: true });
      if (env.MODE === 'ingest') {
        const match = url.pathname.match(/^\/api\/ingest\/([a-f0-9-]{36})$/);
        if (match && request.method === 'POST') return await ingest(request, env, match[1]);
        return fail('Not found', 404);
      }
      if (env.MODE !== 'dashboard') return fail('Setup incomplete', 503);
      if (!env.DB || !env.ACCESS_AUD || env.ACCESS_AUD.startsWith('REPLACE_')) return fail('Setup incomplete', 503);
      const identity = await verifiedIdentity(request, env);
      if (!identity) return fail('Cloudflare Access authentication required', 401);
      const actor = await permission(env, identity);
      if (!actor) return fail('No client access assigned', 403);
      if (url.pathname.startsWith('/api/')) return await api(request, env, actor, url);
      if (url.pathname === '/' && request.method === 'GET') return new Response(dashboard, { headers: { 'content-type': 'text/html; charset=utf-8', 'cache-control': 'no-store', 'content-security-policy': "default-src 'none'; script-src 'self' 'unsafe-inline'; style-src 'self' 'unsafe-inline'; connect-src 'self'; img-src 'self' data:; base-uri 'none'; frame-ancestors 'none'", 'x-content-type-options': 'nosniff', 'referrer-policy': 'no-referrer' } });
      return fail('Not found', 404);
    } catch (error) {
      console.error('Request failed', error?.message); // Never log tokens or request bodies.
      return fail('Server error', 500);
    }
  },
  async scheduled(_controller, env) {
    if (env.MODE !== 'ingest') return;
    const now = new Date().toISOString();
    const stations = await env.DB.prepare('SELECT id,client_id,last_seen_at,offline_after_minutes FROM stations WHERE commissioned=1').all();
    for (const station of stations.results) {
      if (Date.now() - Date.parse(station.last_seen_at) >= station.offline_after_minutes * 60_000)
        await openAlert(env, station, 'offline', now);
    }
    const pending = await env.DB.prepare("SELECT id FROM alerts WHERE sent_at IS NULL OR (status='closed' AND sent_at IS NOT NULL AND recovery_sent_at IS NULL) ORDER BY opened_at LIMIT 50").all();
    for (const alert of pending.results) await deliverPending(env, alert.id);
  }
};
