import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import {webcrypto} from 'node:crypto';
if(!globalThis.crypto)globalThis.crypto=webcrypto;
const load=async(path)=>import('data:text/javascript;base64,'+Buffer.from(readFileSync(path,'utf8')+'\nexport {stationProfile,storedProfile,stationMeasurements,ingest,hash};').toString('base64'));
const dash=await load('cloudflare/cces-monitor/worker-workspaces.js');
const ing=await load('cloudflare/cces-monitor/worker-ingest-profiles.js');
const input={category:'Water',model:'HOBO',connection:'BLE',notes:'',alarm_enabled:false,pump_enabled:false,channels:[{key:'temp_f',label:'Temperature',kind:'number',unit:'°F'},{key:'running',label:'Run',kind:'boolean',unit:''},{key:'note',label:'Text',kind:'text',unit:''}]};
const p=dash.stationProfile(input);
assert.deepEqual(ing.stationProfile(input),p);
assert.deepEqual(JSON.parse(ing.stationMeasurements({temp_f:43,running:false,note:'OK'},p)),{temp_f:43,running:false,note:'OK'});
for(const bad of [{temp_f:'43'},{running:1},{unknown:1},{note:8},JSON.parse('{"__proto__":1}')])assert.throws(()=>ing.stationMeasurements(bad,p));
assert.throws(()=>dash.stationProfile({...input,channels:[input.channels[0],input.channels[0]]}));
assert.throws(()=>dash.stationProfile({...input,alarm_enabled:false,pump_enabled:true}));
assert.throws(()=>dash.stationProfile({...input,channels:[]}));
assert.equal(ing.stationMeasurements(null,null),null);
const tok='A'.repeat(40),tokenHash=await ing.hash(tok);
async function report(profile,packet){
 let inserted,updates=0;
 const env={DB:{
   prepare(sql){
     return {
       bind(...args){
         return {
           first:async()=>sql.startsWith('SELECT id,client_id,token_hash')?{id:'station',client_id:'client',token_hash:tokenHash,profile_json:profile?JSON.stringify(profile):null}:null,
           run:async()=>{
             if(sql.startsWith('INSERT OR IGNORE INTO readings'))inserted=args;
             if(sql.startsWith('UPDATE stations'))updates++;
             return {meta:{changes:1}};
           }
         };
       }
     };
   }
 }};

 // Use an old observation so alert side effects are deliberately not invoked by this test.
 const request=new Request('https://example.com/api/ingest/station',{method:'POST',headers:{Authorization:'Bearer '+tok,'Content-Type':'application/json'},body:JSON.stringify({message_id:'sample_001',observed_at:'2020-01-01T00:00:00Z',...packet})});
 const response=await ing.ingest(request,env,'station');return {status:response.status,body:await response.json(),inserted,updates}
}
let r=await report(p,{measurements:{temp_f:43,running:false}});assert.equal(r.status,200);assert.equal(r.inserted[5],0);assert.equal(r.inserted[10],'{"temp_f":43,"running":false}');
r=await report(null,{alarm:false,level:2,battery:12});assert.equal(r.status,200);assert.equal(r.inserted[5],0);assert.equal(r.inserted[6],2);assert.equal(r.inserted[7],12);assert.equal(r.inserted[10],null);
r=await report(null,{level:2});assert.equal(r.status,400);
r=await report({...p,alarm_enabled:true},{measurements:{temp_f:43}});assert.equal(r.status,400);
r=await report(p,{measurements:{temp_f:'bad'}});assert.equal(r.status,400);
r=await report(p,{alarm:true,measurements:{temp_f:43}});assert.equal(r.status,400);
console.log('PASS station profiles, channel validation, legacy ingress and custom packet persistence');
