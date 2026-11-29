// Private scheduled Worker. Never exposes an HTTP operation or forwards credentials on redirects.
const URL='https://meshtastic-ecru.vercel.app/api/watershed-heartbeat';
async function record(env,result){
 const {status,http,checked,created,dispatched,stage,kind,duration}=result;
 await env.DB.prepare("INSERT INTO watershed_scheduler_health(id,checked_at,status,http_status,rules_checked,alerts_created,emails_dispatched,last_success_at,error_stage,error_kind,duration_ms,consecutive_successes) VALUES(1,datetime('now'),?,?,?,?,?,CASE WHEN ?='ok' THEN datetime('now') ELSE NULL END,?,?,?,CASE WHEN ?='ok' THEN 1 ELSE 0 END) ON CONFLICT(id) DO UPDATE SET checked_at=excluded.checked_at,status=excluded.status,http_status=excluded.http_status,rules_checked=excluded.rules_checked,alerts_created=excluded.alerts_created,emails_dispatched=excluded.emails_dispatched,last_success_at=COALESCE(excluded.last_success_at,watershed_scheduler_health.last_success_at),error_stage=excluded.error_stage,error_kind=excluded.error_kind,duration_ms=excluded.duration_ms,consecutive_successes=CASE WHEN excluded.status='ok' THEN watershed_scheduler_health.consecutive_successes+1 ELSE 0 END").bind(status,http,checked,created,dispatched,status,stage,kind,duration,status).run();
}
export async function check(env,fetcher=fetch){
 const start=Date.now();
 let http=null,stage='configuration',kind=null;
 try{
  if(!env.SCHEDULER_SECRET||env.SCHEDULER_SECRET.length<32){kind='missing_secret';throw Error('configuration')}
  stage='connect';
  let response;
  for(let attempt=0;attempt<2;attempt++){
   try{
    response=await fetcher(URL,{method:'GET',headers:{Authorization:'Bearer '+env.SCHEDULER_SECRET,Accept:'application/json','User-Agent':'CCES-Watershed-Scheduler/2.0','Cache-Control':'no-cache'},redirect:'manual',signal:AbortSignal.timeout(12000)});
    break;
   }catch(e){kind=e?.name==='TimeoutError'||e?.name==='AbortError'?'timeout':e?.name==='TypeError'?'network_error':'fetch_error';if(attempt===1)throw e}
  }
  http=response.status;stage='http';
  if(!response.ok){kind=http>=300&&http<400?'unexpected_redirect':'http_'+http;throw Error('upstream HTTP')}
  stage='response';
  const data=await response.json();
  if(data.ok!==true||data.configured!==true||!Number.isInteger(data.checked)){kind='invalid_or_unconfigured_response';throw Error('invalid response')}
  const result={status:'ok',http,checked:data.checked,created:Number(data.created||0),dispatched:Number(data.dispatched||0),stage:null,kind:null,duration:Date.now()-start};
  stage='health_record';
  await record(env,result);
  console.log(JSON.stringify({event:'watershed_scheduler',...result}));
  return {ok:true,checked:result.checked,created:result.created,dispatched:result.dispatched};
 }catch(e){
  const result={status:'failed',http,checked:null,created:null,dispatched:null,stage,kind:kind||'unexpected_error',duration:Date.now()-start};
  await record(env,result);
  console.error(JSON.stringify({event:'watershed_scheduler',...result}));
  throw Error('Watershed scheduler '+result.stage+': '+result.kind);
 }
}
export default {async fetch(){return new Response('Not found',{status:404})},async scheduled(_controller,env){await check(env)}};
