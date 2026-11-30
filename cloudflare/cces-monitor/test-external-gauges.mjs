import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
const code=readFileSync('cloudflare/cces-monitor/worker-workspaces.js','utf8');
const mod=await import('data:text/javascript;base64,'+Buffer.from(code+'\nexport {api,selectUtahGauge,readUtahGauge,readStateHistory,syncStateGauge,readStoredState};').toString('base64'));
const cvic={attributes:{STATION_ID:123,STATION_NAME:'Castle Valley Irrigation Company Diversion',VALUE:'1.2 cfs',LAST_READING:'11/28/2026 10:00 AM',STATUS:'lt_8_hrs'},geometry:{x:-109.41620,y:38.65077}};
const day={attributes:{STATION_ID:124,STATION_NAME:'Castle Creek Incorporated Diversion',VALUE:'2.1 cfs'},geometry:{x:-109.36712,y:38.63375}};
assert.equal(mod.selectUtahGauge('cvic',[cvic,day]).station_id,123);
assert.equal(mod.selectUtahGauge('daystar',[cvic,day]),null);assert.equal(await mod.readStateHistory('daystar',24),null);
assert.equal(mod.selectUtahGauge('cvic',[day]),null);
assert.equal(mod.selectUtahGauge('cvic',[cvic,cvic]),null);
assert.equal(mod.selectUtahGauge('cvic',[{...cvic,geometry:day.geometry}]),null);
let calls=0;globalThis.fetch=async()=>{calls++;return Response.json({features:[cvic,day]})};
const env={DB:{prepare(sql){return {bind(){return {first:async()=>sql.startsWith('SELECT client_id')?{client_id:'castle'}:{source_key:'cvic'}}}}}}};
const req=new Request('https://monitor.example/api/client-external?station=station-a&source=cvic');
let r=await mod.api(req,env,{role:'client',clients:['fishlake']},new URL(req.url));assert.equal(r.status,404);assert.equal(calls,0);
r=await mod.api(req,env,{role:'client',clients:['castle']},new URL(req.url));assert.equal(r.status,200);const a=await r.json();assert.equal(a.state,'matched');assert.equal(a.value,'1.2 cfs');assert.equal(a.last_reading,'11/28/2026 10:00 AM');
globalThis.fetch=async()=>new Response('',{status:503});assert.equal((await mod.readUtahGauge('cvic')).state,'unavailable');
console.log('PASS external state gauge match, access isolation and failure handling');

const time=new Date(Date.now()-3600000).toISOString(),older=new Date(Date.now()-7200000).toISOString(),old=new Date(Date.now()-90*86400000).toISOString();
const saved={flow:[{observed_at:older,value:0.632}],stage:[{observed_at:older,value:0.006}],daily:[]};let health=null,calls2=0;
const DB={prepare(sql){return {bind(...args){return {
 first:async()=>sql.startsWith('SELECT client_id')?{client_id:'castle'}:sql.startsWith('SELECT source_key')?{source_key:'cvic'}:sql.startsWith('SELECT max')?{latest:saved[args[1]].at(-1)?.observed_at||null}:health,
 all:async()=>({results:(saved[args[1]]||[]).filter(r=>!args[2]||r.observed_at>=args[2])}),
 run:async()=>{if(sql.startsWith('INSERT INTO state_gauge_observations')){for(const [key,name,at,value] of JSON.parse(args[0])){const existing=saved[name].find(r=>r.observed_at===at);if(existing)existing.value=value;else saved[name].push({observed_at:at,value});saved[name].sort((a,b)=>a.observed_at.localeCompare(b.observed_at))}return {meta:{changes:1}}}health={attempted_at:args[1],status:args[2],last_success_at:args[3]||health?.last_success_at,detail:args[4]};return {success:true}}
 }}}}};
