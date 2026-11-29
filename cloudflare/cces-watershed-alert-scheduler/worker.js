// Dedicated scheduler only: no public API, telemetry ingestion, or client data.
const URL='https://meshtastic-ecru.vercel.app/api/watershed-heartbeat';
async function record(env,status,http,checked,created,dispatched){
 await env.DB.prepare("INSERT INTO watershed_scheduler_health(id,checked_at,status,http_status,rules_checked,alerts_created,emails_dispatched,last_success_at) VALUES(1,datetime('now'),?,?,?,?,?,CASE WHEN ?='ok' THEN datetime('now') ELSE NULL END) ON CONFLICT(id) DO UPDATE SET checked_at=excluded.checked_at,status=excluded.status,http_status=excluded.http_status,rules_checked=excluded.rules_checked,alerts_created=excluded.alerts_created,emails_dispatched=excluded.emails_dispatched,last_success_at=COALESCE(excluded.last_success_at,watershed_scheduler_health.last_success_at)").bind(status,http,checked,created,dispatched,status).run();
}
export async function check(env){
 let http=null;
 try{
  if(!env.SCHEDULER_SECRET||env.SCHEDULER_SECRET.length<32)throw Error('missing secret');
  const response=await fetch(URL,{headers:{Authorization:'Bearer '+env.SCHEDULER_SECRET,Accept:'application/json'},redirect:'error',signal:AbortSignal.timeout(40000)});
  http=response.status;const data=await response.json();
  if(!response.ok||data.ok!==true||data.configured!==true||!Number.isInteger(data.checked))throw Error('upstream check failed');
  await record(env,'ok',http,data.checked,Number(data.created||0),Number(data.dispatched||0));
  return {ok:true,checked:data.checked,created:Number(data.created||0),dispatched:Number(data.dispatched||0)};
 }catch(e){await record(env,'failed',http,null,null,null);throw Error('Watershed scheduled alert check failed (HTTP '+(http??'unavailable')+')')}
}
export default {async fetch(){return new Response('Not found',{status:404})},async scheduled(_controller,env,ctx){ctx.waitUntil(check(env))}};
