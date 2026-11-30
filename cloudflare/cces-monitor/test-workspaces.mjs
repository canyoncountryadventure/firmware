import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import vm from 'node:vm';
const code=readFileSync('cloudflare/cces-monitor/worker-workspaces.js','utf8');
const mod=await import('data:text/javascript;base64,'+Buffer.from(code+'\nexport { api, dashboard };').toString('base64'));
const html=mod.dashboard;
for(const match of html.matchAll(/<script(?:\s[^>]*)?>([\s\S]*?)<\/script>/g))new vm.Script(match[1]);
const ids=[...html.matchAll(/\bid="([^"]+)"/g)].map(x=>x[1]);assert.equal(new Set(ids).size,ids.length,'duplicate DOM IDs');
for(const id of ['home-view','watersheds-view','mesh-view','lift-view','pumps-view','admin-view','setup-view','firmware-view','dm-view','mesh-remote-panel','admin','fw-stats','dm-rows','watershed-relays','setup-token-list'])assert(ids.includes(id),id);
assert(html.indexOf('id="admin"')>html.indexOf('id="setup-view"')&&html.indexOf('id="admin"')<html.indexOf('id="lift-view"'));
assert(html.indexOf('id="mesh-remote-panel"')>html.indexOf('id="setup-view"')&&html.indexOf('id="mesh-remote-panel"')<html.indexOf('id="mesh-view"'));
const actor={role:'client',clients:['fishlake']},admin={role:'admin'};
const req=p=>new Request('https://monitor.example'+p);
let fetchCalls=0;
globalThis.fetch=async(url,opts)=>{fetchCalls++;assert.equal(String(url),'https://ep-example.neon.tech/sql');assert.equal(opts.method,'POST');assert(JSON.parse(opts.body).query.includes('cces_monitor_portal.station_summary'));assert(!JSON.parse(opts.body).query.includes('creek_observations'));return Response.json({rows:[{stations:JSON.stringify([{node_num:123,station_name:'Private test station',station_type:'creek',latest:[{telemetry_type:'mx2001',observed_at:'2026-11-28T16:00:00+00:00',temperature_c:8,metrics:{water_level_ft:2}}]}])}]})};
const env={WATERSHED_PORTAL_DSN:'postgresql://cces_monitor_summary_reader:dummy@ep-example.neon.tech/moab_watersheds?sslmode=require'};
for(const path of ['/api/workspaces/watersheds','/api/portfolio','/api/mesh','/api/mesh/dm','/api/mesh/scheduled/history','/api/firmware']){
 const response=await mod.api(req(path),env,actor,new URL(req(path).url));assert.equal(response.status,403,path);
}
assert.equal(fetchCalls,0,'client must not query private data');
const path='/api/workspaces/watersheds';
let response=await mod.api(req(path),env,admin,new URL(req(path).url));assert.equal(response.status,200);
let data=await response.json();assert.equal(data.public_only,false);assert.equal(data.stations[0].station_name,'Private test station');assert.equal(data.stations[0].latest[0].observed_at,'2026-11-28T16:00:00.000Z');
globalThis.fetch=async(url)=>{if(String(url).endsWith('/sql'))return new Response('',{status:503});return Response.json({ok:true,stations:[{node_num:647393146,station_name:'Private'},{node_num:1,station_name:'Public'}],latest:[{node_num:1,telemetry_type:'environment',temperature_c:5,metrics:{}}]})};
response=await mod.api(req(path),env,admin,new URL(req(path).url));data=await response.json();assert.equal(response.status,200);assert.equal(data.public_only,true);assert.deepEqual(data.stations.map(x=>x.node_num),[1]);
assert.equal(mod.mayAccess(actor,'fishlake'),true);assert.equal(mod.mayAccess(actor,'test'),false);
console.log('PASS module/browser syntax, retained views, private summary authorization, restricted fallback and client isolation');

const hostRoute=html.match(/function brandedWorkspaceRoute\(\)\{[\s\S]*?\n\}/)[0];
function defaultRoute(host,role,clients){return vm.runInNewContext(hostRoute+';brandedWorkspaceRoute()', {location:{hostname:host},me:{role},state:{clients},clientRoute:id=>'client/'+id+'/alarms'})}
const castle={id:'castle',name:'Castle Valley'},fish={id:'fish',name:'Fishlake NF'};
assert.equal(defaultRoute('castlevalley.canyoncountryecological.com','client',[castle]),'client/castle/alarms');
assert.equal(defaultRoute('fishlake.canyoncountryecological.com','client',[castle]),'home');
assert.equal(defaultRoute('fishlake.canyoncountryecological.com','admin',[castle,fish]),'client/fish/alarms');
assert.equal(defaultRoute('watersheds.canyoncountryecological.com','client',[castle]),'home');
assert.equal(defaultRoute('watersheds.canyoncountryecological.com','admin',[castle,fish]),'watersheds');
assert.equal(defaultRoute('monitor.canyoncountryecological.com','admin',[castle,fish]),'home');
console.log('PASS branded hostname navigation does not expand workspace permissions');

