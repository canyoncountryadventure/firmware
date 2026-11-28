import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import vm from 'node:vm';
const code=readFileSync('cloudflare/cces-monitor/worker-v14.js','utf8');
// Parse both the Worker module and embedded client script; no external runtime or live requests.
await import('data:text/javascript;base64,'+Buffer.from(code).toString('base64'));
const prefix=code.indexOf('const dashboard = `'),end=code.indexOf('`;\n',prefix);
assert(prefix>=0&&end>prefix);
const html=vm.runInNewContext(code.slice(prefix,end+2)+'; dashboard');
for(const match of html.matchAll(/<script(?:\s[^>]*)?>([\s\S]*?)<\/script>/g))new vm.Script(match[1]);
for(const marker of ['id="dm-view"','id="mesh-view"','id="lift-view"','id="fw-stats"','renderV14Scheduled','Estimated boot time','/api/mesh/scheduled'])assert(code.includes(marker),marker);
console.log('PASS dashboard syntax and retained views');
