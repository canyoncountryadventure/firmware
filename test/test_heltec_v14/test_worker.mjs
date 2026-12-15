import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {webcrypto} from 'node:crypto';
if(!globalThis.crypto)globalThis.crypto=webcrypto;
const source=readFileSync('cloudflare/cces-mesh-remote/worker.js','utf8');
const {default:worker,v14ValidSlots}=await import('data:text/javascript;base64,'+Buffer.from(source).toString('base64'));
const off=()=>({node:0,interval_minutes:0,mode:0});
const slots=[off(),off(),off(),off()];
assert(v14ValidSlots(slots));
for(const mode of [0,3,4,5,7])assert(!v14ValidSlots([{node:1252758033,interval_minutes:60,mode},off(),off(),off()]));
assert(v14ValidSlots([{node:1222051909,interval_minutes:60,mode:5},off(),off(),off()]));
assert(!v14ValidSlots([{node:1222051909,interval_minutes:60,mode:1},off(),off(),off()]));
for(const mode of [0,3,4,5]){const candidate=[{node:647393146,interval_minutes:60,mode},{node:0,interval_minutes:0,mode:0},{node:0,interval_minutes:0,mode:0},{node:0,interval_minutes:0,mode:0}];assert(v14ValidSlots(candidate));}
for(const mode of [1,2,6]){const candidate=[{node:647393146,interval_minutes:60,mode},{node:0,interval_minutes:0,mode:0},{node:0,interval_minutes:0,mode:0},{node:0,interval_minutes:0,mode:0}];assert(!v14ValidSlots(candidate));}
slots[0]={node:1949224949,interval_minutes:180,mode:2};
assert(v14ValidSlots(slots));
slots[1]={node:1949224949,interval_minutes:60,mode:1};assert(!v14ValidSlots(slots));
slots[1]={node:1695962694,interval_minutes:60,mode:0};assert(!v14ValidSlots(slots));
slots[1]={node:1695962694,interval_minutes:60,mode:1};assert(v14ValidSlots(slots));
const calls=[];
const DB={prepare(sql){let args=[];return {bind(...a){args=a;return this},async run(){calls.push({sql,args});return {meta:{changes:1}}},async first(){calls.push({sql,args});if(sql.includes('mesh_gateway_v14_controls'))return {schedule_revision:1,force_revision:0,slots_json:JSON.stringify(slots),control_revision:1,verbose_diagnostics:0,preventive_reboot_hours:12};if(sql.includes('SELECT version,ota_enabled'))return {version:25,ota_enabled:0};return null},async all(){calls.push({sql,args});return {results:[]}}}}};
const key='test-gateway-key';
const auth={'x-ingest-key':key};
const env={DB,GATEWAY_KEY:key};
let response=await worker.fetch(new Request('https://example.invalid/v10/config',{headers:{...auth,'x-cca-gateway-version':'14'}}),env);
assert.equal(response.status,200);assert.deepEqual((await response.json()).scheduled.slots,slots);
response=await worker.fetch(new Request('https://example.invalid/v10/config',{headers:auth}),env);
assert.equal(response.status,200);assert.equal((await response.json()).scheduled,undefined);
const compact={firmware:'HELTEC-GATEWAY-V14',boot:65,boot_token:'0123456789abcdef',uptime_seconds:900,queue_depth:0,last_http_status:201,config_version:25,note:'test',reset_reason_code:3,heap:{free:52000,largest:40000,minimum:41000,psram:1900000},failure_sequence:2,config_http:200,health_http:200,legacy_http:201,probe_http:0,preventive_reboot_hours:12,verbose_diagnostics:false};
const req=d=>new Request('https://example.invalid/v10/health',{method:'POST',headers:auth,body:JSON.stringify(d)});
assert.equal((await worker.fetch(req(compact),env)).status,200);
assert(calls.some(x=>x.sql.includes('v14_json')));
assert.equal((await worker.fetch(req({...compact,boot_token:'bad'}),env)).status,400);
const watches=[[1949224949,0],[1949224949,1],[1695962694,0],[1683604927,1],[2004386937,1],[2425602407,2],[3044869407,2],[1577197109,2],[647393146,2],[2650172798,2],[4241345683,2]].map(([node,kind])=>({node,kind,enabled:false,interval_minutes:60,custom_interval:false,last_auto_age_seconds:null,last_request_age_seconds:null}));
const dm={schema:1,global_enabled:true,minimum_missing_minutes:60,clock_synchronized:true,watches,configured_polls:slots,schedule_revision:1,schedule_dirty:true,schedule_conflict:false,schedule_storage_error:false};
assert.equal((await worker.fetch(req({...compact,auto_dm_state:dm}),env)).status,200);
assert(calls.some(x=>x.sql.includes('SET slots_json=?')&&x.args[1]===1));
const stores=()=>calls.filter(x=>x.sql.includes('INSERT INTO mesh_gateway_dm_state')).length;
const before=stores();
const relative={...dm,schema:2,minimum_missing_minutes:null,trigger:'missed_tx',clock_aligned:false,clock_synchronized:false};
assert.equal((await worker.fetch(req({...compact,auto_dm_state:relative}),env)).status,200);
assert.equal(stores(),before+1);
assert.equal(JSON.parse(calls.filter(x=>x.sql.includes('INSERT INTO mesh_gateway_dm_state')).at(-1).args[2]).trigger,'missed_tx');
const extended={...relative,watches:[
 ...watches.map(w=>w.node===1683604927?{...w,node:1222051909}:w),
 {...watches[3],node:1683604927,kind:1},
 {...watches[3],node:1222051909,kind:3,enabled:true},
 {...watches[3],node:1439303287,kind:0,enabled:false}
]};
const beforeExtended=stores();
assert.equal((await worker.fetch(req({...compact,auto_dm_state:extended}),env)).status,200);
assert.equal(stores(),beforeExtended+1);
const observed=JSON.parse(calls.filter(x=>x.sql.includes('INSERT INTO mesh_gateway_dm_state')).at(-1).args[2]);
assert.equal(observed.watches.length,14);
assert(observed.watches.some(w=>w.node===1222051909&&w.kind===3&&w.enabled));
assert(observed.watches.some(w=>w.node===1439303287&&w.kind===0&&!w.enabled));
for(const bad of [{...relative,clock_aligned:true},{...relative,trigger:'hourly'},{...relative,minimum_missing_minutes:60},{...relative,schema:3}]) {
  const count=stores();
  assert.equal((await worker.fetch(req({...compact,auto_dm_state:bad}),env)).status,200);
  assert.equal(stores(),count);
}
const trace={schema:1,boot:65,active:0,baseline:[52000,40000,41000,1900000],completed:[0,0,0,0,0,0,0],failed:[0,0,0,0,0,0,0],first_failure:null,last_failure:null,records:[]};
response=await worker.fetch(req({...compact,reset_diagnostic:'HELTEC V4 DIAG | Boots:65',tls_memory:trace,trace_key:'0123456789abcdef:0:2'}),env);
assert.equal(response.status,200);assert.equal((await response.json()).trace_accepted,true);
assert(calls.some(x=>x.sql.includes('INSERT OR IGNORE INTO mesh_gateway_tls_diag')));
assert(calls.some(x=>x.sql.includes('INSERT OR IGNORE INTO mesh_gateway_reset_diag')));
console.log('PASS V14 authenticated health, independent schedule CAS, legacy config, trace acknowledgement');

const v21={...extended,poll_protocol:21,watches:[...extended.watches.map(w=>w.node===1695962694?{...w,node:1668198402}:w.node===647393146?{...w,kind:1}:w),...[647393146,1949224949,1683604927].map(node=>({...watches[3],node,kind:3}))],configured_polls:[{node:647393146,interval_minutes:60,mode:7},off(),off(),off()]};
const count21=stores();assert.equal((await worker.fetch(req({...compact,auto_dm_state:v21}),env)).status,200);assert.equal(stores(),count21+1);
assert(v14ValidSlots(v21.configured_polls));assert(v14ValidSlots([{node:1668198402,interval_minutes:60,mode:1},off(),off(),off()]));
assert(!v14ValidSlots([{node:1668198402,interval_minutes:60,mode:4},off(),off(),off()]));

const southV21={...v21,watches:[...v21.watches,{...watches[3],node:1668198402,kind:1,enabled:true}]};
const countSouth=stores();assert.equal((await worker.fetch(req({...compact,auto_dm_state:southV21}),env)).status,200);assert.equal(stores(),countSouth+1);
assert(v14ValidSlots([{node:1668198402,interval_minutes:60,mode:3},off(),off(),off()]));
