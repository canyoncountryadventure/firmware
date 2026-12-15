// CCES Meshtastic Cloudflare pilot: authenticated outbound gateway protocol.
// This Worker is intentionally separate from existing lift-station Workers.
const json=(value,status=200)=>new Response(JSON.stringify(value),{status,headers:{"content-type":"application/json; charset=utf-8","cache-control":"no-store","x-content-type-options":"nosniff"}});
function authorized(request,secret){
  const supplied=request.headers.get("x-ingest-key")||"";
  // Use SHA-256 comparison to avoid an ordinary early-exit plain-text compare.
  return supplied.length>0&&secret.length>0&&supplied.length===secret.length&&crypto.subtle;
}
async function sameKey(given,expected){
  if(!given||!expected||given.length!==expected.length) return false;
  const enc=new TextEncoder();
  const [a,b]=await Promise.all([crypto.subtle.digest("SHA-256",enc.encode(given)),crypto.subtle.digest("SHA-256",enc.encode(expected))]);
  const A=new Uint8Array(a),B=new Uint8Array(b);let diff=0;for(let i=0;i<A.length;i++)diff|=A[i]^B[i];return diff===0;
}
async function signedManifest(secret,version,url,sha){
  const encoder=new TextEncoder();
  const key=await crypto.subtle.importKey("raw",encoder.encode(secret),{name:"HMAC",hash:"SHA-256"},false,["sign"]);
  const input=version+"\n"+url+"\n"+sha;
  const signature=await crypto.subtle.sign("HMAC",key,encoder.encode(input));
  return [...new Uint8Array(signature)].map(b=>b.toString(16).padStart(2,"0")).join("");
}
function v14ValidSlots(s) {
  const modes={1949224949:15,1695962694:2,1668198402:11,1252758033:13,1222051909:13,1683604927:29,1439303287:10,2004386937:9,2425602407:9,3044869407:9,1577197109:9,647393146:29,2650172798:9,4241345683:9,3943979587:8,3388602087:8};
  const mask=m=>m===0?1:m===1?2:m===2?3:m===3?1:m===4?4:m===5?5:m===6?7:m===7?8:m===8?16:0;
  if(!Array.isArray(s)||s.length!==4)return false;
  for(let i=0;i<4;i++){
    const x=s[i];if(!x||!Number.isInteger(x.node)||!Number.isInteger(x.interval_minutes)||!Number.isInteger(x.mode))return false;
    if(x.node===0){if(x.interval_minutes!==0||x.mode!==0)return false;continue;}
    const m=mask(x.mode);
    if(!m||!modes[x.node]||(modes[x.node]&m)!==m||(x.mode>=3&&x.mode<=6&&!([1949224949,1252758033,1222051909,1683604927,647393146].includes(x.node)||(x.node===1668198402&&x.mode===3)))||![15,30,45,60,180,360,720,1440].includes(x.interval_minutes))return false;
    for(let j=0;j<i;j++)if(s[j].node===x.node&&(mask(s[j].mode)&m))return false;
  }
  return true;
}
function v14Slots(s){return s.map(x=>({node:x.node,interval_minutes:x.interval_minutes,mode:x.mode}));}
function v14Control(c){
  if(!c)return null;
  let slots;try{slots=JSON.parse(c.slots_json)}catch{return null}
  if(!v14ValidSlots(slots))return null;
  return {revision:Number(c.schedule_revision),force_revision:Number(c.force_revision),slots,
          control_revision:Number(c.control_revision),verbose_diagnostics:!!c.verbose_diagnostics,preventive_reboot_hours:Number(c.preventive_reboot_hours)};
}
export {v14ValidSlots};
function v14Compact(d){
  if(d.firmware!=="HELTEC-GATEWAY-V14")return null;
  const uint=n=>Number.isInteger(n)&&n>=0&&n<=4294967295;
  const signed=n=>Number.isInteger(n)&&n>=-2147483648&&n<=2147483647;
  if(!/^[0-9a-f]{16}$/.test(d.boot_token)||!uint(d.boot)||!uint(d.uptime_seconds)||
     !uint(d.reset_reason_code)||d.reset_reason_code>=256||!d.heap||!["free","largest","minimum","psram"].every(k=>uint(d.heap[k]))||
     !uint(d.failure_sequence)||!["config_http","health_http","legacy_http","probe_http"].every(k=>signed(d[k]))||
     ![0,12,24,168].includes(d.preventive_reboot_hours)||typeof d.verbose_diagnostics!=="boolean")return null;
  return {boot_token:d.boot_token,boot:d.boot,reset_reason:d.reset_reason_code,heap:d.heap,
    failure_sequence:d.failure_sequence,config_http:d.config_http,health_http:d.health_http,legacy_http:d.legacy_http,probe_http:d.probe_http,
    preventive_reboot_hours:d.preventive_reboot_hours,verbose_diagnostics:d.verbose_diagnostics};
}
export function validTlsMemory(d){
  const uint=n=>Number.isInteger(n)&&n>=0&&n<=4294967295;
  const heap=a=>Array.isArray(a)&&a.length===4&&a.every(uint);
  const record=a=>a===null||(Array.isArray(a)&&a.length===25&&a.every((n,i)=>
    i>=6&&i<=8?Number.isInteger(n)&&n>=-2147483648&&n<=2147483647:uint(n))&&
    a[0]>0&&a[4]>=1&&a[4]<=6&&a[5]>=1&&a[5]<=5);
  return !!d&&d.schema===1&&uint(d.boot)&&d.boot>0&&uint(d.active)&&heap(d.baseline)&&
    Array.isArray(d.completed)&&d.completed.length===7&&d.completed.every(uint)&&
    Array.isArray(d.failed)&&d.failed.length===7&&d.failed.every(uint)&&
    record(d.first_failure)&&record(d.last_failure)&&Array.isArray(d.records)&&d.records.length<=6&&
    d.records.every(r=>r!==null&&record(r))&&JSON.stringify(d).length<=4096;
}
function validateWaterQuality(d){
  const uint=(v,max,min=0)=>Number.isInteger(v)&&v>=min&&v<=max;
  const nullable=(v,max,min=0)=>v===null||uint(v,max,min);
  return !!d&&d.protocol===1&&uint(d.state,3)&&typeof d.suspect==="boolean"&&
    uint(d.sequence,65535)&&uint(d.missed,65535)&&uint(d.offset,180)&&uint(d.total,180)&&
    nullable(d.peak_distance_mm,65534)&&nullable(d.peak_timestamp,4294967295,1)&&
    Array.isArray(d.points)&&d.points.length<=12&&d.offset<=d.total&&d.offset+d.points.length<=d.total&&
    (d.total===0?d.points.length===0&&d.offset===0:d.points.length>0)&&
    d.points.every(p=>p&&nullable(p.timestamp,4294967295,1)&&uint(p.distance_mm,65535,1)&&
      uint(p.spread_mm,65535)&&uint(p.mad_mm,p.spread_mm)&&uint(p.quality,1));
}
export default {
  async fetch(request,env,ctx){
    const url=new URL(request.url);
    if(url.pathname==="/healthz"&&request.method==="GET")
      return json({service:"cces-mesh-remote",status:"ready",schema:1});
    // Public dashboard: only Pack Creek pH and gateway receipt time, no MAC, keys, or other nodes.
    if(url.pathname==="/public/pack-creek-ph"&&request.method==="GET"){
      const hours=Number(url.searchParams.get("hours")||12);
      if(!Number.isInteger(hours)||hours<1||hours>8760)return json({error:"Invalid hours"},400);
      try{
        const where="FROM creek_observations WHERE node_num=1949224949 AND telemetry_type='mx2501' AND json_type(metrics,'$.ph') IN ('integer','real')";
        const rows=await env.WATERSHED_DB.prepare("SELECT received_at,json_extract(metrics,'$.ph') AS ph "+where+" AND received_at>=? ORDER BY received_at DESC,source_id DESC LIMIT 20000").bind(new Date(Date.now()-hours*3600000).toISOString()).all();
        const latest=await env.WATERSHED_DB.prepare("SELECT received_at,json_extract(metrics,'$.ph') AS ph "+where+" ORDER BY received_at DESC,source_id DESC LIMIT 1").first();
        const iso=r=>({received_at:new Date(r.received_at).toISOString(),ph:r.ph});
        return new Response(JSON.stringify({ok:true,latest:latest?iso(latest):null,readings:rows.results.map(iso).reverse(),truncated:rows.results.length===20000}),{headers:{"content-type":"application/json; charset=utf-8","cache-control":"public, max-age=60","x-content-type-options":"nosniff"}});
      }catch{return json({error:"pH unavailable"},503);}
    }
    // Immutable opaque download link; the URL token is 256 bits of entropy.
    // Only signed, SHA-pinned firmware manifests point gateways to this file.
    const fwMatch=url.pathname.match(/^\/v10\/firmware\/([a-f0-9]{64})$/);
    if(fwMatch&&request.method==="GET"){
      if(!env.FW_BIN)return json({error:"firmware storage unavailable"},503);
      const bytes=await env.FW_BIN.get("heltec-v10/"+fwMatch[1],"arrayBuffer");
      if(!bytes)return json({error:"firmware not found"},404);
      if(bytes.byteLength<4096||new Uint8Array(bytes)[0]!==0xe9)return json({error:"invalid firmware object"},500);
      return new Response(bytes,{status:200,headers:{"content-type":"application/octet-stream","content-length":String(bytes.byteLength),"cache-control":"no-store","x-content-type-options":"nosniff"}});
    }
    if(!await sameKey(request.headers.get("x-ingest-key")||"",env.GATEWAY_KEY||""))
      return json({error:"unauthorized"},401);
    try{
      if(url.pathname==="/v10/config"&&request.method==="GET"){
        const [stations,gate,dm]=await Promise.all([
          env.DB.prepare("SELECT node_num,node_id,long_name,sensor_type,report_interval_minutes FROM mesh_stations WHERE enabled=1 ORDER BY node_num LIMIT 24").all(),
          env.DB.prepare("SELECT version,ota_enabled,ota_version,ota_url,ota_sha256 FROM mesh_gateway_config WHERE gateway_id='heltec-moab'").first(),
          env.DB.prepare("SELECT node_num,enabled,interval_minutes FROM mesh_gateway_dm_overrides ORDER BY node_num LIMIT 16").all()
        ]);
        if(!gate) return json({error:"config missing"},503);
        const candidate={enabled:!!gate.ota_enabled,version:String(gate.ota_version||""),url:String(gate.ota_url||""),sha256:String(gate.ota_sha256||"").toLowerCase(),signature:""};
        if(candidate.enabled&&(/^https:\/\/(raw\.githubusercontent\.com|github\.com)\//.test(candidate.url)||/^https:\/\/cces-mesh-remote\.raspy-lake-a7f4\.workers\.dev\/v10\/firmware\/[a-f0-9]{64}$/.test(candidate.url))&&/^[0-9a-f]{64}$/.test(candidate.sha256)&&candidate.version.length<90){
          candidate.signature=await signedManifest(env.GATEWAY_KEY,candidate.version,candidate.url,candidate.sha256);
        }else candidate.enabled=false;
        let extra={};
        if(request.headers.get("x-cca-gateway-version")==="14"){
          const control=v14Control(await env.DB.prepare("SELECT * FROM mesh_gateway_v14_controls WHERE gateway_id='heltec-moab'").first());
          if(!control)return json({error:"V14 controls missing"},503);
          extra={verbose_diagnostics:control.verbose_diagnostics,preventive_reboot_hours:control.preventive_reboot_hours};
          const advanced=control.slots.some(x=>x.mode>=7||[1668198402,1222051909,3943979587,3388602087].includes(x.node));
          // A rollback gateway must still receive configuration/OTA, but never an incompatible schedule.
          if(!advanced||request.headers.get('x-cca-poll-protocol')==='21')extra.scheduled={revision:control.revision,force_revision:control.force_revision,slots:control.slots};
        }
        return json({gateway:"heltec-moab",version:Number(gate.version),poll_seconds:300,...extra,
          nodes:(stations.results||[]).map(s=>({id:Number(s.node_num),name:s.long_name,sensor_type:Number(s.sensor_type),destination:"cloudflare"})),
          auto_dm:(dm.results||[]).map(s=>({id:Number(s.node_num),enabled:!!s.enabled,interval_minutes:Number(s.interval_minutes)})),
          ota:candidate});
      }
      if(url.pathname==="/v10/ingest"&&request.method==="POST"){
        const length=Number(request.headers.get("content-length")||0);
        if(length>8192) return json({error:"payload too large"},413);
        const raw=await request.text();
        if(raw.length>8192) return json({error:"payload too large"},413);
        let p;try{p=JSON.parse(raw)}catch{return json({error:"bad json"},400)}
        const id=Number(p.from),packet=Number(p.packet_id),data=p.payload||{};
        if(p.type==="mx2501"){
          const uint=(n,max)=>Number.isInteger(n)&&n>=0&&n<=max;
          const range=(n,min,max)=>typeof n==="number"&&Number.isFinite(n)&&n>=min&&n<=max;
          const mac=typeof data.logger_mac==="string"?data.logger_mac.toUpperCase():"";
          if(!uint(p.from,4294967295)||!p.from||!uint(p.packet_id,4294967295)||!p.packet_id||data.protocol!==1||data.logger_model!=="MX2501"||!/^([0-9A-F]{2}:){5}[0-9A-F]{2}$/.test(mac)||!uint(data.sequence,65535)||!range(data.ph,0,14)||!range(data.temperature_c,-20,60)||!range(data.electrode_mv,-512,512))return json({error:"invalid PH1 telemetry"},400);
          const source=await env.DB.prepare("SELECT 1 AS ok FROM mesh_ph_sources WHERE node_num=? AND logger_mac=? AND enabled=1").bind(id,mac).first();
          if(!source)return json({error:"unregistered pH logger"},403);
          const ts=uint(p.timestamp,4294967295)&&p.timestamp>0?p.timestamp:null;
          await env.DB.prepare("INSERT INTO mesh_ph_observations(node_num,packet_id,gateway_timestamp,sequence,logger_mac,ph,temperature_c,electrode_mv,raw_payload) VALUES (?,?,?,?,?,?,?,?,?) ON CONFLICT(node_num,packet_id) DO NOTHING").bind(id,packet,ts,data.sequence,mac,data.ph,data.temperature_c,data.electrode_mv,raw).run();

          return json({ok:true,node_num:id,protocol:1});
        }
        if(!Number.isInteger(id)||id<=0||!Number.isInteger(packet)||packet<=0||!["water_distance","device","telemetry","water_quality"].includes(p.type))
          return json({error:"bad telemetry identity/type"},400);
        const station=await env.DB.prepare(p.type==="water_quality"?"SELECT s.sensor_type FROM mesh_stations s WHERE s.node_num=? AND (s.enabled=1 OR EXISTS(SELECT 1 FROM mesh_quality_legacy_sources q WHERE q.node_num=s.node_num AND q.enabled=1))":"SELECT sensor_type FROM mesh_stations WHERE node_num=? AND enabled=1").bind(id).first();
        if(!station)return json({error:"unregistered node"},403);
        if(p.type==="water_quality"){
          if(id>4294967295||packet>4294967295||!validateWaterQuality(data))return json({error:"invalid DQ1 telemetry"},400);
          const points=data.points.map(p=>({timestamp:p.timestamp,distance_mm:p.distance_mm,spread_mm:p.spread_mm,mad_mm:p.mad_mm,quality:p.quality}));
          await env.DB.prepare("INSERT INTO mesh_quality_packets(node_num,packet_id,sequence,state,suspect,missed,point_offset,total_points,peak_distance_mm,peak_timestamp,points_json) VALUES (?,?,?,?,?,?,?,?,?,?,?) ON CONFLICT(node_num,packet_id) DO NOTHING")
            .bind(id,packet,data.sequence,data.state,data.suspect?1:0,data.missed,data.offset,data.total,data.peak_distance_mm,data.peak_timestamp,JSON.stringify(points)).run();
          return json({ok:true,node_num:id,protocol:1});
        }
        if(p.type==="water_distance"){
          if(Number(data.sensor_type)!==Number(station.sensor_type))return json({error:"sensor type mismatch"},400);
          const valid=data.distance_valid===true;
          const calibrated=valid&&data.stage_calibrated===true&&Number.isInteger(data.stage_mm);
          const mm=valid&&Number.isInteger(data.distance_mm)&&data.distance_mm>=0&&data.distance_mm<=100000?data.distance_mm:null;
          if(valid&&mm===null)return json({error:"bad distance"},400);
          const seq=Number.isInteger(data.sequence)?data.sequence:null;
          const ts=Number.isInteger(data.sensor_timestamp)?data.sensor_timestamp:null;
          await env.DB.prepare("INSERT INTO mesh_observations(node_num,packet_id,sensor_type,sensor_timestamp,sequence,distance_valid,stage_calibrated,distance_mm,stage_mm,raw_payload) VALUES (?,?,?,?,?,?,?,?,?,?) ON CONFLICT(node_num,packet_id) DO NOTHING")
          .bind(id,packet,Number(station.sensor_type),ts,seq,valid?1:0,calibrated?1:0,mm,calibrated?data.stage_mm:null,raw.slice(0,4096)).run();
        }else{
          const pct=Number(data.battery_level??data.battery_percent);
          const volts=Number(data.voltage??data.battery_voltage);
          await env.DB.prepare("INSERT INTO mesh_device_telemetry(node_num,packet_id,battery_percent,battery_voltage,uptime_seconds,raw_payload) VALUES (?,?,?,?,?,?) ON CONFLICT(node_num,packet_id) DO NOTHING")
          .bind(id,packet,Number.isFinite(pct)&&pct>=0&&pct<=100?pct:null,Number.isFinite(volts)&&volts>=0&&volts<=100?volts:null,Number.isFinite(Number(data.uptime_seconds))?Number(data.uptime_seconds):null,raw.slice(0,4096)).run();
        }
        await env.DB.prepare("UPDATE mesh_stations SET last_received_at=CURRENT_TIMESTAMP WHERE node_num=?").bind(id).run();
        return json({ok:true,node_num:id});
      }
      if(url.pathname==="/v10/health"&&request.method==="POST"){
        const raw=await request.text();if(raw.length>8192)return json({error:"too large"},413);
        const d=JSON.parse(raw),uptime=Number(d.uptime_seconds),queue=Number(d.queue_depth),status=Number(d.last_http_status),ver=Number(d.config_version);
        const note=String(d.note||"").slice(0,300);
        const compact=v14Compact(d),v14=d.firmware==="HELTEC-GATEWAY-V14";
        if(v14&&!compact)return json({error:"invalid V14 compact health"},400);
        const basic=["heltec-moab",String(d.firmware||"").slice(0,90),Number.isFinite(uptime)?uptime:null,Number.isFinite(queue)?queue:null,Number.isFinite(status)?status:null,Number.isFinite(ver)?ver:null,note];
        if(v14)await env.DB.prepare("INSERT INTO mesh_gateway_health(gateway_id,firmware,uptime_seconds,queue_depth,last_http_status,config_version,note,v14_json) VALUES (?,?,?,?,?,?,?,?)")
          .bind(...basic,JSON.stringify(compact)).run();
        else await env.DB.prepare("INSERT INTO mesh_gateway_health(gateway_id,firmware,uptime_seconds,queue_depth,last_http_status,config_version,note) VALUES (?,?,?,?,?,?,?)").bind(...basic).run();
        let traceAccepted=false,resetAccepted=false;
        // Optional V12+ effective auto-DM snapshot, authenticated with the same
        // gateway ingest secret as health. V11 continues posting health unchanged.
        // Incomplete/malformed snapshots never block remote-OTA boot confirmation.
        // Retain last boot reset reason from ESP32 diagnostics; V11 omits these.
        if(typeof d.reset_diagnostic==="string"&&d.reset_diagnostic.startsWith("HELTEC V4 DIAG")&&d.reset_diagnostic.length<=650&&
           Number.isInteger(d.reset_reason_code)&&d.reset_reason_code>=0&&d.reset_reason_code<256){
          try{
            const args=[String(d.firmware||"").slice(0,90),Number.isFinite(uptime)?uptime:null,d.reset_reason_code,d.reset_diagnostic];
            if(v14)await env.DB.prepare("INSERT OR IGNORE INTO mesh_gateway_reset_diag(gateway_id,firmware,uptime_seconds,reset_reason,detail,boot_token) VALUES ('heltec-moab',?,?,?,?,?)").bind(...args,compact.boot_token).run();
            else await env.DB.prepare("INSERT INTO mesh_gateway_reset_diag(gateway_id,firmware,uptime_seconds,reset_reason,detail) VALUES ('heltec-moab',?,?,?,?)").bind(...args).run();
            resetAccepted=true;
          }catch(_ignored){console.warn("Reset diagnostics storage unavailable")}
        }
        if(validTlsMemory(d.tls_memory)){
          try{
            const args=[String(d.firmware||"").slice(0,90),Number.isFinite(uptime)?uptime:null,d.tls_memory.boot,JSON.stringify(d.tls_memory)];
            if(v14){
              if(typeof d.trace_key!=="string"||!d.trace_key.startsWith(compact.boot_token+":")||!/^[0-9a-f]{16}:[0-9]{1,10}:[0-9]{1,10}$/.test(d.trace_key)||d.tls_memory.boot!==compact.boot)throw Error("invalid trace identity");
              await env.DB.prepare("INSERT OR IGNORE INTO mesh_gateway_tls_diag(gateway_id,firmware,uptime_seconds,boot,diagnostic_json,trace_key) VALUES ('heltec-moab',?,?,?,?,?)").bind(...args,d.trace_key).run();
            }else await env.DB.prepare("INSERT INTO mesh_gateway_tls_diag(gateway_id,firmware,uptime_seconds,boot,diagnostic_json) VALUES ('heltec-moab',?,?,?,?)").bind(...args).run();
            traceAccepted=true;
          }catch(_ignored){console.warn("TLS memory diagnostics storage unavailable")}
        }
        const dm=d.auto_dm_state;
        if(dm&&typeof dm==="object"){
          const allowed=new Set([1222051909,1949224949,1695962694,1668198402,1252758033,1683604927,1439303287,2004386937,2425602407,3044869407,1577197109,647393146,2650172798,4241345683]);
          const cadence=new Set([15,30,45,60,360,720,1440]);
          const validTiming=(dm.schema===1&&Number(dm.minimum_missing_minutes)===60)||
            (dm.schema===2&&dm.minimum_missing_minutes===null&&dm.trigger==="missed_tx"&&dm.clock_aligned===false);
          const valid=validTiming&&typeof dm.global_enabled==="boolean"&&
            typeof dm.clock_synchronized==="boolean"&&Array.isArray(dm.watches)&&(dm.poll_protocol===21?[17,18].includes(dm.watches.length):[11,12,14].includes(dm.watches.length))&&
            Array.isArray(dm.configured_polls)&&dm.configured_polls.length<=4&&
            dm.watches.every(w=>allowed.has(w.node)&&Number.isInteger(w.kind)&&w.kind>=0&&w.kind<=3&&
              typeof w.enabled==="boolean"&&cadence.has(w.interval_minutes)&&typeof w.custom_interval==="boolean"&&
              (w.last_auto_age_seconds===null||(Number.isInteger(w.last_auto_age_seconds)&&w.last_auto_age_seconds>=0))&&
              (w.last_request_age_seconds===null||(Number.isInteger(w.last_request_age_seconds)&&w.last_request_age_seconds>=0)))&&
            dm.configured_polls.every(x=>Number.isInteger(x.node)&&x.node>=0&&x.node<=4294967295&&
              Number.isInteger(x.interval_minutes)&&x.interval_minutes>=0&&x.interval_minutes<=1440&&
              Number.isInteger(x.mode)&&x.mode>=0&&x.mode<=(dm.poll_protocol===21?8:6));
          const validScheduled=!v14||(v14ValidSlots(dm.configured_polls)&&Number.isInteger(dm.schedule_revision)&&dm.schedule_revision>=0&&dm.schedule_revision<=4294967295&&typeof dm.schedule_dirty==="boolean"&&typeof dm.schedule_conflict==="boolean"&&typeof dm.schedule_storage_error==="boolean");
          const snapshot=valid&&validScheduled?JSON.stringify(dm):"";
          if(valid&&validScheduled&&snapshot.length<=6000){
            try {
              await env.DB.prepare("INSERT INTO mesh_gateway_dm_state(gateway_id,reported_at,firmware,config_version,snapshot_json) VALUES ('heltec-moab',CURRENT_TIMESTAMP,?,?,?) ON CONFLICT(gateway_id) DO UPDATE SET reported_at=CURRENT_TIMESTAMP,firmware=excluded.firmware,config_version=excluded.config_version,snapshot_json=excluded.snapshot_json")
                .bind(String(d.firmware||"").slice(0,90),Number.isInteger(ver)?ver:0,snapshot).run();
              // Local radio edits are compare-and-swap against the schedule revision.
              // A simultaneous cloud edit wins neither silently: the device reports a conflict.
              if(v14&&dm.schedule_dirty&&!dm.schedule_storage_error){
                const slots=JSON.stringify(v14Slots(dm.configured_polls));
                await env.DB.prepare("UPDATE mesh_gateway_v14_controls SET slots_json=?,schedule_revision=schedule_revision+1,force_revision=0,updated_at=CURRENT_TIMESTAMP WHERE gateway_id='heltec-moab' AND schedule_revision=? AND slots_json<>?").bind(slots,dm.schedule_revision,slots).run();
              }
            }catch(_ignored){console.warn("Optional auto-DM snapshot storage failed")}
          }
        }
        // Close the release authorization only after a matching installed image
        // boots far enough to authenticate and post its first cloud heartbeat.
        const verified=note.match(/^remote-ota: loader_ready=1,phase=(3|4),attempts=0,applied=([a-zA-Z0-9._-]{3,63})(?:,|$)/);
        if(verified){
          const done=await env.DB.prepare("UPDATE mesh_gateway_config SET ota_enabled=0,version=version+1,updated_at=CURRENT_TIMESTAMP WHERE gateway_id='heltec-moab' AND ota_enabled=1 AND ota_version=? RETURNING version").bind(verified[2]).first();
          if(done){
            const release=await env.DB.prepare("SELECT id FROM mesh_firmware_releases WHERE gateway_id='heltec-moab' AND version=?").bind(verified[2]).first();
            await env.DB.prepare("INSERT INTO mesh_firmware_actions(id,gateway_id,action,release_id,config_version,actor_email,note) VALUES (?,'heltec-moab','verified-boot',?,?,?,?)")
              .bind(crypto.randomUUID(),release?.id||null,done.version,'gateway','Gateway boot confirmed; OTA authorization disabled').run();
          }
        }

        return json({ok:true,trace_accepted:traceAccepted&&resetAccepted});
      }
      return json({error:"not found"},404);
    }catch(e){return json({error:"internal error"},500)}
  }
};