const formatters=['waterFixed','formatChannel','meshDistance','meshStage'].map(n=>html.match(new RegExp('function '+n+'\\([^\\n]*'))[0]).join('\n');
const runFormat=expr=>vm.runInNewContext(formatters+'\n'+expr);
assert.equal(runFormat('waterFixed(9.5)'),'9.50');
assert.equal(runFormat('waterFixed(null)'),'—');
assert.equal(runFormat('waterFixed(0)'),'0.00');
assert.equal(runFormat("formatChannel({kind:'number',unit:'ft'},9.5)"),'9.50 ft');
assert.equal(runFormat("formatChannel({kind:'number',unit:'cfs'},2)"),'2.00 cfs');
assert.equal(runFormat("meshDistance({distance_valid:1,distance_mm:2895.6})"),'9.50 ft');
assert.equal(runFormat("meshDistance({distance_valid:0,distance_mm:2895.6,water_at:'now'})"),'Invalid reading');
assert.equal(runFormat("meshStage({stage_calibrated:0,stage_mm:2895.6})"),'Not calibrated');
assert.equal(runFormat("meshStage({stage_calibrated:1,stage_mm:2895.6})"),'9.50 ft');
assert(html.includes('waterFixed(r.height_ft),waterFixed(r.discharge_cfs)'));
assert(html.includes("v.water_level_ft,' ft',2"));
console.log('PASS two-decimal water display; invalid and uncalibrated readings remain missing');

const compactSource=html.slice(html.indexOf('function compactExternalInstrument('),html.indexOf('function draw(){'));
assert(compactSource.includes('stateHistoryRequest(st,g,0)'),'overview requests latest only');
assert(compactSource.includes("waterFixed(r.value)"),'state gauge retains hundredths');
const overviewSource=html.slice(html.indexOf('function draw(){'),html.indexOf('if(!shown)wrap.append'));
assert(overviewSource.includes('client-station-card'));
assert(overviewSource.includes('card.append(compactExternalInstrument(station,g))'));
assert(!overviewSource.includes('card.append(externalInstrument(station,g))'));
assert(overviewSource.includes("$('#history-range').value='48'"));
assert(overviewSource.includes('showReadings(station)'));
assert(html.includes('#lift-view #stations{grid-template-columns:repeat(3,minmax(0,1fr))'));
assert(html.includes('async function showStateHistory'));
console.log('PASS compact client station overview, two-decimal current values, and on-demand 48-hour history');

const detailSource=html.slice(html.indexOf('let detailRequest=0;'),html.indexOf('function downloadReadings()'));
assert(detailSource.includes('if(!linked||data.readings.length)'),'linked-only stations must not render empty HTTP summary');
assert(detailSource.includes("$('#export-readings').hidden=!!linked"));
assert(detailSource.includes("showLinkedHistory(station,hours,content)"));
assert(detailSource.includes("showStateHistory(station,hours,content)"));
assert(html.includes('function detailChart(series,station,hours)'));
assert(html.includes('const size=12,pages='));
assert(html.includes('station-detail-open>#client-station-overview'));
assert(html.includes("$('#detail-refresh').onclick"));
console.log('PASS source-aware detail view, source CSVs, chart tabs, pagination and return navigation');

assert(!html.includes('Stations &amp; alarms'));
assert(code.includes('battery_percent BETWEEN 0 AND 100'));
assert(code.includes('bv.received_at AS voltage_at'));
assert(html.includes("svg.addEventListener('pointermove',inspect)"));
assert(html.includes("svg.addEventListener('pointerdown',inspect)"));
assert(html.includes("['Discharge','—','cfs'"));
assert(html.includes("{label:'Discharge',unit:'cfs',rows:[]}"));
assert(html.includes('function detailRange(h)'));
assert(html.includes('.station-light.green'));
assert(!code.includes('station_id:9920'));
console.log('PASS separate battery timestamps, touch/hover selection, discharge placeholders, range controls, station lights and Daystar removal');