const syncEnv={DB};
globalThis.fetch=async url=>{calls2++;const u=new URL(url);assert.equal(u.hostname,'hydroserver.waterrights.utah.gov');assert.equal(u.searchParams.get('$orderby'),'phenomenonTime desc');return Response.json({value:[{phenomenonTime:time,result:0},{phenomenonTime:older,result:0.006},{phenomenonTime:old,result:4}]})};
const hreq=new Request('https://monitor.example/api/client-state-history?station=station-a&source=cvic&hours=24');
r=await mod.api(hreq,syncEnv,{role:'client',clients:['fishlake']},new URL(hreq.url));assert.equal(r.status,404);
r=await mod.api(hreq,syncEnv,{role:'client',clients:['castle']},new URL(hreq.url));assert.equal(r.status,200);assert.equal(calls2,0,'GET never polls upstream');
const syncReq=new Request('https://monitor.example/api/client-state-sync?station=station-a&source=cvic',{method:'POST',headers:{origin:'https://monitor.example'}});
r=await mod.api(syncReq,syncEnv,{role:'client',clients:['fishlake']},new URL(syncReq.url));assert.equal(r.status,404);assert.equal(calls2,0);
r=await mod.api(syncReq,syncEnv,{role:'client',clients:['castle']},new URL(syncReq.url));assert.equal(r.status,200);assert.equal((await r.json()).ok,true);assert.equal(calls2,3);assert.equal(saved.flow.length,2);assert.equal(saved.flow.at(-1).value,0);assert.equal(saved.flow[0].value,0.006);
r=await mod.api(hreq,syncEnv,{role:'client',clients:['castle']},new URL(hreq.url));const h=await r.json();assert.equal(h.station_id,9921);assert.equal(h.flow.rows.length,2);assert.equal(h.flow.rows.at(-1).value,0);assert.equal(calls2,3);
const bad=new Request('https://monitor.example/api/client-state-history?station=station-a&source=cvic&hours=99999');r=await mod.api(bad,syncEnv,{role:'client',clients:['castle']},new URL(bad.url));assert.equal(r.status,400);
globalThis.fetch=async()=>new Response('',{status:503});const failed=await mod.syncStateGauge(DB,'cvic');assert.equal(failed.status,'failed');assert.equal(saved.flow.length,2);assert.ok(health.last_success_at);
const fallback=await mod.readStoredState('cvic',48,DB);assert.equal(fallback.stage.rows[0].value,0.006);assert.equal(fallback.flow.rows.at(-1).value,0);assert.equal(fallback.stage.stored_fallback,true);
assert.match(code,/option value="48">48 hours/);assert.match(code,/Sync state data/);assert.match(code,/Raw gauge height · ft/);assert.match(code,/raw_gauge_height_ft','discharge_cfs/);
console.log('PASS stored-only history, manual authorization, incremental sync, real zero, per-stream failure and preserved history');
const vm=await import('node:vm');
const browser=await import('data:text/javascript;base64,'+Buffer.from(code+'\nexport {dashboard};').toString('base64'));
const script=[...browser.dashboard.matchAll(/<script(?:\s[^>]*)?>([\s\S]*?)<\/script>/g)].map(x=>x[1]).find(x=>x.includes('function appendStateHourlyTable'));
const functions=script.slice(script.indexOf('function stateHourlyRows'),script.indexOf('function externalInstrument'));
const node=(tag,cls,text)=>({tag,cls,textContent:text??'',children:[],append(...items){this.children.push(...items)}});
const context=vm.createContext({el:node,Date,Map});new vm.Script(script.match(/function waterFixed\([^\n]*/)[0]+'\n'+functions).runInContext(context);const root=node('div');context.appendStateHourlyTable(root,fallback,48);
assert.equal(root.children[0].open,true);const flat=n=>[n.textContent,...(n.children||[]).flatMap(flat)];const visible=flat(root);assert(visible.includes('0.00'));assert(visible.includes('0.01'));assert(visible.includes('Raw gauge height · ft'));assert(visible.includes('Discharge · cfs'));
console.log('PASS D1 fallback, real zero, and open raw table rendered in simulated DOM');
