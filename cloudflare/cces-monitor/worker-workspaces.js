const dashboard = `<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>CCES Monitor</title>
<style>
:root{font-family:Inter,ui-sans-serif,system-ui,Arial,sans-serif;color:#eaf2f1;background:#071519;--panel:#102329;--line:#274047;--muted:#92aaa9;--aqua:#6ee1c7;--red:#ff786e;--amber:#f3c57c}*{box-sizing:border-box}body{margin:0}button,input,select{font:inherit}button{cursor:pointer}.shell{max-width:1320px;margin:auto;padding:24px 30px 80px}.top{display:flex;align-items:center;justify-content:space-between;gap:20px;padding:15px 0 38px}.brand{font-weight:800;letter-spacing:.11em;font-size:15px}.brand b{color:var(--aqua)}.top small{color:var(--muted)}.eyebrow{color:var(--aqua);text-transform:uppercase;letter-spacing:.14em;font-size:11px;font-weight:800}h1{font-size:clamp(32px,4vw,56px);line-height:1.04;margin:12px 0 12px;letter-spacing:-.05em}h2{font-size:20px;margin:0}p{color:var(--muted);line-height:1.6}.hero{display:flex;align-items:end;justify-content:space-between;gap:20px;margin-bottom:28px}.hero p{margin:0}.refresh{background:var(--aqua);border:0;color:#06211c;padding:12px 16px;border-radius:9px;font-weight:800}.stats{display:grid;grid-template-columns:repeat(4,1fr);gap:14px;margin:28px 0 38px}.stat,.card,.admin-panel,.history{background:var(--panel);border:1px solid var(--line);border-radius:14px}.stat{padding:20px}.stat span{color:var(--muted);font-size:12px}.stat strong{display:block;font-size:32px;margin-top:8px;letter-spacing:-.04em}.sectionhead{display:flex;justify-content:space-between;align-items:center;margin:0 0 16px}.sectionhead span{color:var(--muted);font-size:12px}.grid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:16px}.card{padding:19px;transition:border-color .2s}.card:hover{border-color:#5a8984}.card h3{margin:15px 0 6px;font-size:20px}.card small{color:var(--muted)}.cardtop{display:flex;justify-content:space-between;align-items:center}.pill{display:inline-flex;align-items:center;border-radius:30px;padding:6px 10px;font-size:11px;font-weight:800;text-transform:uppercase;letter-spacing:.05em;background:#163a33;color:var(--aqua)}.pill.bad{background:#482824;color:var(--red)}.pill.warn{background:#433621;color:var(--amber)}.metrics{display:flex;gap:22px;border-top:1px solid var(--line);margin-top:20px;padding-top:17px}.metrics div{flex:1}.metrics span{display:block;color:var(--muted);font-size:11px;margin-bottom:6px}.metrics b{font-size:14px}.link{color:var(--aqua);background:none;border:0;padding:0;font-weight:700}.notice{padding:13px 16px;margin:18px 0;border:1px solid #806738;border-radius:10px;color:var(--amber);background:#30291c}.empty{border:1px dashed var(--line);border-radius:14px;padding:42px;text-align:center;color:var(--muted)}.admin-panel{margin-top:40px;padding:24px}.admin-panel p{margin:8px 0 22px}.admin-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:20px}.formbox{padding:16px;border:1px solid var(--line);border-radius:11px}.formbox h3{margin:0 0 15px}.fields{display:grid;grid-template-columns:repeat(2,1fr);gap:10px}.fields label{display:block;color:var(--muted);font-size:12px}.fields input,.fields select{display:block;margin-top:6px;width:100%;background:#091a1e;color:#eaf2f1;border:1px solid #3c5559;border-radius:7px;padding:10px}.formbox button[type=submit]{margin-top:16px;border:0;border-radius:7px;background:var(--aqua);color:#06211c;font-weight:800;padding:9px 15px}.key{word-break:break-all;background:#071519;border:1px solid var(--aqua);padding:14px;border-radius:8px;margin-top:16px}.history{margin-top:22px;padding:22px;display:none}.history.show{display:block}.history table{border-collapse:collapse;width:100%;margin-top:15px;font-size:13px}td,th{text-align:left;padding:10px;border-bottom:1px solid var(--line)}th{color:var(--muted)}.footer{color:var(--muted);font-size:12px;margin-top:35px}#message{color:var(--aqua);min-height:22px}@media(max-width:950px){.grid{grid-template-columns:repeat(2,1fr)}.stats{grid-template-columns:repeat(2,1fr)}}@media(max-width:650px){.shell{padding:18px 16px 60px}.top{padding-bottom:25px}.hero{display:block}.hero button{margin-top:18px}.grid,.admin-grid{grid-template-columns:1fr}.stats{gap:8px}.stat{padding:14px}.stat strong{font-size:26px}.fields{grid-template-columns:1fr}.history{overflow-x:auto}}
</style><style>
.nav{display:flex;gap:8px;border-bottom:1px solid var(--line);margin:-14px 0 45px;padding-bottom:13px}.nav button{border:0;border-radius:8px;background:transparent;color:var(--muted);font-weight:700;padding:10px 14px}.nav button[aria-current=page]{background:#17342f;color:var(--aqua)}[hidden]{display:none!important}.hub-intro{max-width:760px;margin:8px 0 30px}.hub-intro p{font-size:17px}.project-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:18px}.project{background:var(--panel);border:1px solid var(--line);border-radius:16px;padding:26px;min-height:235px;display:flex;flex-direction:column;align-items:flex-start;text-align:left;color:inherit}.project.action:hover{border-color:var(--aqua)}.project h2{font-size:26px;margin:25px 0 7px}.project p{margin:0}.project .project-foot{margin-top:auto;padding-top:24px;font-size:13px;color:var(--aqua);font-weight:800}.project .project-foot.muted{color:var(--muted)}.hub-note{margin-top:24px;color:var(--muted);font-size:13px}.back{background:none;border:0;color:var(--aqua);padding:0;margin-bottom:18px;font-weight:800}.lift-intro{max-width:720px;margin-bottom:26px}.admin-panel details{border-top:1px solid var(--line);padding-top:18px}.admin-panel summary{cursor:pointer;font-weight:800;color:var(--aqua)}.admin-panel details[open] summary{margin-bottom:18px}.tools{display:flex;gap:12px;margin-top:15px}.tools button,.access-row button{background:none;border:0;color:var(--aqua);padding:0;font-weight:700}.access-row{display:flex;justify-content:space-between;gap:15px;border-top:1px solid var(--line);padding:12px 0}.access-row small{display:block;color:var(--muted)}#access-list{margin-top:20px}.key{white-space:pre-wrap}
.filters{display:flex;gap:8px;align-items:center}.filters input,.filters select,.range select{background:#0a1d21;border:1px solid var(--line);color:inherit;padding:9px 11px;border-radius:9px}.filters input{width:170px}.sr-only{position:absolute;width:1px;height:1px;padding:0;margin:-1px;overflow:hidden;clip:rect(0,0,0,0);white-space:nowrap;border:0}.metrics.three{gap:12px}.metrics.three b{font-size:13px}.history{display:none}.history.show{display:block}.history-head{display:flex;align-items:center;justify-content:space-between;gap:15px;flex-wrap:wrap}.history-actions{display:flex;align-items:center;gap:12px;flex-wrap:wrap}.history-actions button{border:1px solid var(--line);background:#17342f;color:var(--aqua);border-radius:8px;padding:8px 12px;font-weight:700}.history-actions .link{border:0;background:none}.trend-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:14px;margin-top:20px}.trend{border:1px solid var(--line);background:#0b1e23;border-radius:12px;padding:16px;min-width:0}.trend h3{margin:0 0 4px;font-size:16px}.trend small,.chart-foot{color:var(--muted);font-size:12px}.trend svg{display:block;width:100%;height:165px;margin-top:12px}.chart-foot{display:flex;justify-content:space-between;gap:10px}.reading-summary{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin-top:18px}.reading-summary div{background:#0b1e23;border:1px solid var(--line);border-radius:10px;padding:13px}.reading-summary small{color:var(--muted);display:block}.reading-summary strong{display:block;font-size:19px;margin-top:6px}.event-list{margin:17px 0 0;padding:0;list-style:none}.event-list li{padding:10px 0;border-bottom:1px solid var(--line);font-size:13px;color:var(--muted)}.event-list b{color:var(--amber)}.readings-table{overflow:auto;max-height:400px;margin-top:15px}.readings-table table{margin-top:0;min-width:620px}.readings-table caption{text-align:left;color:var(--muted);margin:12px 0}.readings-table th{position:sticky;top:0;background:#102329}.trend-empty{display:grid;place-items:center;height:165px;color:var(--muted);font-size:13px}
@media(max-width:650px){.nav{margin:0 0 30px}.project-grid{grid-template-columns:1fr}.project{min-height:200px}.filters{width:100%;flex-wrap:wrap}.filters input{flex:1;min-width:130px}.sectionhead{flex-wrap:wrap;gap:10px}.trend-grid{grid-template-columns:1fr}.reading-summary{grid-template-columns:1fr 1fr}}
.diagnostic-toolbar{display:flex;align-items:end;gap:12px;flex-wrap:wrap;margin:26px 0}.diagnostic-toolbar label{color:var(--muted);font-size:12px;font-weight:700}.diagnostic-toolbar select{display:block;margin-top:6px;min-width:170px;background:#0a1d21;border:1px solid var(--line);color:var(--aqua);padding:11px;border-radius:9px}.diagnostic-toolbar button{border:0;background:var(--aqua);color:#06211c;border-radius:9px;padding:11px 15px;font-weight:800}.diagnostic-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:16px;margin:20px 0}.diagnostic-card,.diagnostic-guide,.answer-card{background:var(--panel);border:1px solid var(--line);border-radius:13px;padding:20px}.diagnostic-card h3{font-size:20px;margin:3px 0 16px}.diagnostic-card dl{display:grid;grid-template-columns:1fr auto;gap:10px;margin:0}.diagnostic-card dt{color:var(--muted)}.diagnostic-card dd{margin:0;text-align:right;font-weight:800}.diagnostic-guide{margin:25px 0}.diagnostic-guide ol{padding-left:22px;color:var(--muted);line-height:1.7}.diagnostic-guide li{margin:8px 0}.diagnostic-guide b{color:#eaf2f1}.diagnostic-guide p{margin-bottom:0}.answer-card{margin-top:16px}.answer-card h2{margin-bottom:15px}.answer-row{padding:12px 0;border-top:1px solid var(--line)}.answer-row b{display:block}.answer-row span{display:block;color:var(--muted);margin-top:4px;line-height:1.5}.diagnostic-caveat{color:var(--muted);font-size:13px;margin-top:14px}@media(max-width:650px){.diagnostic-grid{grid-template-columns:1fr}.diagnostic-toolbar label,.diagnostic-toolbar select{width:100%}}
.mesh-toolbar{display:flex;align-items:center;gap:12px;margin:12px 0 24px;flex-wrap:wrap}.mesh-toolbar label,.mesh-toolbar small{color:var(--muted)}.mesh-toolbar select{background:var(--panel);color:#fff;border:1px solid var(--line);border-radius:8px;padding:10px}.mesh-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:16px}.mesh-grid canvas{width:100%;height:160px;display:block;background:#091b20;border:1px solid var(--line);border-radius:9px;margin-top:8px}.mesh-grid .metrics{flex-wrap:wrap}.mesh-grid .metrics div{min-width:100px}.mesh-chart-label{font-size:12px;color:var(--muted);margin-top:16px}.mesh-grid .card h3{margin:10px 0}.mesh-grid .card p{margin:7px 0}@media(max-width:800px){.mesh-grid{grid-template-columns:1fr}}
body.mesh-active{background:#f5f7f8;color:#202c35;font-family:Arial,Helvetica,sans-serif}body.mesh-active .shell{max-width:1208px;padding:0 24px 60px}body.mesh-active .top{background:#fff;border-bottom:1px solid #d6dde2;margin:0 -24px;padding:18px 24px}body.mesh-active .brand b{color:#285e78}body.mesh-active .top small{color:#62717c}body.mesh-active .nav{margin:0 -24px;padding:9px 24px;background:#fff;border-bottom:1px solid #d6dde2;flex-wrap:wrap}body.mesh-active .nav button{color:#526775;border-radius:3px}body.mesh-active .nav button[aria-current=page]{background:#285e78;color:#fff}
#mesh-view{--mesh-muted:#62717c;--mesh-line:#d6dde2;--mesh-blue:#285e78;padding:24px 0 55px}#mesh-view .back{color:var(--mesh-blue);font-size:12px;margin:0 0 20px}.mesh-hero{padding:14px 0 28px}.mesh-eyebrow{margin:0 0 7px;color:var(--mesh-muted);font-size:11px;letter-spacing:.045em;font-weight:600}.mesh-hero h1{font-size:32px;font-weight:600;letter-spacing:0;margin:0 0 7px}.mesh-hero>p:not(.mesh-eyebrow){margin:0;color:var(--mesh-muted);font-size:14px}.mesh-picker{display:flex;align-items:center;gap:12px;margin-top:22px;font-size:12px}.mesh-picker select{min-width:220px;max-width:100%;padding:9px 12px;background:#fff;color:#202c35;border:1px solid #bdc9d1;border-radius:3px}.mesh-section{border-top:1px solid var(--mesh-line);padding:25px 0 30px}.mesh-heading,.mesh-statusline,.mesh-chart-head,.mesh-table-head{display:flex;align-items:center;justify-content:space-between;gap:16px}.mesh-heading h2{font-size:20px;font-weight:600}.mesh-heading>div>p:last-child:not(.mesh-eyebrow){margin:5px 0 0;color:var(--mesh-muted);font-size:12px}.mesh-heading>button,.mesh-ranges button{background:#fff;border:1px solid #bdc9d1;border-radius:3px;color:#202c35;padding:8px 12px;font-size:12px}.mesh-ranges{display:flex;gap:5px;flex-wrap:wrap}.mesh-ranges button[aria-pressed=true]{background:var(--mesh-blue);border-color:var(--mesh-blue);color:#fff}.mesh-statusline{font-size:11px;color:var(--mesh-muted);margin:16px 0 12px}.mesh-readings{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:14px}.mesh-reading{background:#fff;border:1px solid var(--mesh-line);border-top:3px solid #668599;border-radius:3px;padding:20px;min-width:0;min-height:175px;display:flex;flex-direction:column}.mesh-reading:first-child{border-top-color:var(--mesh-blue)}.mesh-reading .label{font-size:12px;color:#202c35}.mesh-reading .value{display:flex;align-items:baseline;gap:8px;margin:8px 0 3px;font:400 38px ui-monospace,Consolas,monospace;font-variant-numeric:tabular-nums;overflow-wrap:anywhere}.mesh-reading .value span{font:14px Arial,sans-serif;color:var(--mesh-muted)}.mesh-reading .time{font-size:11px;color:var(--mesh-muted);margin:0 0 15px}.mesh-reading .foot{font-size:11px;color:var(--mesh-muted);border-top:1px solid #e4e8eb;padding-top:11px;margin-top:auto}.mesh-chart-panel,.mesh-table-panel,.mesh-note{background:#fff;border:1px solid var(--mesh-line);border-radius:3px}.mesh-chart-panel{margin-top:16px}.mesh-chart-head{padding:17px 20px}.mesh-chart-head>span,.mesh-table-head>span{font-size:11px;color:var(--mesh-muted)}#mesh-plot{display:block;width:100%;height:320px;background:#fff}#mesh-chart-note{font-size:11px;color:var(--mesh-muted);margin:0;padding:12px 20px;border-top:1px solid var(--mesh-line)}.mesh-bottom{display:grid;grid-template-columns:1.9fr 1fr;gap:18px;margin:18px 0 0}.mesh-table-panel,.mesh-note{padding:20px;min-width:0}.mesh-table-head{margin-bottom:12px}.mesh-table-head>div{display:flex;align-items:center;gap:12px;flex-wrap:wrap}.mesh-table-head button{background:#fff;border:1px solid #bdc9d1;color:#285e78;border-radius:3px;padding:7px 10px;font-size:11px;cursor:pointer}.mesh-table-head button:disabled{opacity:.5;cursor:default}.mesh-chart-readout{text-align:center;min-height:32px;padding:8px;color:#62717c;font-size:11px}.mesh-table-head h3,.mesh-note h3{font-size:16px;margin:0}.mesh-table-scroll{max-height:350px;overflow:auto}.mesh-table-panel table{width:100%;border-collapse:collapse;white-space:nowrap;font-size:11px}.mesh-table-panel th,.mesh-table-panel td{padding:10px 8px;border-bottom:1px solid #e3e8ec;text-align:right}.mesh-table-panel th:first-child,.mesh-table-panel td:first-child{text-align:left}.mesh-table-panel th{color:#495d6a;background:#f5f7f9;position:sticky;top:0}.mesh-table-panel td{font-family:ui-monospace,Consolas,monospace}.mesh-note dl{margin:12px 0;font-size:12px}.mesh-note dt{font-weight:600;margin:12px 0 3px}.mesh-note dd,.mesh-note p{margin:0;color:var(--mesh-muted);font-size:12px;line-height:1.5}.mesh-note p{border-top:1px solid var(--mesh-line);padding-top:12px;margin-top:16px}@media(max-width:800px){.mesh-bottom{grid-template-columns:1fr}.mesh-reading .value{font-size:31px}}@media(max-width:600px){body.mesh-active .shell{padding:0 16px 50px}body.mesh-active .top,body.mesh-active .nav{margin:0 -16px;padding-left:16px;padding-right:16px}.mesh-readings{grid-template-columns:1fr}.mesh-reading{min-height:150px;padding:16px}.mesh-heading,.mesh-statusline{align-items:flex-start;flex-wrap:wrap}.mesh-picker{align-items:flex-start;flex-direction:column;gap:6px}.mesh-picker select{width:100%}#mesh-plot{height:260px}.mesh-chart-head{align-items:flex-start;flex-direction:column}}
.mesh-remote-stats{display:flex;flex-wrap:wrap;gap:12px;margin:16px 0}.mesh-remote-chip{background:var(--panel);border:1px solid var(--line);border-radius:9px;padding:10px 14px;flex:1;min-width:140px}.mesh-remote-chip small{display:block;color:var(--muted);font-size:11px}.mesh-remote-chip strong{display:block;margin-top:4px;font-size:15px}.mesh-remote-forms{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:14px}.mesh-remote-forms form{background:var(--panel);border:1px solid var(--line);border-radius:12px;padding:17px;display:flex;flex-direction:column;gap:10px}.mesh-remote-forms form h3{margin:0 0 8px}.mesh-remote-forms form label{font-size:12px;color:var(--muted);display:flex;flex-direction:column;gap:5px}.mesh-remote-forms form label.mesh-check{flex-direction:row;align-items:center}.mesh-remote-forms input:not([type=checkbox]),.mesh-remote-forms select{background:#071519;border:1px solid var(--line);border-radius:7px;color:#eaf2f1;padding:10px;max-width:100%}.mesh-remote-forms button,#mesh-remote-refresh{border:1px solid var(--line);border-radius:9px;background:var(--aqua);color:#06211c;font-weight:750;padding:11px;cursor:pointer}.mesh-remote-forms button:disabled{opacity:.45;cursor:not-allowed}.mesh-remote-forms small{color:var(--muted);font-size:11px;line-height:1.4}#mesh-remote-message{min-height:20px;color:var(--aqua)}@media(max-width:920px){.mesh-remote-forms{grid-template-columns:1fr}}
/* Unified navigation and quiet administrative tools. */
body.mesh-active .nav{gap:6px}body.mesh-active .nav .nav-setup{font-size:10px;opacity:.75}
#mesh-view .mesh-admin{display:block;background:#fff;border:1px solid #d6dde2;border-radius:3px;padding:0;margin-top:10px}
#mesh-view .mesh-admin>summary{cursor:pointer;list-style:none;padding:18px 20px;font-weight:600;color:#285e78;font-size:14px}
#mesh-view .mesh-admin>summary::-webkit-details-marker{display:none}
#mesh-view .mesh-admin>summary:before{content:'▸';margin-right:9px}#mesh-view .mesh-admin[open]>summary:before{content:'▾'}
#mesh-view .mesh-admin>summary span{display:inline-block;color:#62717c;font-weight:400;font-size:11px;margin-left:10px}
#mesh-view .mesh-admin[open]>summary{border-bottom:1px solid #d6dde2}
#mesh-view .mesh-admin>.mesh-heading,#mesh-view .mesh-admin>.mesh-remote-stats,#mesh-view .mesh-admin>.mesh-remote-forms,#mesh-view .mesh-admin>#mesh-remote-message{margin-left:20px;margin-right:20px}
#mesh-view .mesh-admin>.mesh-heading{padding-top:18px}#mesh-view .mesh-admin>.mesh-remote-forms{margin-bottom:20px}
#mesh-view .mesh-remote-chip,#mesh-view .mesh-remote-forms form{background:#fff;border:1px solid #d6dde2;border-radius:3px;color:#202c35}
#mesh-view .mesh-remote-chip small,#mesh-view .mesh-remote-forms form label,#mesh-view .mesh-remote-forms small{color:#62717c}
#mesh-view .mesh-remote-forms input:not([type=checkbox]),#mesh-view .mesh-remote-forms select{background:#fff;border:1px solid #bdc9d1;color:#202c35;border-radius:3px;width:100%}
#mesh-view .mesh-remote-forms button,#mesh-view #mesh-remote-refresh{background:#285e78;border-color:#285e78;color:#fff;border-radius:3px}
#mesh-view #mesh-remote-message{color:#285e78;padding-bottom:12px}
@media(max-width:600px){#mesh-view .mesh-admin>summary span{display:block;margin:4px 0 0 22px}#mesh-view .mesh-admin>.mesh-heading{flex-wrap:wrap}}
/* One visual system across mesh, lift stations, and pump diagnostics. */
:root{color:#202c35;background:#f5f7f8;--panel:#fff;--line:#d6dde2;--muted:#62717c;--aqua:#285e78;--red:#a53f35;--amber:#80621e}
body{background:#f5f7f8;color:#202c35;font-family:Arial,Helvetica,sans-serif}
.shell{max-width:1208px;padding:0 24px 60px}.top{background:#fff;border-bottom:1px solid var(--line);margin:0 -24px;padding:18px 24px 17px}.brand b{color:var(--aqua)}
.nav{margin:0 -24px 20px;padding:9px 24px;background:#fff;border-bottom:1px solid var(--line);flex-wrap:wrap}.nav button{color:#526775;border-radius:3px}.nav button[aria-current=page]{background:var(--aqua);color:#fff}
.eyebrow{color:var(--muted)}h1{font-size:32px;letter-spacing:0;font-weight:600}h2{font-weight:600}p{color:var(--muted)}
.stat,.card,.admin-panel,.history,.diagnostic-card,.diagnostic-guide,.answer-card,.formbox,.trend,.reading-summary div{background:#fff;border-color:var(--line);border-radius:3px}
.card:hover{border-color:#8ca7b7}.pill{background:#e6f1ed;color:#285e78}.pill.warn{background:#fff5df;color:#80621e}.pill.bad{background:#fff0eb;color:#a53f35}
.refresh,.formbox button[type=submit],.diagnostic-toolbar button{background:var(--aqua);color:#fff;border-radius:3px}
.link,.back,.tools button,.access-row button{color:var(--aqua)}.notice{background:#fff8e8;border-color:#dbbf80;color:#70531d;border-radius:3px}
.fields input,.fields select,.filters input,.filters select,.range select,.diagnostic-toolbar select{background:#fff;color:#202c35;border:1px solid #bdc9d1;border-radius:3px}
.fields label,.diagnostic-toolbar label{color:var(--muted)}.diagnostic-toolbar select{color:#202c35}.diagnostic-card dd,.diagnostic-guide b{color:#202c35}
.history-actions button{background:#fff;border-color:#bdc9d1;color:var(--aqua)}.trend{background:#fff}.trend svg{background:#fff}.readings-table th{background:#f5f7f9}
#key .key{background:#f5f7f8;color:#202c35;border-color:#bdc9d1}.nav-setup{font-size:10px;opacity:.75}.admin-panel summary{color:var(--aqua)}
.footer{border-top:1px solid var(--line);padding-top:18px}#lift-view,#pumps-view{padding-top:20px}.hero{margin-bottom:24px}.hero h1{margin-top:8px}
@media(max-width:600px){.shell{padding:0 16px 50px}.top,.nav{margin-left:-16px;margin-right:-16px;padding-left:16px;padding-right:16px}}


/* Owner-only automatic DM dashboard. */
#dm-view{padding-top:18px}#dm-view .dm-panel{background:#fff;border:1px solid var(--line);padding:18px;margin:16px 0}#dm-view .dm-lead{max-width:850px}
#dm-stats{display:flex;flex-wrap:wrap;gap:10px;margin:18px 0}#dm-stats>div{background:#fff;border:1px solid var(--line);padding:12px 16px;min-width:155px;flex:1}
#dm-stats small{display:block;color:var(--muted);font-size:12px}#dm-stats strong{display:block;margin-top:5px;font-size:14px}
#dm-view .dm-table-wrap{overflow-x:auto}#dm-view table{border-collapse:collapse;min-width:780px;width:100%}#dm-view th,#dm-view td{border-bottom:1px solid var(--line);padding:12px 10px;text-align:left;vertical-align:middle;font-size:13px}
#dm-view th{font-size:11px;color:var(--muted)}#dm-view td small{display:block;color:var(--muted);margin-top:4px}
#dm-view select{padding:8px;background:#fff;border:1px solid #bdc9d1;border-radius:3px;color:#202c35}
#dm-view button{padding:8px 13px;background:var(--aqua);border:0;border-radius:3px;color:#fff;cursor:pointer}#dm-view button:disabled{opacity:.5}
#dm-message{min-height:26px;color:var(--aqua)}#dm-history{font-size:12px}
/* Heltec firmware manager: integrate with existing CCES dashboard */
#firmware-view{padding-top:18px}.fw-hero{padding:22px 0 8px;max-width:800px}.fw-hero p{max-width:750px}
.fw-stats{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:12px;margin:24px 0 12px}
.fw-stat,.fw-panel{background:var(--panel);border:1px solid var(--line);border-radius:15px}.fw-stat{padding:16px;min-height:98px}
.fw-stat small{font-size:11px;color:var(--muted);display:block;margin-bottom:11px}.fw-stat strong{font-size:16px;word-break:break-word}
.fw-actions{display:flex;gap:10px;align-items:center;margin:12px 0 28px}
.fw-actions button,.fw-panel button{border-radius:8px;padding:10px 15px;font-weight:750;border:1px solid #35566a;background:#123640;color:#a8e9ec;cursor:pointer}
.fw-panel button[type=submit]{background:var(--aqua);border:0;color:#06211c}
.fw-actions .fw-danger{background:#352123;border-color:#724244;color:#ffada5}
.fw-actions button:disabled,.fw-panel button:disabled{opacity:.4;cursor:not-allowed}
.fw-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:17px}.fw-panel{padding:22px;margin-bottom:17px;min-width:0}
.fw-panel h2{font-size:21px;margin:10px 0}.fw-panel h3{font-size:15px}.fw-panel p{font-size:13px}
.fw-panel label{display:block;color:var(--muted);font-size:12px;font-weight:700;margin-top:15px}
.fw-panel input{display:block;width:100%;padding:11px;margin-top:7px;background:#091a1e;border:1px solid #40616c;border-radius:8px;color:#eaf2f1;font-size:13px}
.fw-panel form button{margin-top:17px}.fw-hint{font-size:12px!important;color:var(--muted)}
.fw-head{display:flex;justify-content:space-between;gap:12px;align-items:center}.fw-head span{font-size:12px;color:var(--muted)}
.fw-release{display:grid;grid-template-columns:1fr auto;gap:12px;border-top:1px solid var(--line);padding:17px 0}
.fw-release strong{font-size:15px}.fw-release small{display:block;color:var(--muted);line-height:1.8;overflow-wrap:anywhere}
.fw-tag{display:inline-flex;color:#91d7e4;border:1px solid #31535c;border-radius:20px;padding:3px 8px;font-size:11px;font-weight:700;margin-right:7px}
.fw-tag.live{color:#7de7bb;border-color:#347e65}.fw-tag.off{color:#f3c57c;border-color:#83643a}
.fw-table{width:100%;border-collapse:collapse;font-size:12px}.fw-table td{border-bottom:1px solid var(--line);padding:10px 4px;vertical-align:top}
.fw-table td:last-child{text-align:right;color:var(--muted)}
#fw-message{min-height:24px;color:var(--aqua);font-size:13px;margin:0 0 15px}
@media(max-width:850px){.fw-grid{grid-template-columns:1fr}.fw-stats{grid-template-columns:repeat(2,minmax(0,1fr))}}
@media(max-width:520px){.fw-release{grid-template-columns:1fr}.fw-actions{flex-wrap:wrap}}

/* Entry dashboard: live mesh overview and direct access to existing tools. */
.overview-hero{padding:32px 0 20px;display:flex;justify-content:space-between;gap:16px;align-items:end}
.overview-hero h1{font-size:34px;margin:8px 0;letter-spacing:-.035em}.overview-hero p{margin:0;font-size:14px}
.overview-hero button{border:1px solid var(--line);background:#fff;color:var(--aqua);padding:9px 13px;border-radius:4px;font-weight:700}
.overview-kpis{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:12px;margin:18px 0 30px}
.overview-kpi,.overview-station,.overview-link{background:#fff;border:1px solid var(--line);border-radius:5px;padding:19px}
.overview-kpi small,.overview-station small{display:block;color:var(--muted);font-size:11px}.overview-kpi strong{display:block;font-size:27px;margin:9px 0 5px;font-variant-numeric:tabular-nums}.overview-kpi span{color:var(--muted);font-size:11px}
.overview-heading{display:flex;align-items:center;justify-content:space-between;gap:15px;border-top:1px solid var(--line);padding-top:22px;margin-bottom:13px}.overview-heading h2{font-size:19px}.overview-heading small{color:var(--muted)}
.overview-stations{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:12px}.overview-station{cursor:pointer;text-align:left;color:inherit;min-height:170px}.overview-station:hover,.overview-link:hover{border-color:#285e78}.overview-station h3{font-size:17px;margin:9px 0}.overview-station strong{font:28px ui-monospace,Consolas,monospace}.overview-station strong span{font:13px Arial,sans-serif;color:var(--muted)}.overview-station p{margin:8px 0 0;font-size:12px}
.overview-links{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:12px}.overview-link{cursor:pointer;text-align:left;color:inherit;min-height:130px}.overview-link b{display:block;font-size:16px;margin-bottom:8px}.overview-link span{font-size:12px;color:var(--muted);line-height:1.5}
.overview-muted{font-size:12px;color:var(--muted)}
@media(max-width:800px){.overview-kpis{grid-template-columns:repeat(2,1fr)}.overview-links{grid-template-columns:repeat(2,1fr)}}
@media(max-width:580px){.overview-hero{display:block}.overview-hero button{margin-top:16px}.overview-stations,.overview-links{grid-template-columns:1fr}}

/* Client workspaces: preserve underlying instrument and gateway views. */
[hidden]{display:none!important}
.nav{align-items:center;gap:7px;flex-wrap:wrap}
#workspace-nav{display:contents}
#home-view,#watersheds-view,#admin-view,#setup-view{--mesh-muted:#62717c;--mesh-line:#d6dde2;--mesh-blue:#285e78}
.workspace-page{padding:24px 0 12px}
.workspace-page h1{font-size:clamp(29px,3.6vw,39px);margin:7px 0 8px;letter-spacing:-.035em}
.workspace-page p{margin:6px 0 12px}
.workspace-intro{display:flex;justify-content:space-between;align-items:flex-end;gap:16px;margin-bottom:18px}
.workspace-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(235px,1fr));gap:14px}
.workspace-card{border:1px solid var(--line);background:#fff;border-radius:7px;padding:18px;min-width:0;text-align:left;color:inherit;display:flex;flex-direction:column;gap:9px;align-items:flex-start}
button.workspace-card:hover{border-color:var(--aqua);box-shadow:0 2px 8px #18364b12}
.workspace-card h3{font-size:19px;margin:0;line-height:1.25}
.workspace-card small,.workspace-card span{font-size:12px;color:var(--muted)}
.workspace-card p{font-size:13px;margin:0}
.workspace-card .workspace-open{font-weight:750;color:var(--aqua);margin-top:auto;padding-top:8px}
.workspace-kicker{font-size:10px!important;text-transform:uppercase;font-weight:800;letter-spacing:.12em}
.workspace-tools{display:flex;gap:9px;flex-wrap:wrap;margin:16px 0}
.workspace-button,.workspace-tools button,.workspace-tools a{display:inline-flex;align-items:center;justify-content:center;padding:10px 14px;border:1px solid var(--line);border-radius:4px;color:var(--aqua);background:#fff;font-weight:700;font-size:13px;text-decoration:none}
.workspace-button:hover,.workspace-tools button:hover,.workspace-tools a:hover{border-color:var(--aqua)}
.workspace-tools [aria-current=page]{background:var(--aqua);color:#fff}
.workspace-metrics{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:9px;width:100%;border-top:1px solid var(--line);padding-top:12px}
.workspace-metrics div{min-width:0}
.workspace-metrics strong{display:block;font-size:20px;font-variant-numeric:tabular-nums;overflow-wrap:anywhere}
.workspace-metrics small{display:block;margin-bottom:4px}
.workspace-section{margin-top:28px}
.workspace-section h2{margin-bottom:12px}
.workspace-source{font-size:12px;color:var(--muted)}
.workspace-status{color:var(--muted);font-size:13px;min-height:20px}
.workspace-alert{color:#a1262c!important;font-weight:700}
.workspace-warn{color:#8d5713!important;font-weight:700}
#setup-view .admin-panel{margin-top:18px}
#setup-view .mesh-section{margin-top:18px}
#setup-view .admin-panel,#setup-view .mesh-section{background:#fff;color:inherit}
#setup-view .admin-panel input,#setup-view .admin-panel select{background:#fff;color:#202c35;border-color:#bdc9d1}
#setup-view .admin-panel button[type=submit]{color:#fff}
#setup-view .key{background:#f2f6f8;color:#18364b}
#setup-token-list{margin:16px 0}
.setup-token-row{display:flex;gap:10px;align-items:center;flex-wrap:wrap;padding:10px 0;border-bottom:1px solid var(--line)}
.setup-token-row strong{flex:1;min-width:170px}
.setup-token-row button{padding:8px 10px;border:1px solid var(--line);border-radius:4px;color:var(--aqua);background:#fff}
@media(max-width:620px){.workspace-intro{display:block}.workspace-grid{grid-template-columns:1fr}.workspace-tools{gap:6px}.nav{gap:4px}.nav button{font-size:12px;padding:9px 10px}}

.station-builder{grid-column:1/-1}
.station-builder .fields{grid-template-columns:repeat(2,minmax(0,1fr))}
.station-builder .builder-label,.builder-template label{display:block;color:var(--muted);font-size:12px;margin:9px 0 12px}
.station-builder select,.station-builder input:not([type=checkbox]){min-width:0;max-width:100%;width:100%;padding:9px;border:1px solid var(--line);border-radius:4px;background:#fff;color:#202c35}
.builder-template{display:flex;align-items:end;flex-wrap:wrap;gap:9px;margin-top:12px}.builder-template label{flex:1;min-width:180px;margin:0}
.builder-template button,.builder-channel button{border:1px solid var(--line);background:#fff;color:var(--aqua);font-weight:700;border-radius:4px;padding:9px}
.builder-flags{display:flex;gap:20px;flex-wrap:wrap;margin:16px 0;font-size:13px}.builder-flags label{display:flex;gap:8px;align-items:center}
.builder-channel{display:grid;grid-template-columns:1.1fr 1.2fr .65fr .7fr auto;gap:8px;align-items:end;background:#f5f7f8;border:1px solid var(--line);border-radius:5px;padding:10px;margin:8px 0}
.builder-channel label{display:block;font-size:11px;color:var(--muted)}
.builder-channel button{color:#9a3030}
.builder-preview pre{white-space:pre-wrap;overflow-wrap:anywhere;font-size:12px;background:#f3f6f8;padding:13px;border:1px solid var(--line);border-radius:5px}
.station-measurements{display:grid!important;grid-template-columns:repeat(2,minmax(0,1fr));gap:13px!important}.station-measurements b{overflow-wrap:anywhere}
@media(max-width:650px){.station-builder .fields{grid-template-columns:1fr}.builder-channel{grid-template-columns:1fr 1fr}.builder-channel button{justify-self:start}.builder-template button{flex:1}}
.builder-mesh-choice{display:flex!important;align-items:center;gap:9px;padding:9px;border:1px solid var(--line);border-radius:4px;margin:5px 0}.builder-mesh-choice input{width:auto!important}.linked-instrument{border-top:1px solid var(--line);padding:12px 0;margin-top:12px}.linked-instrument>small{display:block;margin-top:5px}.linked-history{margin-top:24px}.linked-instrument .metrics{margin-top:8px;padding-top:8px}.linked-instrument .workspace-source small{display:block;margin-top:5px}.linked-instrument .workspace-source b{display:block;font-size:16px;color:var(--aqua)}
/* Compact client station overview; detailed history stays on demand. */
#lift-view .hero{margin-bottom:14px}#lift-view .hero h1{font-size:clamp(24px,3vw,36px);margin:6px 0}#lift-view .hero p{font-size:12px}#lift-view .stats{grid-template-columns:repeat(4,minmax(0,1fr));gap:8px;margin:12px 0 18px}#lift-view .stat{padding:9px 12px;border-radius:6px}#lift-view .stat span{font-size:11px}#lift-view .stat strong{font-size:22px;margin-top:3px}#lift-view #stations{grid-template-columns:repeat(3,minmax(0,1fr));gap:10px;align-items:start}#lift-view .client-station-card{min-width:0;padding:11px 12px;border-radius:7px;display:flex;flex-direction:column;gap:8px}#lift-view .client-station-card .cardtop{gap:6px;align-items:flex-start;flex-wrap:wrap}#lift-view .client-station-card h3{margin:0;font-size:17px;line-height:1.2}#lift-view .client-station-card .pill{font-size:10px;padding:3px 6px;letter-spacing:0;text-transform:none;white-space:normal}#lift-view .client-card-metrics{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:7px 10px}#lift-view .client-card-metrics>div{min-width:0}#lift-view .client-card-metrics span{display:block;font-size:10px;color:var(--muted);line-height:1.3}#lift-view .client-card-metrics b{display:block;font-size:15px;font-variant-numeric:tabular-nums;overflow-wrap:anywhere;line-height:1.25;margin-top:2px}#lift-view .client-card-instrument{display:flex;flex-direction:column;gap:6px;border-top:1px solid var(--line);padding-top:7px}#lift-view .client-card-source{font-size:10px;font-weight:700;color:var(--muted);overflow-wrap:anywhere}#lift-view .client-card-time{display:block;font-size:10px;line-height:1.4;color:var(--muted)}#lift-view .client-card-tools{border-top:1px solid var(--line);padding-top:6px}#lift-view .client-card-tools button{font-size:12px;padding:5px 0}#lift-view .notice{padding:8px 12px;margin:8px 0;font-size:12px}#lift-view .sectionhead{margin-bottom:10px}#lift-view .footer{margin-top:20px}@media(max-width:950px){#lift-view #stations{grid-template-columns:repeat(2,minmax(0,1fr))}}@media(max-width:430px){#lift-view #stations{grid-template-columns:1fr}#lift-view .stat{padding:7px 6px}#lift-view .stat strong{font-size:19px}#lift-view .stat span{font-size:10px}#lift-view .hero button{margin-top:8px}#lift-view .client-card-metrics{grid-template-columns:repeat(3,minmax(0,1fr))}}
/* Source-aware station detail: latest observation cards, measurement tabs, and compact table. */
#lift-view.station-detail-open>.hero,#lift-view.station-detail-open>#banner,#lift-view.station-detail-open>.stats,#lift-view.station-detail-open>#client-station-overview{display:none}#history.show{margin-top:8px;padding:0;border:0;background:transparent;overflow:visible}#history .history-head{padding:12px 0;border-bottom:1px solid var(--line);margin-bottom:12px}#history .history-head h2{font-size:27px;margin-top:4px}#history .history-actions{gap:7px}#history .history-actions button{font-size:12px;padding:7px 10px}#history .linked-history{margin:12px 0 20px}#history .linked-instrument{padding:10px 0;margin-top:8px}#history .linked-instrument>h3{font-size:14px;color:var(--muted);margin:0 0 8px}#history .detail-readings{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:10px;margin:10px 0 18px}#history .detail-reading{padding:12px;border:1px solid var(--line);border-top:3px solid #668599;border-radius:5px;background:#fff;min-width:0}#history .detail-label{font-size:11px;font-weight:700;color:var(--muted);display:block}#history .detail-number{display:flex;gap:5px;align-items:baseline;margin:5px 0;flex-wrap:wrap}#history .detail-number strong{font-size:clamp(22px,3vw,34px);font-variant-numeric:tabular-nums;letter-spacing:-.04em}#history .detail-number span{font-size:12px;color:var(--muted)}#history .detail-time,#history .detail-note{display:block;font-size:10px;color:var(--muted);line-height:1.4}#history .detail-note{margin-top:5px}#history .detail-section-title{font-size:18px!important;color:inherit!important;margin:18px 0 8px!important}#history .detail-chart,#history .detail-table{border:1px solid var(--line);border-radius:6px;background:#fff;padding:12px;margin:8px 0 14px;min-width:0}#history .detail-chart-head{display:flex;flex-wrap:wrap;align-items:center;justify-content:space-between;gap:8px}#history .detail-tabs{display:flex;flex-wrap:wrap;gap:4px}#history .detail-tabs button,#history .detail-pagination button{background:#fff;border:1px solid var(--line);border-radius:4px;color:var(--aqua);font-size:12px;padding:7px 9px}#history .detail-tabs button[aria-pressed=true]{background:#285e78;color:#fff;border-color:#285e78}#history .detail-chart svg{width:100%;display:block;margin:12px 0 4px}#history .detail-readout{font-size:11px;margin:5px 0}#history .detail-table h3{font-size:16px;margin:0}#history .detail-table .readings-table{max-height:none;margin-top:8px}#history .detail-table table{min-width:440px;font-size:11px}#history .detail-table td,#history .detail-table th{padding:8px 6px;white-space:nowrap}#history .detail-pagination{display:flex;align-items:center;justify-content:space-between;gap:8px;margin-top:9px;font-size:11px}#history .detail-pagination button:disabled{opacity:.5}#history .linked-instrument>.workspace-button{margin:5px 6px 0 0}@media(max-width:550px){#history .detail-readings{grid-template-columns:repeat(2,minmax(0,1fr));gap:6px}#history .detail-reading{padding:8px}#history .detail-chart,#history .detail-table{padding:8px}#history .history-actions{width:100%}#history .history-head h2{font-size:24px}}
.station-name{display:flex;align-items:center;gap:7px;min-width:0}.station-light{display:inline-block;width:10px;height:10px;border-radius:50%;flex:none;background:#d9a32f;border:1px solid #0002}.station-light.green{background:#239853}.station-light.yellow{background:#d9a32f}.station-light.red{background:#d34343}#history .detail-periods{display:flex;flex-wrap:wrap;gap:5px;margin:0 0 12px}#history .detail-periods button{border:1px solid var(--line);background:#fff;color:var(--aqua);border-radius:4px;font-size:12px;padding:7px 9px}#history .detail-periods button[aria-pressed=true]{background:#285e78;color:#fff;border-color:#285e78}#history .detail-readout{min-height:30px;padding:8px;background:#f4f7f8;border-radius:4px;font-weight:600}#history-range[hidden]{display:none!important}</style></head><body><main class="shell"><header class="top"><div class="brand">CANYON COUNTRY <b>·</b> ECOLOGICAL SERVICES</div><small id="signedin">Loading account…</small></header>
<nav class="nav" aria-label="CCES workspaces"><button type="button" data-view="home" aria-current="page">Overview</button><button type="button" data-view="watersheds" data-owner hidden>SE Utah Watersheds</button><span id="workspace-nav"></span><button type="button" data-view="admin" data-owner hidden>Administrative</button></nav>
<section id="home-view" class="workspace-page">
<div class="workspace-intro"><div><div class="mesh-eyebrow">CCES · OPERATIONS PORTAL</div><h1>Overview</h1><p>One entry point for monitoring networks, client facilities and administration.</p></div><button type="button" class="workspace-button" id="home-refresh">Refresh overview</button></div>
<div class="overview-kpis" id="portfolio-kpis"><div class="overview-kpi"><small>Client workspaces</small><strong id="home-clients">—</strong><span>Assigned to your account</span></div><div class="overview-kpi"><small>Client stations</small><strong id="home-lifts">—</strong><span id="home-lifts-note">Loading configuration</span></div><div class="overview-kpi"><small>Active facility alerts</small><strong id="home-alerts">—</strong><span>Alarms and offline alerts</span></div><div class="overview-kpi" data-owner hidden><small>Heltec gateway</small><strong id="home-gateway">—</strong><span id="home-gateway-time">Awaiting status</span></div></div>
<div class="overview-heading"><h2>Workspaces</h2><small id="home-checked">Loading…</small></div><div class="workspace-grid" id="home-workspaces"></div><p id="home-message" class="workspace-status" role="status"></p>
</section>
<section id="watersheds-view" class="workspace-page" hidden>
<div class="workspace-intro"><div><div class="mesh-eyebrow">CCES · ENVIRONMENTAL MONITORING</div><h1>SE Utah Watersheds</h1><p>Surface water, water temperature, groundwater and environmental telemetry.</p></div><button class="workspace-button" type="button" id="watersheds-refresh">Refresh station summaries</button></div>
<div class="workspace-tools"><a href="https://seutahwatersheds.vercel.app/" target="_blank" rel="noopener noreferrer">Full watershed dashboard · history, maps, private login ↗</a></div>
<section class="workspace-section"><div class="overview-heading"><h2>Watershed stations</h2><small>Neon · read-only monitoring feed</small></div><p class="workspace-source">Latest readings for enabled watershed stations, including private stations, visible only to the administrator. The full watershed dashboard retains its existing login and historical charts. Each measurement shows its own timestamp.</p><div id="watershed-stations" class="workspace-grid"></div><div class="overview-heading workspace-section"><h2>Network relays</h2><small>Radio &amp; environmental telemetry</small></div><div id="watershed-relays" class="workspace-grid"></div><p id="watershed-status" class="workspace-status" role="status">Open this workspace to load station summaries.</p></section>
<section class="workspace-section"><div class="overview-heading"><h2>Unassigned Cloudflare sensors</h2><small>D1 · local station feed</small></div><div id="watershed-local" class="workspace-grid"></div><p class="workspace-source">Only sensors not assigned to a client are listed here. Assigned sensors appear in their client workspace.</p></section>
</section>
<section id="admin-view" class="workspace-page" hidden><div class="mesh-eyebrow">CCES · OWNER ONLY</div><h1>Administrative</h1><p>System operations and client onboarding. Gateway controls are separate from client workspaces.</p><div class="workspace-grid workspace-section">
<button type="button" class="workspace-card" data-view="firmware"><small class="workspace-kicker">Gateway operations</small><h3>Firmware</h3><p>Verified releases, OTA approval, heartbeat and audit trail.</p><span class="workspace-open">Open firmware →</span></button>
<button type="button" class="workspace-card" data-view="dm"><small class="workspace-kicker">Gateway operations</small><h3>Auto DM &amp; scheduled polling</h3><p>Missing-AUTO rescue, four scheduled slots, reboot policy and memory diagnostics.</p><span class="workspace-open">Open DM controls →</span></button>
<button type="button" class="workspace-card" data-view="setup"><small class="workspace-kicker">Client administration</small><h3>Setup</h3><p>Create client workspaces, stations and contacts; link mesh nodes and manage gateway tokens.</p><span class="workspace-open">Open setup →</span></button>
</div></section>
<section id="setup-view" class="workspace-page" hidden><div class="workspace-tools"><button type="button" data-view="admin">← Administrative</button></div><div class="mesh-eyebrow">CCES · OWNER ONLY</div><h1>Client &amp; station setup</h1><p>New clients automatically receive a workspace and a navigation link. Create stations directly under each client, then add contacts. Cloudflare Access sign-in permissions remain a separate security step.</p><div id="setup-content"><section class="admin-panel" id="admin" hidden><div class="sectionhead"><h2>Station setup</h2><span>Administrator</span></div><p>Create a client, add its monitoring stations directly, and assign contacts. Each station can contain multiple instruments.</p><details open><summary>Client, station and contact forms</summary><div class="admin-grid">
<form class="formbox" data-route="clients"><h3>1 · New client</h3><div class="fields"><label>Client name<input name="name" required maxlength="120"></label><label>Alert recipient email<input name="alert_email" type="email" required></label></div><button type="submit">Create client</button></form>
<form class="formbox station-builder" id="station-builder" data-route="stations"><h3>2 · Station &amp; instruments</h3>
<p>Create a monitoring station from one or more instrument templates, or enter your own measurements. Each channel has its own label, units and data type.</p>
<label class="builder-label">Edit an existing station (optional)<select id="builder-existing"><option value="">Create new station</option></select></label>
<div class="fields"><label>Client<select name="client_id" data-clients required></select></label><label>Station name<input name="name" required maxlength="120" placeholder="North Creek · bridge"></label>
<label>Station category<input name="category" list="station-categories" required maxlength="80" placeholder="Choose or enter a category"><datalist id="station-categories"><option value="Stream / surface water"><option value="Groundwater"><option value="Temperature"><option value="Weather"><option value="Lift station"><option value="Pump / equipment"><option value="Alarm / contact"><option value="Soil / environmental"><option value="Water quality"><option value="Custom"></datalist></label>
<label>Instrument model(s)<input name="model" maxlength="120" placeholder="HOBO MX2001, DYP-A08, custom"></label>
<label>Connection / data source<input name="connection" list="station-connections" maxlength="100" placeholder="Select or enter connection"><datalist id="station-connections"><option value="HTTP gateway / ESP32"><option value="Meshtastic / RAK"><option value="Bluetooth / HOBO"><option value="RS-485 / Modbus"><option value="SDI-12"><option value="4–20 mA"><option value="Digital contact"><option value="Wi-Fi"><option value="Cellular"><option value="Manual / custom integration"></datalist></label>
<label>Installation notes<input name="notes" maxlength="240" placeholder="Datum, mounting, logger or wiring notes"></label>
<label>Expected report interval, minutes<input name="report_interval_minutes" type="number" min="1" max="1440" value="5" required></label>
<label>Offline threshold, minutes<input name="offline_after_minutes" type="number" min="2" max="10080" value="15" required></label></div>
<div class="builder-flags"><label><input name="alarm_enabled" type="checkbox">Alarm indicator / notification</label><label><input name="pump_enabled" type="checkbox">Dual pump diagnostics</label></div>
<div class="builder-template"><label>Instrument template<select id="builder-template"></select></label><button type="button" id="builder-add-template">Add instrument</button><button type="button" id="builder-add-channel">+ Custom measurement</button></div>
<p class="workspace-source">Mix templates at the same station. Edit each measurement before saving. Keys are the JSON field names your gateway sends; units are labels, not automatic conversions.</p>
<div id="builder-channels"></div><div class="builder-label"><b>Connect existing Cloudflare radio sensors (optional)</b><p>Choose registered nodes to display their live readings and history here. A node can belong to only one client station.</p><div id="builder-mesh-list"></div></div><p id="builder-status" class="workspace-status"></p>
<details class="builder-preview"><summary>Gateway payload example</summary><p>Use the station's unique ingest URL and bearer token. The actual logger or radio must be integrated separately; selecting an instrument does not configure its hardware.</p><pre id="builder-payload"></pre></details>
<div class="workspace-tools"><button type="submit" id="builder-save">Create station</button><button type="button" id="builder-reset">Start a new station</button></div></form>
<form class="formbox" data-route="users"><h3>3 · Client contacts</h3><p>Save their name and email here. Add the same email to the Cloudflare Access policy separately before they can sign in.</p><div class="fields"><label>Client<select name="client_id" data-clients required></select></label><label>Person's name<input name="name" required maxlength="120"></label><label>Email<input name="email" type="email" required></label></div><button type="submit">Save client contact</button></form></div><div id="access-list"></div><div id="key"></div><div id="message" role="status"></div></details></section></div><section class="admin-panel"><h2>Station gateway credentials</h2><p>Reveal or replace existing station credentials only when needed.</p><div id="setup-token-list"></div></section><div id="setup-mesh-content"><details class="mesh-section mesh-admin" id="mesh-remote-panel"><summary>Gateway &amp; node administration <span>Station registration, DM rules, firmware policy</span></summary>
<div class="mesh-heading"><div><p class="mesh-eyebrow">CLOUDFLARE CONTROL</p><h2>Remote management</h2><p>Station registration, existing V9 auto-DM overrides, and signed Heltec firmware policy.</p></div><button type="button" id="mesh-remote-refresh">Refresh controls</button></div>
<div class="mesh-remote-stats" id="mesh-remote-stats">Reading gateway configuration…</div>
<div class="mesh-remote-forms">
<form id="mesh-remote-node"><h3>Add mesh station</h3>
<label>Node ID<input required name="node_id" maxlength="9" placeholder="!1234abcd"></label>
<label>Station name<input required name="long_name" maxlength="80" placeholder="DYP station"></label>
<label>Reading interval (minutes)<select name="minutes"><option value="15">15</option><option value="30">30</option><option value="60">60</option><option value="180">180</option></select></label>
<button type="submit">Register node</button><small>Authorized DYP-A08 nodes synchronize without a firmware flash.</small></form>
<form id="mesh-remote-dm"><h3>Existing auto-DM setting</h3>
<label>V9 watched node number<input required type="number" name="node_num" min="1" max="4294967295"></label>
<label>Missing-data threshold<select name="minutes"><option value="15">15 minutes</option><option value="30">30 minutes</option><option value="45">45 minutes</option><option value="60" selected>60 minutes</option><option value="360">6 hours</option><option value="720">12 hours</option><option value="1440">24 hours</option></select></label>
<label class="mesh-check"><input name="enabled" type="checkbox" checked>Enabled</label>
<button type="submit">Save DM rule</button><small>Only affects nodes already watched by the V9 recovery scheduler.</small></form>
<form id="mesh-remote-ota"><h3>Heltec firmware policy</h3>
<label>Release name<input name="version" maxlength="63" placeholder="v10-2026-11-25"></label>
<label>Approved GitHub BIN URL<input name="url" placeholder="https://raw.githubusercontent.com/…"></label>
<label>SHA-256 checksum<input name="sha" maxlength="64"></label>
<label class="mesh-check"><input id="mesh-ota-enable" name="enabled" type="checkbox">Allow unattended install</label>
<button type="submit">Save firmware policy</button><small id="mesh-ota-note">Locked until matching loader reports ready.</small></form>
</div><p id="mesh-remote-message" role="status"></p>
</details></div></section>
<section id="mesh-view" hidden>
<section class="mesh-hero"><p class="mesh-eyebrow">CANYON COUNTRY ECOLOGICAL SERVICES · MESHTASTIC</p><div class="workspace-tools"><button type="button" data-view="watersheds">← SE Utah Watersheds</button></div><h1>Cloudflare water sensors</h1><p>Water-distance observations from the Cloudflare D1 sensor network.</p><label class="mesh-picker">Station <select id="mesh-station"></select></label></section>
<section class="mesh-section"><div class="mesh-heading"><div><p class="mesh-eyebrow">LATEST OBSERVATIONS</p><h2 id="mesh-title">Station</h2><p id="mesh-subtitle">Waiting for station details</p></div><button id="mesh-refresh" type="button">↻ Refresh readings</button></div><div class="mesh-statusline"><span id="mesh-status" role="status">Loading…</span><span id="mesh-updated">Times shown in Mountain Time</span></div><div id="mesh-cards" class="mesh-readings"></div></section>
<section class="mesh-section"><div class="mesh-heading"><div><p class="mesh-eyebrow">TIME SERIES</p><h2>Measurement history</h2></div><div class="mesh-ranges" role="group" aria-label="Time range"><button data-mesh-hours="24">24 hours</button><button data-mesh-hours="72">3 days</button><button data-mesh-hours="168" aria-pressed="true">7 days</button><button data-mesh-hours="720">30 days</button></div></div><div class="mesh-chart-panel"><div class="mesh-chart-head"><div class="mesh-ranges" role="group" aria-label="Measurement"><button data-mesh-metric="distance" aria-pressed="true">Distance</button><button data-mesh-metric="battery">Battery</button></div><span id="mesh-count">—</span></div><canvas id="mesh-plot" role="img" aria-label="Station measurement history"></canvas><div id="mesh-chart-readout" class="mesh-chart-readout" aria-live="polite">Point to the chart to inspect a reading.</div><p id="mesh-chart-note">Select a station to view its readings.</p></div><div class="mesh-bottom"><div class="mesh-table-panel"><div class="mesh-table-head"><h3>Recent measurements</h3><div><span id="mesh-table-count"></span><button type="button" id="mesh-export" disabled>Download CSV ↓</button></div></div><div class="mesh-table-scroll"><table><thead><tr><th>Received · MT</th><th>Distance · ft</th><th>Stage · ft</th><th>Battery · %</th><th>Battery · V</th></tr></thead><tbody id="mesh-rows"></tbody></table></div></div><aside class="mesh-note"><h3>Instrumentation</h3><dl><dt>Sensor</dt><dd id="mesh-model">—</dd><dt>Water distance</dt><dd>Measured from the sensor to the water surface. Smaller distance generally means rising water if the sensor is fixed.</dd><dt>Stage</dt><dd>Shown only after the station datum is calibrated.</dd><dt>Battery</dt><dd>Radio telemetry may arrive separately from water readings.</dd></dl><p id="mesh-gateway">Gateway status unavailable</p></aside></div></section></section>
<section id="dm-view" hidden><div class="workspace-tools"><button type="button" data-view="admin">← Administrative</button></div>
 <div class="mesh-eyebrow">CCES · HELTEC GATEWAY</div><h1>Automatic DM controls</h1>
 <p class="dm-lead">Set Heltec's missing-AUTO rescue DM switches remotely. <strong>Heltec reported</strong> is the effective schedule actually observed on the radio; <strong>Cloudflare requested</strong> is the saved remote rule. These are separate until the gateway acknowledges the change.</p>
 <div id="dm-stats" aria-live="polite"><div>Loading auto-DM state…</div></div>
 <section class="dm-panel"><div class="mesh-heading"><div><h2>Watched stations</h2><p>Heltec waits a full 60 minutes without an automatic sensor packet before sending a rescue DM. The interval specifies repeated rescue attempts, not how often the RAK sends its own measurements.</p></div><button type="button" id="dm-refresh">Refresh</button></div>
  <div id="dm-message" role="status"></div>
  <div class="dm-table-wrap"><table><thead><tr><th>Node</th><th>Heltec reported</th><th>Cloudflare requested</th><th>Remote state</th><th>Repeat interval</th><th>Save</th></tr></thead><tbody id="dm-rows"></tbody></table></div>
 </section>
 <section class="dm-panel"><h2>Additional scheduled DM polls</h2><p>Heltec can maintain four separate recurring polling slots in addition to the missing-AUTO rescue watchdog.</p><div id="dm-extra">Awaiting Heltec report</div></section>
 <section class="dm-panel"><h2>Remote changes</h2><div id="dm-history">No changes recorded</div></section>
 <p class="dm-lead">Only known V9 auto-DM watchdog nodes are editable. An unreported or outdated Heltec schedule is never represented as confirmed active. Radio firmware, node sample rates and calibration are not changed here.</p>
</section><section id="firmware-view" hidden><div class="workspace-tools"><button type="button" data-view="admin">← Administrative</button></div>
<section class="fw-hero"><div class="mesh-eyebrow">CCES · HELTEC GATEWAY</div><h1>Firmware management</h1><p>Upload, verify, approve, and audit Heltec releases. Firmware installation requires explicit approval; no unattended release is enabled by default.</p></section>
<div class="fw-stats" id="fw-stats" aria-live="polite"><div class="fw-stat">Loading gateway…</div></div>
<div class="fw-actions"><button type="button" id="fw-refresh">Refresh gateway status</button><button type="button" id="fw-disable" class="fw-danger">Disable remote OTA</button></div>
<div class="fw-grid"><section class="fw-panel"><div class="mesh-eyebrow">CLOUDFLARE LIBRARY</div><h2>Upload firmware BIN</h2><p>Stored privately in Cloudflare KV, with SHA-256 checked before saving. Cloudflare-stored releases require a gateway update to support this download host; GitHub releases remain usable now.</p><form id="fw-upload"><label>Release name<input required name="version" maxlength="63" pattern="[A-Za-z0-9][A-Za-z0-9._-]{2,62}" placeholder="heltec-v11-2026-11-25"></label><label>Heltec ESP32-S3 application (.bin)<input required name="bin" type="file" accept=".bin,application/octet-stream"></label><button type="submit">Upload & verify</button></form><p class="fw-hint">Maximum 6 MB. The existing USB recovery loader is never uploaded or overwritten here.</p></section>
<section class="fw-panel"><div class="mesh-eyebrow">GITHUB RELEASES</div><h2>Register GitHub BIN</h2><p>For immediate compatibility with the current Heltec V10 downloader. The server verifies the complete file against its SHA-256 before adding it.</p><form id="fw-github"><label>Release name<input required name="version" maxlength="63" placeholder="heltec-v11-2026-11-25"></label><label>Raw GitHub firmware URL<input required name="url" type="url" placeholder="https://raw.githubusercontent.com/canyoncountryadventure/firmware/…"></label><label>SHA-256<input required name="sha" minlength="64" maxlength="64" pattern="[a-fA-F0-9]{64}" placeholder="64 hexadecimal characters"></label><button type="submit">Verify & register</button></form></section></div>
<div id="fw-message" role="status" aria-live="polite"></div>
<section class="fw-panel fw-wide"><div class="fw-head"><div><div class="mesh-eyebrow">RELEASE LIBRARY</div><h2>Available firmware</h2></div><span id="fw-release-count"></span></div><div id="fw-releases" class="fw-releases"></div><p class="fw-hint">Approving a GitHub release starts a real firmware installation at the gateway's next configuration poll. A previously installed version can be selected for manual recovery, but automatic rollback is not supported.</p></section>
<section class="fw-panel fw-wide"><div class="fw-head"><div><div class="mesh-eyebrow">GATEWAY EVIDENCE</div><h2>Latest updates & audit trail</h2></div><span id="fw-updated"></span></div><div class="fw-grid"><div><h3>Cloudflare check-ins</h3><div id="fw-health"></div></div><div><h3>Administrative actions</h3><div id="fw-history"></div></div></div></section>
</section><section id="lift-view" hidden>
<div class="workspace-tools"><button type="button" data-view="home">← Overview</button><button type="button" id="client-lift-tab" aria-current="page">Stations</button><button type="button" id="client-pump-tab">Pump diagnostics</button></div><section class="hero"><div><div class="eyebrow">CLIENT · MONITORING</div><h1 id="client-title">Client workspace</h1><p class="lift-intro">Each station contains its assigned instruments, current readings and historical data.</p></div><button class="refresh" id="refresh">Refresh status</button></section>
<div id="banner"></div><section class="stats"><div class="stat"><span>Stations</span><strong id="total">—</strong></div><div class="stat"><span>Normal</span><strong id="normal">—</strong></div><div class="stat"><span>Active alarms</span><strong id="alarms" style="color:var(--red)">—</strong></div><div class="stat"><span>Offline</span><strong id="offline" style="color:var(--amber)">—</strong></div></section>
<section id="client-station-overview"><div class="sectionhead"><div><h2>Monitoring stations</h2><span id="updated"></span></div><div class="filters"><label><span class="sr-only">Search stations</span><input id="station-search" type="search" placeholder="Search stations" aria-label="Search stations"></label><select id="site-filter" hidden aria-hidden="true"><option value="">All stations</option></select></div></div><div class="grid" id="stations"></div></section>
<section id="history" class="history" aria-live="polite"><div class="history-head"><div><div class="eyebrow">Station details</div><h2 id="history-title">Recent readings</h2></div><div class="history-actions"><select id="history-range" hidden aria-label="History period"><option value="6">6 hours</option><option value="12">12 hours</option><option value="24" selected>24 hours</option><option value="48">48 hours</option><option value="72">3 days</option><option value="168">7 days</option><option value="336">14 days</option><option value="720">30 days</option></select><button type="button" id="detail-refresh">Refresh readings</button><button type="button" id="export-readings">Download CSV</button><button type="button" class="link" id="close-history">← Stations</button></div></div><div id="history-content"></div></section>
<div class="footer">Data reflects reports received by the gateway. Loss of radio, power or internet can delay alarms. Keep the facility's local alarm and operating procedures in place.</div></section>
<section id="pumps-view" hidden><div class="workspace-tools"><button type="button" data-view="home">← Overview</button><button type="button" id="pump-lift-tab">Stations</button><button type="button" aria-current="page">Pump diagnostics</button></div><div class="eyebrow" id="pump-client-title">CLIENT · PUMP DIAGNOSTICS</div><h1>Pump diagnostics</h1><p class="lift-intro">Compare the two motors using run feedback, accumulated runtime, starts, faults and measured phase currents. The existing alarm contact does not identify which motor ran or why it stopped.</p><div class="diagnostic-toolbar"><label>Station <select id="pump-station" aria-label="Station for pump diagnostics"></select></label><label>Period <select id="pump-range"><option value="24">24 hours</option><option value="168" selected>7 days</option><option value="720">30 days</option></select></label><button type="button" id="pump-refresh">Refresh diagnostics</button></div><div id="pump-results" aria-live="polite"></div><section class="diagnostic-guide"><h2>Signals needed to solve this</h2><ol><li><b>Run feedback for each pump</b> from its contactor auxiliary or controller output: proves whether Pump 2 is commanded and actually energized.</li><li><b>Persistent runtime and start counters for each pump</b> from the controller or gateway: compares duty accurately even when a cycle is shorter than the reporting interval.</li><li><b>Individual fault or overload contacts</b>: ties a trip to the motor instead of the shared high-level alarm.</li><li><b>Phase A/B/C current under load</b> for each three-phase motor, if applicable: shows an imbalance or loss of current. Voltage, overload history and onsite electrical testing are still needed to determine a cause.</li></ol><p>Do not infer motor runtime from five-minute status snapshots. A pump can start and stop between reports.</p></section></section></main>
<script>
let state={clients:[],sites:[],stations:[],alerts:[]},me=null,assigned=[],selectedStation=null,readingCache=[],currentView='home',activeClient=null,initialized=false,loadBusy=false,watershedBusy=false,watershedLoadedAt=0,portfolioBusy=false,watershedSummary=null,portfolioSummary=null;
const scopedStations=()=>state.stations.filter(x=>x.client_id===activeClient);
const scopedSites=()=>state.sites.filter(x=>x.client_id===activeClient);
const stationConfig=st=>{try{return st?.profile_json?JSON.parse(st.profile_json):null}catch{return null}};
const pumpStations=()=>scopedStations().filter(st=>!stationConfig(st)||stationConfig(st).pump_enabled);
const readValues=r=>{try{return r?.measurements_json?JSON.parse(r.measurements_json):{}}catch{return {}}};
const clientRoute=(id,tab='alarms')=>'client/'+id+'/'+tab;
const $=s=>document.querySelector(s), el=(tag,cls,text)=>{const n=document.createElement(tag);if(cls)n.className=cls;if(text!=null)n.textContent=text;return n};
const stamp=t=>t?new Date(t).toLocaleString(): 'Never';
const minutes=t=>t?Math.floor((Date.now()-Date.parse(t))/60000):Infinity;
async function request(path,options={}){const r=await fetch(path,{credentials:'same-origin',...options});const v=await r.json();if(!r.ok)throw Error(v.error||'Request failed');return v}
function selectOptions(selector,values,label){document.querySelectorAll(selector).forEach(s=>{const previous=s.value;s.replaceChildren(el('option','',label));for(const item of values){const o=el('option','',item.name);o.value=item.id;s.append(o)}if(values.some(x=>x.id===previous))s.value=previous})}
function waterFixed(v){return typeof v==='number'&&Number.isFinite(v)?v.toFixed(2):'—'}
function formatChannel(c,v){if(v==null)return '—';if(c.kind==='boolean')return v===true?'On':v===false?'Off':'—';if(c.kind==='number')return typeof v==='number'&&Number.isFinite(v)?(['ft','cfs'].includes(String(c.unit).trim().toLowerCase())?waterFixed(v):Number(v.toFixed(3)).toLocaleString())+(c.unit?' '+c.unit:''):'—';return String(v)}

const externalCache=new Map();
function externalSources(st){return Array.isArray(st.external_sources)?st.external_sources:[]}
function stateHistoryRequest(st,g,hours,force=false){
 const key=st.id+'/'+g.key+'/'+hours,now=Date.now();let cached=externalCache.get(key);
 if(force||!cached||now-cached.at>300000){
  cached={at:now,promise:request('/api/client-state-history?station='+encodeURIComponent(st.id)+'&source='+encodeURIComponent(g.key)+'&hours='+hours).catch(()=>({state:'unavailable',detail:'State feed could not be reached'}))};externalCache.set(key,cached)
 }
 return cached.promise
}
function stateHourlyRows(data){
 const rows=new Map();for(const [key,field] of [['stage','height_ft'],['flow','discharge_cfs']]){
  for(const r of data[key]?.rows||[]){if(!rows.has(r.observed_at))rows.set(r.observed_at,{observed_at:r.observed_at,height_ft:null,discharge_cfs:null});rows.get(r.observed_at)[field]=r.value}
 }
 return [...rows.values()].sort((a,b)=>a.observed_at.localeCompare(b.observed_at))
}
function appendStateHourlyTable(container,data,hours){
 const rows=stateHourlyRows(data),details=el('details'),summary=el('summary','','Raw hourly readings · '+rows.length+' timestamps · '+hours+' hours');details.append(summary);
 details.open=hours===48;if(!rows.length){details.append(el('p','workspace-source','No hourly readings returned. Missing data are not estimated.'));container.append(details);return}
 details.append(el('p','workspace-source','Published state gauge height and discharge; matched by exact observation time. Blank values indicate no observation.'));
 const wrap=el('div','readings-table'),table=el('table'),head=el('tr');for(const title of ['Observed · MT','Raw gauge height · ft','Discharge · cfs'])head.append(el('th','',title));table.append(head);
 for(const r of rows.slice().reverse()){const tr=el('tr');for(const v of [new Date(r.observed_at).toLocaleString('en-US',{timeZone:'America/Denver',timeZoneName:'short'}),waterFixed(r.height_ft),waterFixed(r.discharge_cfs)])tr.append(el('td','',String(v)));table.append(tr)}wrap.append(table);details.append(wrap);
 const btn=el('button','workspace-button','Download raw height + cfs CSV');btn.type='button';btn.onclick=()=>{const csv=[['observed_at_utc','raw_gauge_height_ft','discharge_cfs'],...rows.map(r=>[r.observed_at,r.height_ft??'',r.discharge_cfs??''])].map(r=>r.join(',')).join(String.fromCharCode(13,10));const u=URL.createObjectURL(new Blob([csv],{type:'text/csv;charset=utf-8'})),a=el('a');a.href=u;a.download='utah-gauge-'+data.station_id+'-'+hours+'h-hourly.csv';document.body.append(a);a.click();a.remove();setTimeout(()=>URL.revokeObjectURL(u),1000)};details.append(btn);container.append(details)
}
function externalInstrument(st,g,show48=true){
 const box=el('div','linked-instrument'),status=el('p','workspace-source','Checking state gauge…');
 box.append(el('b','',g.name),el('small','','Utah Division of Water Rights · external diversion telemetry'),status);
 const link=el('a','workspace-button','Open Utah Water Rights map');link.href=g.source_url;link.target='_blank';link.rel='noopener noreferrer';
 const refresh=el('button','workspace-button','Refresh state reading');refresh.type='button';
 const tools=el('div','workspace-tools');tools.append(refresh,link);box.append(tools);
 const history=el('div','linked-history');if(show48){history.append(el('h3','','Last 48 hours'),el('p','workspace-source','Loading hourly state readings…'));box.append(history)}
 const load=async(force=false)=>{
  refresh.disabled=true;
  const [data,recent]=await Promise.all([stateHistoryRequest(st,g,0,force),show48?stateHistoryRequest(st,g,48,force):Promise.resolve(null)]);
  refresh.disabled=false;status.replaceChildren();
  if(data.station_id){
   status.append(el('small','','State station '+data.station_id+' · '+data.station_name));
   for(const [k,label,unit] of [['flow','Hourly discharge','cfs'],['stage','Hourly gauge height','ft'],['daily','Daily mean discharge','cfs']]){
    const series=data[k],v=series?.rows?.at(-1);
    if(v){const old=k!=='daily'&&Date.now()-Date.parse(v.observed_at)>3*3600000;status.append(el('b','',label+': '+waterFixed(v.value)+' '+unit),el('small','',stamp(v.observed_at)+(old?' · Stale (>3h)':'')+(series.stored_fallback?' · Stored state reading':'')))}
    else status.append(el('small','',label+': '+(series?.state==='empty'?'No source readings':'Source unavailable')));
   }
  }else status.append(el('b','','Awaiting verified state reading'),el('small','',data.detail||'Source unavailable'));
  if(show48){history.replaceChildren(el('h3','','Last 48 hours'));if(recent?.station_id){const charts=el('div','trend-grid');for(const [k,label,unit,color] of [['stage','Raw gauge height','ft','#237c72'],['flow','Discharge','cfs','#285e78']]){const series=recent[k];if(series?.state==='unavailable')charts.append(el('p','workspace-alert',label+': source unavailable'));else charts.append(trendChart((series?.rows||[]).map(r=>({received_at:r.observed_at,value:r.value})),'value',label,color,{report_interval_minutes:60},48,unit))}if(recent.stage?.stored_fallback||recent.flow?.stored_fallback)history.append(el('p','workspace-source','Showing stored state observations; live source temporarily unavailable.'));appendStateHourlyTable(history,recent,48);history.append(charts)}else history.append(el('p','workspace-alert','48-hour state history unavailable'))}
 };
 const safeLoad=force=>load(force).catch(e=>{refresh.disabled=false;status.textContent='State display failed: '+e.message;if(show48)history.append(el('p','workspace-alert','Unable to render state history: '+e.message))});refresh.onclick=()=>safeLoad(true);safeLoad(false);return box
}

function stateSyncButton(st,g){
 const wrap=el('div','workspace-tools'),button=el('button','workspace-button','Sync state data'),status=el('small','client-card-time');button.type='button';wrap.append(button,status);
 button.onclick=async()=>{button.disabled=true;status.textContent='Retrieving new observations…';try{
 const result=await request('/api/client-state-sync?station='+encodeURIComponent(st.id)+'&source='+encodeURIComponent(g.key),{method:'POST'});
 externalCache.clear();status.textContent=(result.ok?'Sync complete':result.status==='partial'?'Partial sync':'Sync failed')+' · '+result.changed+' new or changed records';
 if(result.ok){if(selectedStation?.id===st.id)await showReadings(st,false);else draw()}
 else status.textContent+=' · '+result.results.filter(x=>!x.ok).map(x=>x.series+': '+x.error).join('; ');
 }catch(e){status.textContent='Sync failed: '+e.message}finally{button.disabled=false}};
 return wrap
}

function compactExternalInstrument(st,g){
 const box=el('div','client-card-instrument'),metrics=el('div','client-card-metrics'),status=el('small','client-card-time','Loading state readings…');
 const light=el('span','station-light yellow'),source=el('div','station-name');source.append(light,el('small','client-card-source','Utah state gauge'));box.append(source,metrics,status,stateSyncButton(st,g));
 stateHistoryRequest(st,g,0).then(data=>{
  metrics.replaceChildren();const times=[];
  for(const [key,label,unit] of [['stage','Gauge height','ft'],['flow','Discharge','cfs'],['daily','Daily mean','cfs']]){
   const series=data[key],r=series?.rows?.at(-1),item=el('div');
   item.append(el('span','',label),el('b','',r?waterFixed(r.value)+' '+unit:'—'));
   if(r){const stale=key!=='daily'&&Date.now()-Date.parse(r.observed_at)>27*3600000;item.append(el('small','client-card-time',meshFormat(r.observed_at)+(stale?' · Stale':'')+(series.stored_fallback?' · Stored':'')));times.push(r.observed_at)}
   metrics.append(item)
  }
  const newest=data.flow?.rows?.at(-1)||data.stage?.rows?.at(-1);const stale=newest&&Date.now()-Date.parse(newest.observed_at)>27*3600000;light.className='station-light '+(!newest?'red':stale||data.flow?.stored_fallback||data.stage?.stored_fallback?'yellow':'green');light.title=!newest?'No readings':stale?'Stale readings':'State gauge observations';status.textContent=(times.length?'Utah Division of Water Rights':'No stored observations')+' · '+(data.sync?.last_success_at?'Last sync '+meshFormat(data.sync.last_success_at):'No successful daily sync recorded')+(data.sync?.status&&data.sync.status!=='ok'?' · '+data.sync.status:'');
 }).catch(()=>{status.textContent='State readings unavailable'});
 return box
}
function draw(){let alarm=0,offline=0,normal=0,shown=0;const wrap=$('#stations'),siteFilter=$('#site-filter').value,q=$('#station-search').value.trim().toLowerCase();wrap.replaceChildren();for(const station of scopedStations()){
 const site=state.sites.find(x=>x.id===station.site_id),client=state.clients.find(x=>x.id===station.client_id),live=stationLive(station),down=stationDown(station),active=state.alerts.some(x=>x.station_id===station.id&&x.kind==='alarm'),profile=stationConfig(station),links=meshLinks(station),gauges=externalSources(station);
 const invalid=links.some(m=>m.distance_valid===0);
 const low=links.some(m=>m.battery_percent!=null&&m.battery_percent<=20);const status=active?'Alarm active':!live?(gauges.length?'State gauge':'Awaiting report'):down?'Offline':invalid?'Invalid reading':low?'Low battery':profile&&!profile.alarm_enabled?'Reporting':'Normal';
 if(down&&live)offline++;else if(active)alarm++;else if(live)normal++;
 if((siteFilter&&station.site_id!==siteFilter)||(q&&!(station.name+' '+(site?.name||'')+' '+(client?.name||'')).toLowerCase().includes(q)))continue;shown++;
 const card=el('article','card client-station-card'),top=el('div','cardtop');
 const light=el('span','station-light '+(active||down?'red':!live||invalid||links.some(m=>m.battery_percent!=null&&m.battery_percent<=20)?'yellow':'green'));light.title=status;light.setAttribute('aria-label',status);const name=el('div','station-name');name.append(light,el('h3','',station.name));top.append(name,el('span','pill'+(active?' bad':down||invalid?' warn':''),status));card.append(top);
 const values=readValues({measurements_json:station.latest_measurements}),items=[];
 if(profile){for(const c of profile.channels){if(links.length&&['distance_ft','stage_ft'].includes(c.key))continue;if(values[c.key]!=null)items.push([c.label,formatChannel(c,values[c.key])])}if(station.latest_level!=null)items.push(['Level',waterFixed(station.latest_level)]);if(station.latest_battery!=null)items.push(['Battery',station.latest_battery]);if(profile.alarm_enabled)items.push(['Alarm',active?'Active':station.commissioned?'Clear':'Not reported']);}
 else if(!links.length&&!gauges.length){items.push(['Level',waterFixed(station.latest_level)],['Battery',station.latest_battery??'—'])}
 const addMetrics=(parent,rows)=>{if(!rows.length)return;const grid=el('div','client-card-metrics');for(const [label,val] of rows){const block=el('div');block.append(el('span','',label),el('b','',String(val)));grid.append(block)}parent.append(grid)};
 addMetrics(card,items);
 if(station.last_seen_at)card.append(el('small','client-card-time','Last report · '+meshFormat(station.last_seen_at)));
 for(const m of links){const box=el('div','client-card-instrument');box.append(el('small','client-card-source',m.long_name+' · '+m.sensor_model));
 addMetrics(box,[['Distance',meshDistance(m)],['Stage',meshStage(m)],...(!gauges.length?[['Discharge','— cfs']]:[]),['Battery',m.battery_percent==null?'—':m.battery_percent+'%']]);
 box.append(el('small','client-card-time',m.water_at?'Water · '+meshFormat(m.water_at):'No water report'),el('small','client-card-time',m.battery_at?'Battery · '+meshFormat(m.battery_at):'No battery report'));card.append(box)}
 for(const g of gauges)card.append(compactExternalInstrument(station,g));
 if(!items.length&&!links.length&&!gauges.length)card.append(el('small','client-card-time','Awaiting first report'));
 const tools=el('div','client-card-tools'),more=el('button','link','View history →');more.type='button';more.onclick=()=>{if(gauges.length)$('#history-range').value='48';showReadings(station)};tools.append(more);card.append(tools);wrap.append(card)}
if(!shown)wrap.append(el('div','empty',scopedStations().length?'No stations match these filters.':'No stations configured for this client yet. Administrators can add stations in Setup.'));
$('#total').textContent=scopedStations().length;$('#normal').textContent=normal;$('#alarms').textContent=alarm;$('#offline').textContent=offline;$('#updated').textContent='Updated '+new Date().toLocaleTimeString();
const banner=$('#banner');banner.replaceChildren();if(alarm||offline)banner.append(el('div','notice',alarm+' active alarm(s), '+offline+' station(s) offline. Confirm conditions onsite.'));else if(scopedStations().length&&!scopedStations().some(stationLive))banner.append(el('div','notice',scopedStations().length+' station(s) configured · awaiting first gateway reports.'));
selectOptions('[data-clients]',state.clients,'Select a client');selectOptions('[data-sites]',state.sites.map(x=>({...x,name:(state.clients.find(c=>c.id===x.client_id)?.name||'Client')+' · '+x.name})),'Select a site');selectOptions('#site-filter',scopedSites(),'All sites')}


function meshTime(v){if(!v)return NaN;const s=String(v).replace(' ','T');return Date.parse(/(?:Z|[+-][0-9]{2}:[0-9]{2})$/i.test(s)?s:s+'Z')}
function meshFormat(v){const t=meshTime(v);return Number.isFinite(t)?new Intl.DateTimeFormat('en-US',{timeZone:'America/Denver',month:'short',day:'numeric',hour:'numeric',minute:'2-digit',timeZoneName:'short'}).format(t):'No report'}
let meshData=null,meshSelection=null,meshMetric='distance',meshHours=168;
const meshNode=()=>meshData?.stations.find(s=>String(s.node_num)===String(meshSelection));
const meshFeet=mm=>Number(mm)/304.8;
function meshCard(label,value,unit,time,foot){const card=el('article','mesh-reading');card.append(el('div','label',label));const val=el('div','value',value);if(unit)val.append(el('span','',unit));card.append(val,el('p','time',time),el('div','foot',foot));return card}
function renderMesh(){const data=meshData,node=meshNode();if(!data||!node)return;const obs=data.observations.filter(r=>r.node_num===node.node_num).sort((a,b)=>meshTime(a.received_at)-meshTime(b.received_at)),bat=data.batteries.filter(r=>r.node_num===node.node_num).sort((a,b)=>meshTime(a.received_at)-meshTime(b.received_at)),last=obs.at(-1),battery=bat.filter(r=>r.battery_percent!=null).at(-1)||bat.filter(r=>r.battery_voltage!=null).at(-1),waterAge=meshTime(last?.received_at),age=Number.isFinite(waterAge)?Math.round((Date.now()-waterAge)/60000):Infinity;
const status=age===Infinity?(node.last_received_at?'No water reports in selected period':'Awaiting first water report'):age>Math.max(60,node.report_interval_minutes*3)?'Water reporting stale':'Receiving water reports';$('#mesh-title').textContent=node.long_name;$('#mesh-subtitle').textContent=node.node_id+' · '+node.sensor_model+' · expected interval '+node.report_interval_minutes+' minutes';$('#mesh-status').textContent=status+' · '+(last?'last water reading '+meshFormat(last.received_at):(node.last_received_at?'last received '+meshFormat(node.last_received_at):'no water observations received'));$('#mesh-updated').textContent='Checked '+meshFormat(new Date().toISOString());
$('#mesh-cards').replaceChildren(meshCard('Water distance',last?.distance_mm!=null?meshFeet(last.distance_mm).toFixed(2):'—','ft',last?meshFormat(last.received_at):'Awaiting water reading','Sensor-to-water distance · smaller means water is closer to the sensor'),meshCard('Stage',last?.stage_calibrated===1&&last.stage_mm!=null?meshFeet(last.stage_mm).toFixed(2):'—',last?.stage_calibrated===1&&last.stage_mm!=null?'ft':'',last?.stage_calibrated===1?meshFormat(last.received_at):'Datum not calibrated','Stage appears after a station-specific reference is set'),meshCard('Radio battery',battery?.battery_percent!=null?Number(battery.battery_percent).toFixed(0):battery?.battery_voltage!=null?Number(battery.battery_voltage).toFixed(2):'—',battery?.battery_percent!=null?'%':battery?.battery_voltage!=null?'V':'',battery?meshFormat(battery.received_at):'Awaiting device telemetry',battery?.battery_voltage!=null?Number(battery.battery_voltage).toFixed(2)+' V reported':'Battery voltage not reported'));
$('#mesh-model').textContent=node.sensor_model;$('#mesh-gateway').textContent=data.gateway?'Gateway last checked in '+meshFormat(data.gateway.received_at)+(data.gateway.firmware?' · '+data.gateway.firmware:''):'No gateway check-in recorded';const hasPercent=bat.some(r=>r.battery_percent!=null),samples=meshMetric==='distance'?obs.filter(r=>r.distance_mm!=null).map(r=>({time:meshTime(r.received_at),value:meshFeet(r.distance_mm)})):bat.filter(r=>hasPercent?r.battery_percent!=null:r.battery_voltage!=null).map(r=>({time:meshTime(r.received_at),value:Number(hasPercent?r.battery_percent:r.battery_voltage)})),units=meshMetric==='distance'?'ft':hasPercent?'%':'V';$('#mesh-count').textContent=samples.length+' '+(meshMetric==='distance'?'water readings':'battery packets')+' in selected range';drawMeshPlot(samples,units,node.report_interval_minutes,meshHours);$('#mesh-chart-note').textContent=meshMetric==='distance'?'Sensor-to-water distance in feet. Lower values mean water is closer to the sensor. Lines stop across reporting gaps; stage requires calibration.':'Radio battery telemetry in '+(units==='%'?'percent':'volts')+'. It may arrive separately from water readings.';
const rows=$('#mesh-rows');rows.replaceChildren();const recent=obs.slice(-40).reverse();$('#mesh-table-count').textContent=obs.length+' water reports · '+bat.length+' device packets';$('#mesh-export').disabled=!obs.length;if(!recent.length){const tr=el('tr'),td=el('td','','No water observations in this range');td.colSpan=5;tr.append(td);rows.append(tr)}for(const r of recent){const tr=el('tr'),prior=bat.filter(b=>meshTime(b.received_at)<=meshTime(r.received_at)).at(-1);for(const value of [meshFormat(r.received_at),r.distance_mm!=null?meshFeet(r.distance_mm).toFixed(2):'—',r.stage_calibrated===1&&r.stage_mm!=null?meshFeet(r.stage_mm).toFixed(2):'—',prior?.battery_percent!=null?Number(prior.battery_percent).toFixed(0):'—',prior?.battery_voltage!=null?Number(prior.battery_voltage).toFixed(2):'—'])tr.append(el('td','',String(value)));rows.append(tr)}}
function drawMeshPlot(points,units,interval,hours){const canvas=$('#mesh-plot'),rect=canvas.getBoundingClientRect(),dpr=Math.min(devicePixelRatio||1,2),width=Math.max(rect.width,320),height=Math.max(rect.height,240);canvas.width=Math.round(width*dpr);canvas.height=Math.round(height*dpr);const c=canvas.getContext('2d');c.scale(dpr,dpr);c.fillStyle='#fff';c.fillRect(0,0,width,height);const left=58,right=18,top=18,bottom=36,w=width-left-right,h=height-top-bottom;c.font='11px Arial';c.textAlign='right';c.fillStyle='#62717c';c.strokeStyle='#e3e8ec';c.lineWidth=1;const valid=points.filter(p=>Number.isFinite(p.time)&&Number.isFinite(p.value)).sort((a,b)=>a.time-b.time),now=Date.now(),minTime=now-hours*3600000,values=valid.map(p=>p.value),vmin=values.length?Math.min(...values):0,vmax=values.length?Math.max(...values):1,pad=Math.max((vmax-vmin)*.15,units==='ft'?.05:units==='%'?2:.05),lo=vmin-pad,hi=vmax+pad;for(let i=0;i<4;i++){const yy=top+i*h/3;c.beginPath();c.moveTo(left,yy);c.lineTo(width-right,yy);c.stroke();c.fillText((hi-(hi-lo)*i/3).toFixed(units==='V'?2:units==='ft'?2:0),left-9,yy+4)}const fx=t=>left+(t-minTime)/(hours*3600000)*w,fy=v=>top+(hi-v)/(hi-lo)*h;c.textAlign='left';c.fillText(new Intl.DateTimeFormat('en-US',{timeZone:'America/Denver',month:'short',day:'numeric'}).format(minTime),left,height-10);c.textAlign='right';c.fillText(new Intl.DateTimeFormat('en-US',{timeZone:'America/Denver',month:'short',day:'numeric'}).format(now),width-right,height-10);if(!valid.length){c.textAlign='center';c.font='13px Arial';c.fillText('No measurements in this range',width/2,height/2);$('#mesh-chart-readout').textContent='No measurements in this range.';canvas.onpointermove=null;return}c.strokeStyle='#285e78';c.lineWidth=2.5;c.beginPath();let prior=null;for(const p of valid){const px=fx(p.time),py=fy(p.value);if(prior&&p.time-prior.time<=Math.max(20,interval*3)*60000)c.lineTo(px,py);else c.moveTo(px,py);prior=p}c.stroke();c.fillStyle='#285e78';for(const p of valid.slice(-200)){c.beginPath();c.arc(fx(p.time),fy(p.value),3,0,Math.PI*2);c.fill()}const readout=$('#mesh-chart-readout');readout.textContent='Point to the chart to inspect a reading.';canvas.onpointermove=e=>{const x=e.clientX-canvas.getBoundingClientRect().left,target=minTime+(x-left)/w*hours*3600000,nearest=valid.reduce((a,b)=>Math.abs(b.time-target)<Math.abs(a.time-target)?b:a);readout.textContent=meshFormat(new Date(nearest.time).toISOString())+' · '+nearest.value.toFixed(units==='V'?2:units==='ft'?2:0)+' '+units};canvas.onpointerleave=()=>{readout.textContent='Point to the chart to inspect a reading.'}}
async function loadMesh(){const selector=$('#mesh-station');$('#mesh-status').textContent='Loading water telemetry…';try{const data=await request('/api/mesh?hours='+meshHours);meshData=data;const previous=meshSelection;selector.replaceChildren();for(const n of data.stations){const option=document.createElement('option');option.value=n.node_num;option.textContent=n.long_name;selector.append(option)}meshSelection=data.stations.some(n=>String(n.node_num)===String(previous))?previous:data.stations[0]?.node_num;if(meshSelection==null){$('#mesh-status').textContent='No mesh stations registered';$('#mesh-cards').replaceChildren();return}selector.value=meshSelection;renderMesh()}catch(error){$('#mesh-status').textContent='Could not load mesh data: '+error.message;$('#mesh-cards').replaceChildren()}}

let meshRemoteSnapshot=null;
async function loadMeshRemote(){
 const panel=$('#mesh-remote-panel');if(!panel)return;
 if(me?.role!=='admin')return;
 try{
  const r=await request('/api/mesh/remote');meshRemoteSnapshot=r;
  const stats=$('#mesh-remote-stats');stats.replaceChildren();
  const stamp=r.health?.received_at?Date.parse(r.health.received_at.replace(' ','T')+'Z'):0;
  const ready=!!r.health?.note?.includes('loader_ready=1')&&(Date.now()-stamp)<1800000;
  for(const [label,value] of [['Cloudflare version',r.gateway?.version??'—'],['Registered nodes',r.stations.length],['Gateway heartbeat',stamp?meshFormat(r.health.received_at):'Never'],['Recovery loader',ready?'READY':'NOT VERIFIED'],['Remote OTA',r.gateway?.ota_enabled?'ENABLED':'OFF']]){
   const chip=el('div','mesh-remote-chip');chip.append(el('small','',label),el('strong','',String(value)));stats.append(chip)
  }
  const f=$('#mesh-remote-ota');
  if(!f.contains(document.activeElement)){
   f.elements.version.value=r.gateway?.ota_version||'';
   f.elements.url.value=r.gateway?.ota_url||'';
   f.elements.sha.value=r.gateway?.ota_sha256||'';
   f.elements.enabled.checked=!!r.gateway?.ota_enabled;
  }
  $('#mesh-ota-enable').disabled=!ready&&!r.gateway?.ota_enabled;
  $('#mesh-ota-note').textContent=ready?'Loader authenticated by gateway heartbeat. Only enable after hardware recovery test.':'OTA locked: matching CCA loader has not checked in during the past 30 minutes.';
 }catch(e){$('#mesh-remote-stats').textContent='Cannot load remote controls: '+e.message}
}
async function saveMeshRemote(payload){
 const status=$('#mesh-remote-message');status.textContent='Saving…';
 try{
  const r=await request('/api/mesh/remote',{method:'POST',headers:{'content-type':'application/json'},body:JSON.stringify(payload)});
  status.textContent='Saved as Cloudflare configuration '+r.version+'. Heltec polls within five minutes.';
  await loadMeshRemote();await loadMesh();
 }catch(e){status.textContent='Not saved: '+e.message}
}
$('#mesh-remote-panel').addEventListener('toggle',e=>{if(e.target.open)loadMeshRemote()});
$('#mesh-remote-refresh').onclick=loadMeshRemote;
$('#mesh-remote-node').onsubmit=e=>{e.preventDefault();const f=e.currentTarget;saveMeshRemote({action:'add_node',node_id:f.elements.node_id.value,long_name:f.elements.long_name.value,report_interval_minutes:Number(f.elements.minutes.value)})};
$('#mesh-remote-dm').onsubmit=e=>{e.preventDefault();const f=e.currentTarget;saveMeshRemote({action:'set_dm',node_num:Number(f.elements.node_num.value),interval_minutes:Number(f.elements.minutes.value),enabled:f.elements.enabled.checked})};
$('#mesh-remote-ota').onsubmit=e=>{e.preventDefault();const f=e.currentTarget;const enabled=f.elements.enabled.checked;if(enabled&&!confirm('Authorize unattended installation only after the CCA loader and recovery procedure have been tested?'))return;saveMeshRemote({action:'set_firmware',ota_enabled:enabled,ota_version:f.elements.version.value,ota_url:f.elements.url.value,ota_sha256:f.elements.sha.value})};

const dmWatched=[
 [1949224949,'Pack Creek','water + HOBO'],[1695962694,'South Cottonwood (lost)','water'],
 [1683604927,'Mill Creek','MX2001'],[2004386937,'Matheson Groundwater','MX2001'],
 [2425602407,'Cottonwood Relay','temperature'],[3044869407,'Hidden Valley','temperature'],
 [1577197109,'Fishlake Hightop','temperature'],[647393146,'Seed Relay 1','temperature'],
 [2650172798,'Thousand Lake Mountain','temperature'],[4241345683,'Mini Me','temperature']
];
let dmData=null;
function dmTime(s){if(!s)return 'Never';const d=new Date(s.replace(' ','T')+'Z');return isNaN(d)?String(s):d.toLocaleString('en-US',{timeZone:'America/Denver',month:'short',day:'numeric',hour:'numeric',minute:'2-digit'})}
function dmTile(a,b){const x=el('div');x.append(el('small','',a),el('strong','',String(b)));return x}
function renderDm(){
 const d=dmData;if(!d)return;
 const g=d.gateway||{},h=d.health||{},report=d.reported||null,snap=report?.snapshot||null;
 const t=report?.reported_at?Date.parse(report.reported_at.replace(' ','T')+'Z'):0;
 const fresh=!!t&&Date.now()-t<30*60*1000,synced=fresh&&Number(report.config_version)>=Number(g.version);
 $('#dm-stats').replaceChildren(dmTile('Cloudflare config','Version '+(g.version??'—')),
  dmTile('Gateway last seen',dmTime(h.received_at)),
  dmTile('Heltec schedule',report?dmTime(report.reported_at)+(fresh?' · fresh':' · stale'):'Awaiting V12'),
  dmTile('Remote settings',synced?'Confirmed applied':fresh?'Awaiting config acknowledgment':'Unconfirmed'),
  dmTile('Estimated boot time',dmTime(h.estimated_boot_at||d.reset?.estimated_boot_at)),
  dmTile('Last reset cause',d.reset?(['Unknown','POWERON','EXTERNAL','SOFTWARE','PANIC','INT_WDT','TASK_WDT','WDT','DEEPSLEEP','BROWNOUT'][Number(d.reset.reset_reason)]||'Code '+d.reset.reset_reason)+(String(d.reset.detail||'').includes('Prev event:12H_REBOOT')?' · scheduled':''):'Not yet reported'),
  dmTile('Reset evidence received',dmTime(d.reset?.received_at)),
  dmTile('Uptime',h.uptime_seconds==null?'Unknown':Math.floor(h.uptime_seconds/3600)+'h '+Math.floor(h.uptime_seconds%3600/60)+'m'),
  dmTile('Last accepted upload age',String(h.note||'').split('upload_age_s=')[1]?.split(',')[0]||'Not reported'));
 const overrides=new Map((d.overrides||[]).map(x=>[Number(x.node_num),x]));
 const tbody=$('#dm-rows');tbody.replaceChildren();
 const watches=snap?.watches||[];
 for(const [id,name,streams] of dmWatched){
  const actual=watches.filter(x=>Number(x.node)===id),rule=overrides.get(id);
  const node=el('td');node.append(el('strong','',name),el('small','',id+' · '+streams));
  const reported=el('td');
  reported.append(el('strong','',actual.length?(actual.some(x=>x.enabled)?'ON':'OFF')+' · '+[...new Set(actual.map(x=>x.interval_minutes))].join('/')+' min':'Not reported'));
  if(actual.length&&!synced)reported.append(el('small','',fresh?'Policy may be pending':'Stale gateway report'));
  const requested=el('td','',rule?(rule.enabled?'ON':'OFF')+' · '+rule.interval_minutes+' min':'No Cloudflare override');
  const status=el('td'),select=el('select');for(const [v,label] of [['1','ON'],['0','OFF']]){const o=el('option','',label);o.value=v;select.append(o)}
  select.value=rule?(rule.enabled?'1':'0'):actual.length?(actual.some(x=>x.enabled)?'1':'0'):'0';status.append(select);
  const interval=el('td'),sel=el('select');
  for(const n of [15,30,45,60,360,720,1440]){const o=el('option','',n>=60&&n%60===0?n/60+' hr':n+' min');o.value=String(n);sel.append(o)}
  sel.value=String(rule?.interval_minutes||actual[0]?.interval_minutes||60);interval.append(sel);
  const actions=el('td'),btn=el('button','','Save');btn.type='button';
  btn.onclick=async()=>{
   const enabled=select.value==='1',interval_minutes=Number(sel.value);
   if(!confirm('Set '+name+' auto-DM '+(enabled?'ON':'OFF')+' with '+interval_minutes+' min repeat interval?'))return;
   btn.disabled=true;$('#dm-message').textContent='Saving '+name+'…';
   try{
    const x=await request('/api/mesh/dm',{method:'POST',headers:{'content-type':'application/json'},body:JSON.stringify({node_num:id,enabled,interval_minutes})});
    $('#dm-message').textContent=x.unchanged?'Already saved.':'Cloudflare config V'+x.version+' saved; awaiting radio report.';
    await loadDm(true);
   }catch(e){$('#dm-message').textContent='Not saved: '+e.message}
   finally{btn.disabled=false}
  };
  actions.append(btn);
  const tr=el('tr');tr.append(node,reported,requested,status,interval,actions);tbody.append(tr);
 }
 renderV14Scheduled(d);
 const hist=$('#dm-history');hist.replaceChildren();
 if(!(d.actions||[]).length)hist.textContent='No remote changes recorded.';
 else for(const x of d.actions)hist.append(el('p','',dmTime(x.created_at)+' · '+(dmWatched.find(n=>n[0]===Number(x.node_num))?.[1]||x.node_num)+' · '+(x.enabled?'ON':'OFF')+' · '+x.interval_minutes+' min'));
}
function renderV14Scheduled(d){
 const extra=$('#dm-extra');if(extra.dataset.editing==='1')return;extra.replaceChildren();
 const c=d.scheduled,report=d.reported,snap=report?.snapshot,active=report?.firmware==='HELTEC-GATEWAY-V14';
 if(!c){extra.textContent='V14 schedule controls not available';return}
 let h={};try{h=JSON.parse(d.health?.v14_json||'{}')}catch{}
 const dirty=active&&snap?.schedule_dirty, conflict=active&&snap?.schedule_conflict;
 extra.append(el('p','',active?'Device schedule revision '+(snap?.schedule_revision??'—')+' · Cloud revision '+c.revision+(conflict?' · CONFLICT':dirty?' · local edit pending':''): 'V14 not installed. Desired settings will remain pending.'));
 if(active&&snap?.schedule_storage_error)extra.append(el('p','','Device could not save settings to flash.'));
 const form=el('div'),rows=[];
 const mkSelect=(options,value)=>{const s=el('select');for(const [v,label] of options){const o=el('option','',String(label));o.value=String(v);s.append(o)}s.value=String(value);return s};
 const mark=()=>{extra.dataset.editing='1'};
 for(let i=0;i<4;i++){
  const desired=c.slots[i],actual=snap?.configured_polls?.[i],line=el('div');
  line.style.cssText='display:grid;grid-template-columns:minmax(100px,1fr) repeat(3,minmax(90px,1fr));gap:8px;align-items:center;margin:10px 0';
  const node=mkSelect([[0,'OFF'],...dmWatched.map(x=>[x[0],x[1]])],desired.node);
  const minutes=mkSelect([15,30,45,60,180,360,720,1440].map(n=>[n,n>=60&&n%60===0?n/60+' hr':n+' min']),desired.interval_minutes||60);
  const mode=mkSelect([[0,'READ'],[1,'WATER'],[2,'BOTH']],desired.mode);
  const adjust=()=>{const id=Number(node.value);const allowed=id===1949224949?[0,1,2]:id===1695962694?[1]:[0];for(const o of mode.options)o.disabled=!allowed.includes(Number(o.value));if(!allowed.includes(Number(mode.value)))mode.value=String(allowed[0]);minutes.disabled=mode.disabled=id===0};
  adjust();node.onchange=()=>{adjust();mark()};minutes.onchange=mode.onchange=mark;
  line.append(el('strong','','Slot '+(i+1)),node,minutes,mode);
  form.append(line);
  const age=x=>x==null?'—':Math.floor(x/60)+'m '+x%60+'s';
  form.append(el('small','',actual&&actual.node?'Device: '+(dmWatched.find(x=>x[0]===actual.node)?.[1]||actual.node)+' · '+actual.interval_minutes+'m '+(['READ','WATER','BOTH'][actual.mode])+' · request age '+age(actual.last_request_age_seconds)+' · reply age '+age(actual.last_reply_age_seconds)+' · next due '+age(actual.next_due_seconds)+' · '+(['never','requested','reply queued','timeout / partial','coalesced'][actual.result]||'not reported'):'Device: OFF or not reported'));
  rows.push({node,minutes,mode});
 }
 extra.append(form);
 const buttons=el('div');buttons.style.cssText='display:flex;flex-wrap:wrap;gap:8px;margin:12px 0';
 const slots=()=>rows.map(r=>{const node=Number(r.node.value);return {node,interval_minutes:node?Number(r.minutes.value):0,mode:node?Number(r.mode.value):0}});
 const save=async(action,btn)=>{if(action==='force_cloud'&&!confirm('Explicitly replace pending local radio settings?'))return;if(action==='use_device'&&!confirm('Adopt the pending device settings as the new cloud schedule?'))return;
  btn.disabled=true;try{await request('/api/mesh/scheduled',{method:'POST',headers:{'content-type':'application/json'},body:JSON.stringify({action,expected_revision:c.revision,slots:slots()})});extra.dataset.editing='0';$('#dm-message').textContent='Schedule saved; awaiting V14 confirmation.';await loadDm(true)}catch(e){$('#dm-message').textContent='Schedule not saved: '+e.message}finally{btn.disabled=false}};
 for(const [label,action] of [['Save four slots','save_slots'],['Adopt device edits','use_device'],['Force dashboard values','force_cloud']]){const b=el('button','',label);b.type='button';b.disabled=(action==='save_slots'&&dirty)||(action==='use_device'&&!dirty);b.onclick=()=>save(action,b);buttons.append(b)}
 const cancel=el('button','','Discard unsaved edits');cancel.type='button';cancel.onclick=()=>{extra.dataset.editing='0';renderV14Scheduled(dmData)};buttons.append(cancel);extra.append(buttons);
 extra.append(el('h3','','Gateway production controls'));
 const control=el('div');const verbose=el('input');verbose.type='checkbox';verbose.checked=c.verbose_diagnostics;verbose.onchange=mark;
 const label=el('label');label.append(verbose,document.createTextNode(' Verbose five-minute diagnostics (temporary)'));
 const reboot=mkSelect([[0,'OFF'],[12,'12 hours'],[24,'24 hours'],[168,'7 days']],c.preventive_reboot_hours);reboot.onchange=mark;
 const ctl=el('button','','Save gateway controls');ctl.type='button';
 ctl.onclick=async()=>{ctl.disabled=true;try{await request('/api/mesh/scheduled',{method:'POST',headers:{'content-type':'application/json'},body:JSON.stringify({action:'controls',expected_revision:c.control_revision,verbose_diagnostics:verbose.checked,preventive_reboot_hours:Number(reboot.value)})});extra.dataset.editing='0';$('#dm-message').textContent='Gateway controls saved; awaiting confirmation.';await loadDm(true)}catch(e){$('#dm-message').textContent='Controls not saved: '+e.message}finally{ctl.disabled=false}};
 control.append(label,el('span','',' Preventive reboot '),reboot,ctl);extra.append(control);
 extra.append(el('p','',active?'Reported: '+(h.verbose_diagnostics?'verbose':'normal')+' · preventive '+(h.preventive_reboot_hours===0?'OFF':h.preventive_reboot_hours+'h')+' · boot '+(h.boot??'—')+' · HTTP config '+(h.config_http??'—')+', health '+(h.health_http??'—')+', legacy '+(h.legacy_http??'—'):'Awaiting V14 compact heartbeat'));
 if(h.heap)extra.append(el('p','','RAM free / largest / min: '+[h.heap.free,h.heap.largest,h.heap.minimum].map(n=>Math.round(n/1024)+' KiB').join(' / ')+' · PSRAM '+Math.round(h.heap.psram/1024)+' KiB'));
 const history=el('details'),summary=el('summary','','Recent memory history'),hist=el('div');history.append(summary,hist);extra.append(history);
 history.ontoggle=async()=>{if(!history.open||hist.childNodes.length)return;try{const r=await request('/api/mesh/scheduled/history');const samples=r.samples||[];if(!samples.length){hist.textContent='Awaiting V14 health samples';return}
  const svg=document.createElementNS('http://www.w3.org/2000/svg','svg');svg.setAttribute('viewBox','0 0 600 180');svg.style.cssText='width:100%;max-width:680px';
  const top=Math.max(1,...samples.map(x=>x.heap.free),...samples.map(x=>x.heap.largest),...samples.map(x=>x.heap.minimum));
  for(const [field,color] of [['free','#6ee1c7'],['largest','#f3c57c'],['minimum','#ff786e']]){const line=document.createElementNS('http://www.w3.org/2000/svg','polyline');line.setAttribute('fill','none');line.setAttribute('stroke',color);line.setAttribute('stroke-width','2');line.setAttribute('points',samples.map((x,i)=>(10+i*580/Math.max(1,samples.length-1))+','+(170-160*x.heap[field]/top)).join(' '));svg.append(line)}
  hist.append(svg,el('small','','Internal RAM: free (teal), largest block (amber), lifetime low (red). '+samples.length+' samples, '+dmTime(samples[0].received_at)+' to '+dmTime(samples[samples.length-1].received_at)+'.'));
 }catch(e){hist.textContent='History unavailable: '+e.message}};
}
async function loadDm(silent=false){if(me?.role!=='admin')return;try{dmData=await request('/api/mesh/dm');renderDm();if(!silent)$('#dm-message').textContent='Updated '+new Date().toLocaleTimeString()}catch(e){$('#dm-message').textContent='Unable to load auto DM controls: '+e.message}}
$('#dm-refresh').onclick=()=>loadDm();
setInterval(()=>{if(!$('#dm-view').hidden)loadDm(true)},45000);


function workspaceCard(kicker,title,description,action,metrics=[]){
 const card=el('button','workspace-card');card.type='button';const heading=el('div','station-name'),offline=metrics.find(r=>r[0]==='Offline'),alarms=metrics.find(r=>r[0]==='Alarms'),reporting=metrics.find(r=>r[0]==='Reporting');if(offline||alarms){const light=el('span','station-light '+(Number(offline?.[1])>0||Number(alarms?.[1])>0?'red':Number(reporting?.[1])>0?'green':'yellow'));light.title='Workspace reporting status';heading.append(light)}heading.append(el('h3','',title));card.append(el('small','workspace-kicker',kicker),heading,el('p','',description));
 if(metrics.length){const grid=el('div','workspace-metrics');for(const [label,value,cls] of metrics){const item=el('div');item.append(el('small','',label),el('strong',cls||'',String(value)));grid.append(item)}card.append(grid)}
 card.append(el('span','workspace-open','Open workspace →'));card.onclick=action;return card
}
function meshLinks(st){return Array.isArray(st.mesh_links)?st.mesh_links:[]}
function meshFresh(m,st){return !!m.enabled&&Number.isFinite(meshTime(m.water_at))&&Date.now()-meshTime(m.water_at)<st.offline_after_minutes*60000}
function stationLive(st){return !!st.commissioned||meshLinks(st).some(m=>m.water_at||m.battery_at)}
function stationDown(st){const links=meshLinks(st);return links.length?links.some(m=>!meshFresh(m,st)):!!st.commissioned&&minutes(st.last_seen_at)>=st.offline_after_minutes}
function meshDistance(m){return m.distance_valid===1&&m.distance_mm!=null?waterFixed(m.distance_mm/304.8)+' ft':m.water_at?'Invalid reading':'Not reported'}
function meshStage(m){return m.stage_calibrated===1&&m.stage_mm!=null?waterFixed(m.stage_mm/304.8)+' ft':'Not calibrated'}
function clientStats(clientId){
 const stations=state.stations.filter(s=>s.client_id===clientId);
 return {stations:stations.length,reporting:stations.filter(s=>stationLive(s)&&!stationDown(s)).length,awaiting:stations.filter(s=>!stationLive(s)).length,offline:stations.filter(s=>stationLive(s)&&stationDown(s)).length,alerts:state.alerts.filter(a=>a.client_id===clientId&&a.kind==='alarm').length}
}
function renderWorkspaceNav(){
 const nav=$('#workspace-nav');nav.replaceChildren();
 for(const c of state.clients){const b=el('button','',c.name==='Fishlake NF'?'Fishlake':c.name);b.type='button';b.dataset.view=clientRoute(c.id);nav.append(b)}
 document.querySelectorAll('[data-owner]').forEach(b=>b.hidden=me?.role!=='admin');markWorkspaceNav()
}
function markWorkspaceNav(){
 document.querySelectorAll('.nav [data-view]').forEach(b=>{
  const target=b.dataset.view;
  const active=target===currentView||(target==='watersheds'&&currentView==='mesh')||(target==='admin'&&['setup','firmware','dm'].includes(currentView))||(activeClient&&target===clientRoute(activeClient)&&['lift','pumps'].includes(currentView));
  if(active)b.setAttribute('aria-current','page');else b.removeAttribute('aria-current')
 })
}
function updateHomeLift(){
 $('#home-clients').textContent=state.clients.length;$('#home-lifts').textContent=state.stations.length;$('#home-lifts-note').textContent=state.stations.filter(stationLive).length+' with received telemetry';
 const alerts=state.alerts.length;$('#home-alerts').textContent=alerts;$('#home-alerts').classList.toggle('workspace-alert',alerts>0);
 const grid=$('#home-workspaces');grid.replaceChildren();
 if(me?.role==='admin'){
  const primary=watershedSummary,local=portfolioSummary;
  const values=[['Watershed stations',primary?primary.stations.length:'—'],['Unassigned Cloudflare sensors',local?local.stations.length:'—']];
  grid.append(workspaceCard('Environmental monitoring','SE Utah Watersheds',primary?.public_only?'Public feed only · private summaries temporarily unavailable.':'Water levels, temperature, groundwater, and Cloudflare mesh sensors.',()=>showView('watersheds'),values))
 }
 for(const c of state.clients){const st=clientStats(c.id);grid.append(workspaceCard('Client workspace',c.name==='Fishlake NF'?'Fishlake NF':c.name,st.awaiting?st.awaiting+' station(s) awaiting commissioning.':'Configured instruments, measurements, alerts and station history.',()=>showView(clientRoute(c.id)),[['Stations',st.stations],['Reporting',st.reporting],['Alarms',st.alerts,st.alerts?'workspace-alert':''],['Offline',st.offline,st.offline?'workspace-warn':'']]))}
 if(me?.role==='admin')grid.append(workspaceCard('Owner only','Administrative','Firmware, auto DM, scheduled polls and client setup.',()=>showView('admin')));
 if(!grid.children.length)grid.append(el('div','empty','No client workspaces assigned.'));
 $('#home-checked').textContent='Checked '+new Date().toLocaleTimeString()
}
async function loadHome(){
 if(!me||portfolioBusy)return;portfolioBusy=true;
 try{
  updateHomeLift();
  if(me.role==='admin'){
   const data=await request('/api/portfolio');portfolioSummary=data;renderLocalWatersheds(data);updateHomeLift();loadWatersheds(false,data);
   const g=data.gateway,age=g?Date.now()-meshTime(g.received_at):Infinity;
   $('#home-gateway').textContent=!g?'No report':age<=20*60000?'Recent':'Stale';
   $('#home-gateway-time').textContent=g?g.firmware+' · '+meshFormat(g.received_at):'No gateway check-in recorded'
  }
  $('#home-message').textContent=''
 }catch(e){$('#home-message').textContent='Gateway summary unavailable: '+e.message}finally{portfolioBusy=false}
}

const instrumentTemplates=[["hobo_temp","HOBO temperature logger","Temperature","HOBO temperature logger","Bluetooth / HOBO",false,false,[["temperature_f","Temperature","°F","number"]]],["hobo_level","HOBO MX2001 · water level + temperature","Stream / surface water","HOBO MX2001","Bluetooth / HOBO",false,false,[["water_level_ft","Water level","ft","number"],["water_temperature_f","Water temperature","°F","number"]]],["hobo_flow","HOBO flow / discharge","Stream / surface water","HOBO / flow logger","Bluetooth / HOBO",false,false,[["flow_cfs","Discharge","cfs","number"],["water_level_ft","Water level","ft","number"],["water_temperature_f","Water temperature","°F","number"]]],["ultrasonic","Ultrasonic water sensor","Stream / surface water","DYP-A08 / ultrasonic","Meshtastic / RAK",false,false,[["distance_ft","Sensor-to-water distance","ft","number"],["stage_ft","Calibrated stage","ft","number"]]],["groundwater","Groundwater / pressure logger","Groundwater","HOBO MX2001 / Rugged TROLL","Bluetooth / HOBO",false,false,[["depth_to_water_ft","Depth to water","ft","number"],["water_level_ft","Water column","ft","number"],["water_temperature_f","Water temperature","°F","number"]]],["radar","Radar water level","Stream / surface water","Radar level sensor","RS-485 / Modbus",false,false,[["distance_ft","Sensor-to-water distance","ft","number"],["stage_ft","Calibrated stage","ft","number"]]],["alarm","Alarm indicator / dry contact","Alarm / contact","Dry-contact input","Digital contact",true,false,[]],["lift","Lift station + dual pumps","Lift station","Pump control panel","HTTP gateway / ESP32",true,true,[["level_ft","Wet well level","ft","number"]]],["equipment","Equipment condition monitoring","Pump / equipment","Equipment monitor","HTTP gateway / ESP32",true,false,[["running","Equipment running","","boolean"],["runtime_hours","Runtime","hr","number"],["current_a","Current","A","number"],["voltage_v","Voltage","V","number"],["equipment_temperature_f","Equipment temperature","°F","number"]]],["weather","Weather / air temperature","Weather","Weather sensor","Meshtastic / RAK",false,false,[["air_temperature_f","Air temperature","°F","number"],["humidity_percent","Relative humidity","%","number"],["rainfall_in","Rainfall","in","number"],["pressure_hpa","Atmospheric pressure","hPa","number"]]],["quality","Water quality","Water quality","Multiparameter probe","SDI-12",false,false,[["water_temperature_f","Water temperature","°F","number"],["ph","pH","pH","number"],["conductivity_us_cm","Specific conductance","µS/cm","number"],["dissolved_oxygen_mg_l","Dissolved oxygen","mg/L","number"],["turbidity_ntu","Turbidity","NTU","number"]]],["soil","Soil moisture / temperature","Soil / environmental","Soil probe","SDI-12",false,false,[["soil_moisture_percent","Soil moisture","%","number"],["soil_temperature_f","Soil temperature","°F","number"]]],["airquality","Air quality / particulate matter","Weather","PM sensor","HTTP gateway / ESP32",false,false,[["pm25_ug_m3","PM2.5","µg/m³","number"],["pm10_ug_m3","PM10","µg/m³","number"]]],["power","Battery / solar / power","Pump / equipment","Power monitor","HTTP gateway / ESP32",false,false,[["battery_v","Battery voltage","V","number"],["battery_percent","Battery charge","%","number"],["solar_w","Solar power","W","number"]]],["custom","Custom instrument","Custom","","",false,false,[]]];
const bf=$('#station-builder'),bc=$('#builder-channels');
let builderEditing=null,builderMeshDirty=false;
function builderField(label,tag,value,options=[]){
 const wrap=el('label','',label),input=el(tag);if(tag==='select'){for(const [id,name] of options){const o=el('option','',name);o.value=id;input.append(o)}}else input.type='text';input.value=value;wrap.append(input);return [wrap,input]
}
function builderAddChannel(c={key:'',label:'',unit:'',kind:'number'},locked=false){
 if(bc.children.length>=16){$('#builder-status').textContent='Maximum 16 channels per station.';return}
 const row=el('div','builder-channel');const [kw,k]=builderField('JSON key','input',c.key),[lw,l]=builderField('Display label','input',c.label),[uw,u]=builderField('Units','input',c.unit),[tw,t]=builderField('Data type','select',c.kind,[['number','Numeric'],['boolean','On / off'],['text','Text']]);
 k.dataset.field='key';l.dataset.field='label';u.dataset.field='unit';t.dataset.field='kind';k.maxLength=40;l.maxLength=80;u.maxLength=30;k.required=true;l.required=true;k.pattern='[a-z][a-z0-9_]{0,39}';
 k.readOnly=locked;u.readOnly=locked;t.disabled=locked;u.disabled=c.kind!=='number'&&!locked;
 const remove=el('button','','Remove');remove.type='button';remove.disabled=locked;remove.onclick=()=>{row.remove();builderPreview()};
 t.onchange=()=>{u.disabled=t.value!=='number';if(u.disabled)u.value='';builderPreview()};
 row.append(kw,lw,uw,tw,remove);bc.append(row);builderPreview()
}
function builderProfile(){
 return {category:bf.elements.category.value.trim(),model:bf.elements.model.value.trim(),connection:bf.elements.connection.value.trim(),notes:bf.elements.notes.value.trim(),alarm_enabled:bf.elements.alarm_enabled.checked,pump_enabled:bf.elements.pump_enabled.checked,channels:[...bc.children].map(row=>Object.fromEntries([...row.querySelectorAll('[data-field]')].map(i=>[i.dataset.field,i.value.trim()])))}
}
function builderPreview(){
 const p=builderProfile(),measurements=Object.create(null);
 for(const c of p.channels)if(/^[a-z][a-z0-9_]{0,39}$/.test(c.key)&&!['constructor','prototype','__proto__'].includes(c.key))measurements[c.key]=c.kind==='number'?1.25:c.kind==='boolean'?false:'example';
 const sample={message_id:'example_001',observed_at:new Date().toISOString(),...(p.alarm_enabled?{alarm:false}:{}),...(p.pump_enabled?{pumps:{'1':{running:false},'2':{running:false}}}:{}),...(Object.keys(measurements).length?{measurements}:{})};
 $('#builder-payload').textContent='POST /api/ingest/'+(builderEditing||'<station-id>')+'\\nAuthorization: Bearer <station-token>\\nContent-Type: application/json\\n\\n'+JSON.stringify(sample,null,2);
}
function builderReset(){
 bf.reset();builderEditing=null;bc.replaceChildren();builderMeshDirty=false;renderBuilderMesh([]);$('#builder-existing').value='';$('#builder-save').textContent='Create station';
 bf.elements.client_id.disabled=false;bf.elements.name.readOnly=false;bf.elements.report_interval_minutes.readOnly=false;bf.elements.offline_after_minutes.readOnly=false;bf.elements.alarm_enabled.disabled=false;bf.elements.pump_enabled.disabled=false;$('#builder-status').textContent='Choose an instrument template or create custom measurements.';builderPreview()
}
function builderEdit(id){
 const st=state.stations.find(x=>x.id===id);if(!st){builderReset();return}
 builderReset();builderEditing=st.id;$('#builder-existing').value=st.id;bf.elements.client_id.value=st.client_id;bf.elements.name.value=st.name;bf.elements.report_interval_minutes.value=st.report_interval_minutes;bf.elements.offline_after_minutes.value=st.offline_after_minutes;
 const p=stationConfig(st)||{category:'Lift station',model:'Existing alarm / pump gateway',connection:'HTTP gateway / ESP32',notes:'Legacy telemetry retained',alarm_enabled:true,pump_enabled:true,channels:[]};
 for(const k of ['category','model','connection','notes'])bf.elements[k].value=p[k]||'';
 bf.elements.alarm_enabled.checked=!!p.alarm_enabled;bf.elements.pump_enabled.checked=!!p.pump_enabled;
 for(const c of p.channels)builderAddChannel(c,!!st.commissioned);
 if(st.commissioned){if(p.alarm_enabled)bf.elements.alarm_enabled.disabled=true;if(p.pump_enabled)bf.elements.pump_enabled.disabled=true}
 bf.elements.client_id.disabled=true;bf.elements.name.readOnly=true;bf.elements.report_interval_minutes.readOnly=true;bf.elements.offline_after_minutes.readOnly=true;
 renderBuilderMesh((st.mesh_links||[]).map(x=>x.node_num));$('#builder-save').textContent='Save station instruments';$('#builder-status').textContent=st.commissioned?'Existing channel keys, types and units are locked to protect historical data; you may add channels.':'Edit the profile without changing the station token or client.';builderPreview()
}
function renderBuilderMesh(selected){
 const root=$('#builder-mesh-list');root.replaceChildren();
 const chosen=new Set(selected.map(Number));
 for(const m of state.mesh_inventory||[]){
   const owned=m.station_id&&m.station_id!==builderEditing;
   const label=el('label','builder-mesh-choice'),input=el('input');input.type='checkbox';input.value=m.node_num;input.checked=chosen.has(Number(m.node_num));input.disabled=!!owned;
   input.onchange=()=>{builderMeshDirty=true;builderPreview()};
   label.append(input,el('span','',m.long_name+' · '+m.node_id+(owned?' · assigned to '+m.station_name:'')));root.append(label)
 }
 if(!root.children.length)root.append(el('p','','No registered Cloudflare mesh sensors available.'));
}
function selectedMesh(){return [...$('#builder-mesh-list').querySelectorAll('input:checked')].map(x=>Number(x.value))}
function builderOptions(){
 const selected=builderEditing||$('#builder-existing').value;
 selectOptions('#builder-existing',state.stations.map(st=>({...st,name:(state.clients.find(c=>c.id===st.client_id)?.name||'Client')+' · '+st.name})),'Create new station');
 if(selected&&state.stations.some(st=>st.id===selected))$('#builder-existing').value=selected;
 const chosen=builderMeshDirty?selectedMesh():(state.stations.find(st=>st.id===builderEditing)?.mesh_links||[]).map(x=>x.node_num);renderBuilderMesh(chosen)
}
for(const t of instrumentTemplates){const opt=el('option','',t[1]);opt.value=t[0];$('#builder-template').append(opt)}
$('#builder-add-template').onclick=()=>{
 const t=instrumentTemplates.find(x=>x[0]===$('#builder-template').value);if(!t)return;
 if(!bf.elements.category.value)bf.elements.category.value=t[2];if(t[3]&&!bf.elements.model.value)bf.elements.model.value=t[3];if(t[4]&&!bf.elements.connection.value)bf.elements.connection.value=t[4];
 if(t[5])bf.elements.alarm_enabled.checked=true;if(t[6])bf.elements.pump_enabled.checked=true;
 const used=new Set(builderProfile().channels.map(c=>c.key));
 for(const [key,label,unit,kind] of t[7]){let k=key,n=2;while(used.has(k))k=key+'_'+n++;used.add(k);builderAddChannel({key:k,label,unit,kind})}
 if(t[0]==='custom'&&!t[7].length)builderAddChannel();
 $('#builder-status').textContent='Instrument added. Adjust labels and keys as needed.';builderPreview()
};
$('#builder-add-channel').onclick=()=>builderAddChannel();
$('#builder-reset').onclick=builderReset;
$('#builder-existing').onchange=()=>builderEdit($('#builder-existing').value);
bf.addEventListener('input',()=>{if(bf.elements.pump_enabled.checked)bf.elements.alarm_enabled.checked=true;builderPreview()});
builderReset();

function renderSetupTokens(){
 const box=$('#setup-token-list');box.replaceChildren();
 for(const station of state.stations){
  const row=el('div','setup-token-row'),client=state.clients.find(c=>c.id===station.client_id),site=state.sites.find(x=>x.id===station.site_id);
  row.append(el('strong','',[client?.name,site?.name,station.name].filter(Boolean).join(' · ')));
  for(const [label,action] of [['Reveal token','reveal'],['Replace token','rotate']]){const b=el('button','',label);b.type='button';b.onclick=()=>stationToken(station,action);row.append(b)}
  box.append(row)
 }
 if(!state.stations.length)box.append(el('p','','No stations configured.'))
}
function renderLocalWatersheds(data){
 const grid=$('#watershed-local');grid.replaceChildren();
 for(const st of data.stations||[]){
  const values=[];
  if(st.distance_mm!=null&&st.distance_valid===1)values.push(['Distance',waterFixed(st.distance_mm/304.8)+' ft']);
  if(st.stage_mm!=null&&st.stage_calibrated)values.push(['Stage',waterFixed(st.stage_mm/304.8)+' ft']);
  if(st.battery_percent!=null)values.push(['Battery',st.battery_percent+'%']);values.push(['Discharge','— cfs']);
  grid.append(workspaceCard('Cloudflare · '+st.sensor_model,st.long_name,st.water_at?'Water reading '+meshFormat(st.water_at):'No water reading recorded.',()=>{meshSelection=st.node_num;showView('mesh')},values))
 }
 if(!grid.children.length)grid.append(el('p','','All registered Cloudflare sensors are assigned to clients.'))
}
function renderWatersheds(data){
 const grid=$('#watershed-stations'),relays=$('#watershed-relays');grid.replaceChildren();relays.replaceChildren();
 for(const st of data.stations||[]){
  const card=el('article','workspace-card');
  card.append(el('small','workspace-kicker',st.station_type||'Watershed station'),el('h3','',st.station_name),el('p','',st.waterbody||'SE Utah Watersheds'));
  const m=el('div','workspace-metrics');
  const records=Array.isArray(st.latest)?st.latest:[];const newest=Math.max(...records.map(r=>meshTime(r.received_at||r.observed_at)).filter(Number.isFinite));const light=el('span','station-light '+(!Number.isFinite(newest)?'yellow':Date.now()-newest>3*3600000?'red':records.some(r=>r.metrics?.distance_valid===false||r.telemetry_type==='device'&&r.metrics?.battery_level<=20)?'yellow':'green'));light.title='Reporting status (three-hour summary freshness)';const heading=card.querySelector('h3');heading.prepend(light,document.createTextNode(' '));
  for(const r of records){
   const v=r.metrics||{},type=r.telemetry_type;
   const rows=[];
   if(type==='mx2001'||type==='rugged_troll')rows.push([type==='mx2001'?'HOBO level':'Rugged TROLL water column',v.water_level_ft,' ft',2]);
   if(type==='water_distance'){
    if(v.stage_calibrated===true&&Number.isFinite(v.stage_mm))rows.push(['Stage',v.stage_mm/304.8,' ft',2]);
    if(v.distance_valid!==false&&Number.isFinite(v.distance_mm))rows.push(['Sensor distance',v.distance_mm/304.8,' ft',2]);
   }
   if(Number.isFinite(r.temperature_c))rows.push([type==='environment'?'Air temperature':'Water / logger temperature',r.temperature_c*1.8+32,' °F',1]);
   if(type==='device')rows.push(['Battery',v.battery_level,'%',0]);
   if(type==='soil')rows.push(['Soil moisture',v.soil_moisture_percent,'%',0]);
   for(const [label,val,unit,digits] of rows){
    if(!Number.isFinite(val))continue;
    const item=el('div');item.append(el('small','',label),el('strong','',val.toFixed(digits)+unit),el('small','',meshFormat(r.observed_at||r.received_at)));m.append(item)
   }
  }
  if(records.some(r=>['mx2001','water_distance'].includes(r.telemetry_type))){const item=el('div');item.append(el('small','','Discharge'),el('strong','','— cfs'),el('small','','See watershed rating dashboard'));m.append(item)}if(m.children.length)card.append(m);else card.append(el('small','','No supported readings recorded.'));
  (st.station_type==='relay'?relays:grid).append(card)
 }
 if(!grid.children.length)grid.append(el('div','empty','No field stations returned.'));
 if(!relays.children.length)relays.append(el('p','','No relays returned.'));
 watershedSummary=data;updateHomeLift();
 $('#watershed-status').textContent=(data.public_only?'Partial public feed · private summaries unavailable · ':data.backup_active?'Backup feed · ':'')+(data.stations||[]).length+' enabled stations · checked '+new Date().toLocaleTimeString()
}
async function loadWatersheds(force=false,localData=null){
 if(me?.role!=='admin'||watershedBusy||(!force&&Date.now()-watershedLoadedAt<300000))return;
 watershedBusy=true;$('#watershed-status').textContent='Loading station summaries…';
 try{const p=await Promise.allSettled([localData?Promise.resolve(localData):request('/api/portfolio'),request('/api/workspaces/watersheds')]);if(p[0].status==='fulfilled'){portfolioSummary=p[0].value;renderLocalWatersheds(p[0].value)}else $('#watershed-local').replaceChildren(el('p','','Cloudflare station summary unavailable.'));
 if(p[1].status==='fulfilled'){renderWatersheds(p[1].value);watershedLoadedAt=Date.now()}else $('#watershed-status').textContent='Watershed feed unavailable: '+p[1].reason.message+' · use the full watershed dashboard.';
 }finally{watershedBusy=false}
}
function refreshPumpSelect(){
 selectOptions('#pump-station',pumpStations().map(s=>({...s,name:(state.sites.find(site=>site.id===s.site_id)?.name||'Site')+' · '+s.name})),'Select station');
 if(!$('#pump-station').value&&pumpStations().length)$('#pump-station').value=pumpStations()[0].id
}
function brandedWorkspaceRoute(){
 const host=location.hostname;
 if(host==='watersheds.canyoncountryecological.com')return me.role==='admin'?'watersheds':'home';
 const name=host==='castlevalley.canyoncountryecological.com'?'Castle Valley':host==='fishlake.canyoncountryecological.com'?'Fishlake NF':null;
 const client=name&&state.clients.find(c=>c.name===name);
 return client?clientRoute(client.id):'home'
}
function showView(route){
 if(!me||!initialized)return;
 let view=route,client=null;
 const parts=String(route||'home').split('/');
 if(parts[0]==='client'&&parts.length===3&&['alarms','pumps'].includes(parts[2])){
  client=state.clients.find(c=>c.id===parts[1]);view=client?(parts[2]==='pumps'?'pumps':'lift'):'home'
 }else if(['lift','pumps'].includes(view)){
  client=state.clients.find(c=>c.name==='Fishlake NF')||state.clients[0];if(!client)view='home'
 }
 if(!['home','watersheds','mesh','lift','pumps','admin','setup','firmware','dm'].includes(view))view='home';
 if(['watersheds','mesh','admin','setup','firmware','dm'].includes(view)&&me.role!=='admin')view='home';
 const nextClient=client&&['lift','pumps'].includes(view)?client.id:null;
 if(activeClient!==nextClient){$('#site-filter').value='';$('#station-search').value='';$('#pump-station').value='';closeStationDetail()}
 activeClient=nextClient;currentView=view;
 document.body.classList.toggle('mesh-active',['mesh','firmware','dm','watersheds','admin','setup'].includes(view));
 for(const name of ['home','watersheds','lift','pumps','mesh','firmware','dm','admin','setup'])$('#'+name+'-view').hidden=view!==name;
 if(view==='home')loadHome();
 if(view==='watersheds')loadWatersheds();
 if(view==='mesh')loadMesh();
 if(view==='firmware')loadFirmware();
 if(view==='dm')loadDm();
 if(view==='setup'){renderSetupTokens();loadMeshRemote()}
 if(view==='lift'||view==='pumps'){
  $('#client-title').textContent=client.name;$('#client-pump-tab').hidden=!pumpStations().length;
  $('#pump-client-title').textContent=client.name+' · PUMP DIAGNOSTICS';
  draw();refreshPumpSelect();if(view==='pumps')loadPumpDiagnostics()
 }
 markWorkspaceNav();
 const hash=activeClient?clientRoute(activeClient,view==='pumps'?'pumps':'alarms'):view;
 if(location.hash!=='#'+hash)history.replaceState(null,'','#'+hash)
}
function downloadMeshCsv(){const node=meshNode();if(!node||!meshData)return;const obs=meshData.observations.filter(r=>r.node_num===node.node_num).sort((a,b)=>meshTime(a.received_at)-meshTime(b.received_at)),bat=meshData.batteries.filter(r=>r.node_num===node.node_num).sort((a,b)=>meshTime(a.received_at)-meshTime(b.received_at));const lines=[['received_at_utc','distance_ft','stage_ft','battery_percent','battery_volts']];for(const r of obs){const b=bat.filter(x=>meshTime(x.received_at)<=meshTime(r.received_at)).at(-1);lines.push([r.received_at,r.distance_mm==null?'':meshFeet(r.distance_mm).toFixed(3),r.stage_calibrated===1&&r.stage_mm!=null?meshFeet(r.stage_mm).toFixed(3):'',b?.battery_percent??'',b?.battery_voltage??''])}const csv=lines.map(row=>row.map(value=>'"'+String(value).replaceAll('"','""')+'"').join(',')).join(String.fromCharCode(13,10));const url=URL.createObjectURL(new Blob([csv],{type:'text/csv;charset=utf-8'})),a=document.createElement('a');a.href=url;a.download='cces-'+node.long_name.toLowerCase().replace(/[^a-z0-9]+/g,'-')+'-'+meshHours+'h.csv';document.body.append(a);a.click();a.remove();setTimeout(()=>URL.revokeObjectURL(url),1000)}
$('#mesh-export').onclick=downloadMeshCsv;
document.querySelector('#mesh-station').addEventListener('change',e=>{meshSelection=e.target.value;renderMesh()});document.querySelector('#mesh-refresh').addEventListener('click',loadMesh);document.querySelectorAll('[data-mesh-hours]').forEach(b=>b.addEventListener('click',()=>{meshHours=Number(b.dataset.meshHours);document.querySelectorAll('[data-mesh-hours]').forEach(x=>x.setAttribute('aria-pressed',String(x===b)));loadMesh()}));document.querySelectorAll('[data-mesh-metric]').forEach(b=>b.addEventListener('click',()=>{meshMetric=b.dataset.meshMetric;document.querySelectorAll('[data-mesh-metric]').forEach(x=>x.setAttribute('aria-pressed',String(x===b)));renderMesh()}));addEventListener('resize',()=>{if(!document.querySelector('#mesh-view').hidden&&meshData)renderMesh()});
document.addEventListener('click',event=>{const b=event.target.closest('[data-view]');if(b)showView(b.dataset.view)});
$('#client-lift-tab').onclick=()=>{closeStationDetail();showView(clientRoute(activeClient))};$('#client-pump-tab').onclick=()=>showView(clientRoute(activeClient,'pumps'));$('#pump-lift-tab').onclick=()=>showView(clientRoute(activeClient));$('#watersheds-refresh').onclick=()=>loadWatersheds(true);
addEventListener('hashchange',()=>showView(location.hash.slice(1)));
function showToken(label,token){const box=$('#key');box.closest('details').open=true;box.replaceChildren(el('strong','',label),el('div','key',token),el('p','','Keep this token in your gateway configuration. Anyone with it can submit readings.'));box.scrollIntoView({behavior:'smooth'})}
async function stationToken(station,action){if(action==='rotate'&&!confirm('Replace the token for '+station.name+'? The old gateway token will stop working immediately.'))return;try{const result=await request('/api/stations/'+station.id+'/'+action,{method:'POST',headers:{'content-type':'application/json'},body:'{}'});showToken(station.name+' · Station '+station.id+' · gateway token',result.token)}catch(e){$('#admin details').open=true;$('#message').textContent=e.message;$('#admin').scrollIntoView({behavior:'smooth'})}}
function drawAccess(){const box=$('#access-list');box.replaceChildren(el('h3','','Client contacts'),el('p','','Cloudflare sign-in permission is managed separately.'));if(!assigned.length){box.append(el('p','','No client contacts saved.'));return}for(const person of assigned){const row=el('div','access-row'),name=el('div');name.append(el('strong','',person.display_name||person.email),el('small','',person.email+' · '+(state.clients.find(c=>c.id===person.client_id)?.name||'Client')));const remove=el('button','','Remove contact');remove.onclick=async()=>{if(!confirm('Remove '+person.email+' from this client? Also remove their email from Cloudflare Access manually if they should no longer reach the login page.'))return;try{await request('/api/users',{method:'DELETE',headers:{'content-type':'application/json'},body:JSON.stringify({email:person.email,client_id:person.client_id})});$('#message').textContent='Contact removed from the monitor. Check Cloudflare Access separately.';await load()}catch(e){$('#message').textContent=e.message}};row.append(name,remove);box.append(row)}}
async function load(){
 if(loadBusy)return;loadBusy=true;
 try{
  if(!me){me=await request('/api/me');$('#signedin').textContent=me.email+' · '+(me.role==='admin'?'Administrator':'Client');$('#admin').hidden=me.role!=='admin'}
  state=await request('/api/overview');
  if(me.role==='admin'){assigned=(await request('/api/users')).users;drawAccess();renderSetupTokens();builderOptions()}
  renderWorkspaceNav();updateHomeLift();
  // Keep setup options global; station and pump views are scoped to the active client.
  selectOptions('[data-clients]',state.clients,'Select a client');
  selectOptions('[data-sites]',state.sites.map(x=>({...x,name:(state.clients.find(c=>c.id===x.client_id)?.name||'Client')+' · '+x.name})),'Select a site');
  if(!initialized){initialized=true;showView(location.hash.slice(1)||brandedWorkspaceRoute())}
  else if(activeClient&&!state.clients.some(c=>c.id===activeClient))showView('home');
  else if(currentView==='lift'||currentView==='pumps'){$('#client-pump-tab').hidden=!pumpStations().length;draw();refreshPumpSelect();if(currentView==='pumps')loadPumpDiagnostics()}
  else if(currentView==='home')loadHome();
  else if(currentView==='watersheds')loadWatersheds()
 }catch(e){$('#home-message').textContent='Workspace data unavailable: '+e.message;if(initialized)showView('home')}
 finally{loadBusy=false}
}
const svgEl=(tag,attrs={})=>{const n=document.createElementNS('http://www.w3.org/2000/svg',tag);for(const [key,value] of Object.entries(attrs))n.setAttribute(key,String(value));return n};
function sampledPoints(points){if(points.length<=450)return points;const size=Math.ceil(points.length/180),selected=[];for(let i=0;i<points.length;i+=size){const group=points.slice(i,i+size),low=group.reduce((a,b)=>a.value<b.value?a:b),high=group.reduce((a,b)=>a.value>b.value?a:b);selected.push(...[group[0],low,high,group[group.length-1]].filter((v,j,a)=>a.indexOf(v)===j).sort((a,b)=>a.time-b.time))}return selected}
function trendChart(readings,field,title,color,station,hours,units=''){const panel=el('div','trend'),head=el('h3','',title);panel.append(head,el('small','',units?'Reported values · '+units:'Reported values · units not specified'));const valid=readings.map(r=>({time:Date.parse(r.received_at),value:Number(r[field])})).filter((p,i)=>readings[i][field]!=null&&Number.isFinite(p.time)&&Number.isFinite(p.value));if(!valid.length){panel.append(el('div','trend-empty','No '+title.toLowerCase()+' readings in this period'));return panel}const min=Math.min(...valid.map(p=>p.value)),max=Math.max(...valid.map(p=>p.value)),spread=max-min||1,now=Date.now(),start=now-hours*3600000,svg=svgEl('svg',{viewBox:'0 0 600 165',role:'img','aria-label':title+' history from '+stamp(readings[0]?.received_at)+' to '+stamp(readings.at(-1)?.received_at)});for(const y of [16,82,148])svg.append(svgEl('line',{x1:0,y1:y,x2:600,y2:y,stroke:'#28444a','stroke-dasharray':'3 5'}));const points=sampledPoints(valid),gapMs=Math.max(station.report_interval_minutes*3,20)*60000;let part=[],last=null;function flush(){if(part.length){svg.append(svgEl('polyline',{points:part.join(' '),fill:'none',stroke:color,'stroke-width':2.5,'stroke-linecap':'round','stroke-linejoin':'round'}));part=[]}}for(const p of points){if(last&&p.time-last.time>gapMs)flush();const x=Math.max(0,Math.min(600,(p.time-start)/(hours*3600000)*600)),y=148-(p.value-min)/spread*132;part.push(x.toFixed(1)+','+y.toFixed(1));last=p}flush();const marker=svgEl('circle',{r:6,fill:color,stroke:'#fff','stroke-width':2,visibility:'hidden'}),readout=el('p','detail-readout','Touch a measurement for its value and time.');svg.append(marker);const inspect=event=>{const b=svg.getBoundingClientRect(),px=(event.clientX-b.left)/b.width*600,t=start+px/600*hours*3600000,p=valid.reduce((a,b)=>Math.abs(a.time-t)<=Math.abs(b.time-t)?a:b);marker.setAttribute('cx',Math.max(0,Math.min(600,(p.time-start)/(hours*3600000)*600)));marker.setAttribute('cy',148-(p.value-min)/spread*132);marker.setAttribute('visibility','visible');readout.textContent=title+' · '+p.value.toFixed(units==='%'?0:2)+(units?' '+units:'')+' · '+meshFormat(new Date(p.time).toISOString())};svg.addEventListener('pointermove',inspect);svg.addEventListener('pointerdown',inspect);svg.style.touchAction='pan-y';panel.append(svg,readout);const foot=el('div','chart-foot');foot.append(el('span','','Min '+min.toFixed(2)),el('span','','Max '+max.toFixed(2)));panel.append(foot);const times=el('div','chart-foot');times.append(el('span','',stamp(new Date(start).toISOString())),el('span','',stamp(new Date(now).toISOString())));panel.append(times);return panel}

function renderInstrumentHistory(station,profile,readings,hours,truncated){
 const content=$('#history-content');content.replaceChildren();
 const summary=el('div','reading-summary');
 for(const [label,value] of [['Reports received',readings.length],['Configured channels',profile.channels.length],['Alarm reports',profile.alarm_enabled?readings.filter(r=>r.alarm).length:'Not enabled']]){const card=el('div');card.append(el('small','',label),el('strong','',String(value)));summary.append(card)}content.append(summary);
 if(truncated)content.append(el('div','notice','Showing the latest 12,000 reports; CSV has the same limit.'));
 if(!readings.length){content.append(el('div','empty','No reports received during this period.'));return}
 const charts=el('div','trend-grid');
 for(const [i,c] of profile.channels.entries()){
  if(c.kind==='text')continue;
  const data=readings.map(r=>{const v=readValues(r)[c.key];return {...r,channel_value:c.kind==='boolean'?(typeof v==='boolean'?Number(v):null):typeof v==='number'?v:null}});
  charts.append(trendChart(data,'channel_value',c.label,['#285e78','#237c72','#8e6541','#70548b'][i%4],station,hours,c.kind==='boolean'?'0 = off · 1 = on':c.unit))
 }
 if(readings.some(r=>r.level!=null))charts.append(trendChart(readings,'level','Legacy level','#285e78',station,hours));if(readings.some(r=>r.battery!=null))charts.append(trendChart(readings,'battery','Legacy battery','#8e6541',station,hours));
 if(charts.children.length)content.append(charts);
 const details=el('details');details.open=true;details.append(el('summary','','Latest reports (up to 250)'));const wrap=el('div','readings-table'),table=el('table'),head=el('tr');
 for(const title of ['Received','Observed',...(profile.alarm_enabled?['Alarm']:[]),...profile.channels.map(c=>c.label+(c.unit?' ('+c.unit+')':'')),'Legacy level','Legacy battery','Notes'])head.append(el('th','',title));table.append(head);
 for(const r of readings.slice(-250).reverse()){
  const values=readValues(r),row=el('tr');for(const value of [stamp(r.received_at),stamp(r.observed_at),...(profile.alarm_enabled?[r.alarm?'Active':'Clear']:[]),...profile.channels.map(c=>formatChannel(c,values[c.key])),waterFixed(r.level),r.battery??'—',r.note||'—'])row.append(el('td','',String(value)));table.append(row)
 }
 wrap.append(table);details.append(wrap);content.append(details)
}

function renderReadings(station,readings,hours,truncated){const profile=stationConfig(station);if(profile)return renderInstrumentHistory(station,profile,readings,hours,truncated);const content=$('#history-content');content.replaceChildren();const summary=el('div','reading-summary'),alarmCount=readings.filter(r=>r.alarm).length,gaps=[];for(let i=1;i<readings.length;i++){const interval=(Date.parse(readings[i].received_at)-Date.parse(readings[i-1].received_at))/60000;if(interval>Math.max(3*station.report_interval_minutes,20))gaps.push({at:readings[i].received_at,minutes:Math.round(interval)})}for(const [label,value] of [['Reports received',readings.length.toLocaleString()],['Alarm reports',alarmCount.toLocaleString()],['Reporting gaps',gaps.length.toLocaleString()]]){const card=el('div');card.append(el('small','',label),el('strong','',value));summary.append(card)}content.append(summary);if(truncated)content.append(el('div','notice','This period has more than 12,000 reports. Showing the latest 12,000; CSV has the same limit.'));if(!readings.length){content.append(el('div','empty','No reports received during this period. Check the station status and try a longer range.'));return}const charts=el('div','trend-grid');charts.append(trendChart(readings,'level','Level','#6ee1c7',station,hours),trendChart(readings,'battery','Battery','#f3c57c',station,hours));content.append(charts);const events=el('div');events.append(el('h3','','Notable reports'));const list=el('ul','event-list'),items=[],gapByTime=new Map(gaps.map(g=>[g.at,g]));for(let i=0;i<readings.length;i++){const r=readings[i];if(r.alarm&&(!i||!readings[i-1].alarm))items.push({at:r.received_at,label:'Alarm reported'});const gap=gapByTime.get(r.received_at);if(gap)items.push({at:r.received_at,label:'Report gap of '+gap.minutes+' minutes'})}items.sort((a,b)=>Date.parse(b.at)-Date.parse(a.at));for(const item of items.slice(0,8)){const li=el('li');li.append(el('b','',item.label+' · '),document.createTextNode(stamp(item.at)));list.append(li)}if(!items.length)list.append(el('li','','No alarm transitions or large report gaps in these received readings.'));events.append(list);content.append(events);const details=document.createElement('details');details.append(el('summary','','Recent raw reports (latest 250)'));details.append(el('p','','Download CSV for all '+readings.length.toLocaleString()+' reports in this selection.'));const wrap=el('div','readings-table'),table=el('table'),head=el('tr');for(const title of ['Received','Observed','Alarm','Level','Battery','Notes'])head.append(el('th','',title));table.append(head);for(const r of readings.slice(-250).reverse()){const row=el('tr');for(const value of [stamp(r.received_at),stamp(r.observed_at),r.alarm?'Active':'Clear',waterFixed(r.level),r.battery??'—',r.note||'—'])row.append(el('td','',String(value)));table.append(row)}wrap.append(table);details.append(wrap);content.append(details)}

function detailReading(label,value,unit,time,note){
 const card=el('article','detail-reading'),number=el('div','detail-number');number.append(el('strong','',value),el('span','',value==='—'&&unit!=='cfs'?'':unit));card.append(el('small','detail-label',label),number,el('small','detail-time',time||'No observation'),el('small','detail-note',note||''));return card
}
function detailCards(rows){const grid=el('div','detail-readings');for(const r of rows)grid.append(detailReading(...r));return grid}
function detailRange(h){const bar=el('div','detail-periods');for(const [n,label] of [[6,'6 hours'],[12,'12 hours'],[24,'24 hours'],[48,'48 hours'],[72,'3 days'],[168,'7 days'],[336,'14 days'],[720,'30 days']]){const b=el('button','',label);b.type='button';b.setAttribute('aria-pressed',String(n===h));b.onclick=()=>{if(selectedStation){$('#history-range').value=String(n);showReadings(selectedStation,false)}};bar.append(b)}return bar}
function detailChart(series,station,hours){
 const panel=el('section','detail-chart'),head=el('div','detail-chart-head'),tabs=el('div','detail-tabs'),count=el('small','detail-time'),plot=el('div'),readout=el('p','detail-readout','Select a measurement to inspect its history.');
 head.append(tabs,count);panel.append(detailRange(hours),head,plot,readout);
 const buttons=[];
 const drawSeries=i=>{const m=series[i];buttons.forEach((b,j)=>b.setAttribute('aria-pressed',String(i===j)));plot.replaceChildren();
  const valid=m.rows.map(r=>({time:Date.parse(r.received_at),value:r.value})).filter(p=>Number.isFinite(p.time)&&Number.isFinite(p.value)).sort((a,b)=>a.time-b.time);
  count.textContent=valid.length+' observations';readout.textContent=valid.length?'Select a point for its value and time.':'No valid measurements in this period.';
  if(!valid.length){plot.append(el('div','trend-empty','No '+m.label.toLowerCase()+' measurements in this period'));return}
  const W=640,H=240,left=60,right=15,top=12,bottom=32,now=Date.now(),start=now-hours*3600000,min=Math.min(...valid.map(p=>p.value)),max=Math.max(...valid.map(p=>p.value)),pad=Math.max((max-min)*.12,m.unit==='%'?1:.01),lo=min-pad,hi=max+pad;
  const x=t=>left+Math.max(0,Math.min(1,(t-start)/(now-start)))*(W-left-right),y=v=>top+(hi-v)/(hi-lo)*(H-top-bottom);
  const svg=svgEl('svg',{viewBox:'0 0 '+W+' '+H,role:'img','aria-label':m.label+' in '+m.unit});const digits=m.unit==='%'?0:2;
  for(let j=0;j<5;j++){const v=hi-(hi-lo)*j/4,yy=y(v);svg.append(svgEl('line',{x1:left,y1:yy,x2:W-right,y2:yy,stroke:'#dce4e8','stroke-dasharray':'3 4'}));const label=svgEl('text',{x:left-7,y:yy+4,'text-anchor':'end',fill:'#62717c','font-size':12});label.textContent=v.toFixed(digits);svg.append(label)}
  for(let j=0;j<3;j++){const t=start+(now-start)*j/2,label=svgEl('text',{x:x(t),y:H-8,'text-anchor':j===0?'start':j===2?'end':'middle',fill:'#62717c','font-size':11});label.textContent=new Intl.DateTimeFormat('en-US',{timeZone:'America/Denver',month:'short',day:'numeric',hour:'numeric'}).format(t);svg.append(label)}
  const points=sampledPoints(valid),gap=Math.max((m.interval||station.report_interval_minutes||60)*3,20)*60000;let last=null;
  for(const p of points){if(last&&p.time-last.time<=gap)svg.append(svgEl('line',{x1:x(last.time),y1:y(last.value),x2:x(p.time),y2:y(p.value),stroke:m.color||'#285e78','stroke-width':2}));last=p}
  for(const p of points){const dot=svgEl('circle',{cx:x(p.time),cy:y(p.value),r:3,fill:m.color||'#285e78'});const title=svgEl('title');title.textContent=meshFormat(new Date(p.time).toISOString())+' · '+p.value.toFixed(digits)+' '+m.unit;dot.append(title);svg.append(dot)}
  const guide=svgEl('line',{y1:top,y2:H-bottom,stroke:'#285e78','stroke-dasharray':'3 3',visibility:'hidden'}),marker=svgEl('circle',{r:6,fill:'#285e78',stroke:'#fff','stroke-width':2,visibility:'hidden'});svg.append(guide,marker);const inspect=event=>{const bounds=svg.getBoundingClientRect(),px=(event.clientX-bounds.left)/bounds.width*W,nearest=valid.reduce((a,b)=>Math.abs(x(a.time)-px)<=Math.abs(x(b.time)-px)?a:b),xx=x(nearest.time);guide.setAttribute('x1',xx);guide.setAttribute('x2',xx);guide.setAttribute('visibility','visible');marker.setAttribute('cx',xx);marker.setAttribute('cy',y(nearest.value));marker.setAttribute('visibility','visible');readout.textContent=m.label+' · '+nearest.value.toFixed(digits)+' '+m.unit+' · '+meshFormat(new Date(nearest.time).toISOString())};svg.addEventListener('pointerdown',inspect);svg.addEventListener('pointermove',inspect);svg.style.touchAction='pan-y';
  plot.append(svg);const foot=el('div','chart-foot');foot.append(el('span','','Min '+min.toFixed(digits)+' '+m.unit),el('span','','Max '+max.toFixed(digits)+' '+m.unit));plot.append(foot)
 };
 for(const [i,m] of series.entries()){const b=el('button','',m.label);b.type='button';b.onclick=()=>drawSeries(i);tabs.append(b);buttons.push(b)}
 if(series.length)drawSeries(0);return panel
}
function detailTable(headings,rows){
 const wrap=el('div','readings-table'),table=el('table'),head=el('tr'),body=el('tbody'),controls=el('div','detail-pagination'),prev=el('button','','Previous'),next=el('button','','Next'),status=el('small');let page=0;const size=12,pages=Math.max(1,Math.ceil(rows.length/size));
 for(const h of headings)head.append(el('th','',h));table.append(head,body);wrap.append(table);
 const draw=()=>{body.replaceChildren();for(const r of rows.slice(page*size,(page+1)*size)){const tr=el('tr');for(const v of r)tr.append(el('td','',String(v??'—')));body.append(tr)}if(!rows.length){const tr=el('tr'),td=el('td','','No observations in this period');td.colSpan=headings.length;tr.append(td);body.append(tr)}prev.disabled=page===0;next.disabled=page>=pages-1;status.textContent='Page '+(page+1)+' of '+pages+' · '+rows.length+' records'};
 prev.type=next.type='button';prev.onclick=()=>{if(page>0){page--;draw()}};next.onclick=()=>{if(page<pages-1){page++;draw()}};controls.append(prev,status,next);const section=el('section','detail-table');section.append(el('h3','','Recent measurements'),wrap,controls);draw();return section
}
function detailTime(v){return v?meshFormat(v):'No observation'}

async function showLinkedHistory(station,hours,content){
 const area=el('section','linked-history');area.append(el('h2','','Latest radio observations'));
 content.append(area);
 try{
  const data=await request('/api/client-mesh?station='+encodeURIComponent(station.id)+'&hours='+hours);
  if(selectedStation?.id!==station.id||Number($('#history-range').value)!==hours)return;
  for(const m of data.instruments){
   const sec=el('div','linked-instrument');sec.append(el('h3','',m.long_name+' · '+m.node_id));
   const obs=m.observations.map(r=>({...r,received_at:new Date(meshTime(r.received_at)).toISOString(),distance_ft:r.distance_valid===1&&r.distance_mm!=null?r.distance_mm/304.8:null,stage_ft:r.stage_calibrated===1&&r.stage_mm!=null?r.stage_mm/304.8:null}));
   const bats=m.batteries.map(r=>({...r,received_at:new Date(meshTime(r.received_at)).toISOString()}));
   const live=m.latest||meshLinks(station).find(x=>Number(x.node_num)===Number(m.node_num)),last=obs.at(-1),bat=bats.filter(r=>Number.isFinite(r.battery_percent)&&r.battery_percent>=0&&r.battery_percent<=100).at(-1),volt=bats.filter(r=>r.battery_voltage!=null).at(-1),water=live||last||{},battery=live?.battery_percent!=null?live:bat||{},voltage=live?.battery_voltage??volt?.battery_voltage;
   const distance=water.distance_valid===1&&water.distance_mm!=null?waterFixed(water.distance_mm/304.8):'—',stage=water.stage_calibrated===1&&water.stage_mm!=null?waterFixed(water.stage_mm/304.8):'—';
   sec.append(detailCards([['Sensor distance',distance,'ft',detailTime(water.water_at||water.received_at),water.distance_valid===0?'Invalid measurement':'Sensor-to-water distance'],['Calibrated stage',stage,'ft',detailTime(water.water_at||water.received_at),stage==='—'?'Datum not calibrated':'Relative to station datum'],['Discharge','—','cfs','No observation','Rating curve not configured'],['Radio battery',battery.battery_percent!=null?String(battery.battery_percent):'—','%',detailTime(battery.battery_at||battery.received_at),voltage!=null?waterFixed(voltage)+' V · '+detailTime(live?.voltage_at||volt?.received_at):'Meshtastic device telemetry']]));
   const series=[{label:'Distance',unit:'ft',rows:obs.map(r=>({received_at:r.received_at,value:r.distance_ft}))},{label:'Stage',unit:'ft',rows:obs.map(r=>({received_at:r.received_at,value:r.stage_ft}))},{label:'Discharge',unit:'cfs',rows:[]},{label:'Battery',unit:'%',rows:bats.map(r=>({received_at:r.received_at,value:r.battery_percent}))},{label:'Voltage',unit:'V',rows:bats.map(r=>({received_at:r.received_at,value:r.battery_voltage}))}];
   sec.append(el('h3','detail-section-title','Measurement history'),detailChart(series,station,hours));
   const tableRows=[...obs.map(r=>({at:r.received_at,values:[detailTime(r.received_at),'Water',waterFixed(r.distance_ft),waterFixed(r.stage_ft),'—','—']})),...bats.map(r=>({at:r.received_at,values:[detailTime(r.received_at),'Battery','—','—',r.battery_percent??'—',waterFixed(r.battery_voltage)]}))].sort((a,b)=>Date.parse(b.at)-Date.parse(a.at)).map(r=>r.values);
   sec.append(detailTable(['Received · MT','Sensor','Distance · ft','Stage · ft','Battery · %','Voltage · V'],tableRows));
   sec.append(el('p','workspace-source',obs.length+' water packets · '+obs.filter(r=>r.distance_valid===0).length+' invalid distances · '+bats.length+' battery packets'+(m.truncated?' · latest 12,000 per stream shown':'')));
   const btn=el('button','workspace-button','Download radio CSV');btn.type='button';btn.onclick=()=>{
    const lines=[['node_id','received_at_utc','stream','distance_valid','distance_ft','stage_calibrated','stage_ft','battery_percent','battery_voltage'],...obs.map(r=>[m.node_id,r.received_at,'water',r.distance_valid,r.distance_ft??'',r.stage_calibrated,r.stage_ft??'','','']),...bats.map(r=>[m.node_id,r.received_at,'battery','','','','',r.battery_percent??'',r.battery_voltage??''])];
    const csv=lines.map(row=>row.map(v=>'"'+String(v).replaceAll('"','""')+'"').join(',')).join(String.fromCharCode(13,10));const url=URL.createObjectURL(new Blob([csv],{type:'text/csv;charset=utf-8'})),a=el('a');a.href=url;a.download='radio-'+m.node_id.slice(1)+'-'+hours+'h.csv';document.body.append(a);a.click();a.remove();setTimeout(()=>URL.revokeObjectURL(url),1000)
   };sec.append(btn);area.append(sec)
  }
 }catch(e){area.append(el('p','workspace-alert','Linked radio history unavailable: '+e.message))}
}

async function showStateHistory(station,hours,content){
 const area=el('section','linked-history');area.append(el('h2','','Latest state gauge observations'));content.append(area);
 for(const g of externalSources(station)){
  const sec=el('div','linked-instrument');sec.append(el('h3','',g.name));area.append(sec);
  try{
   const [data,latest]=await Promise.all([stateHistoryRequest(station,g,hours),stateHistoryRequest(station,g,0)]);if(!data.station_id)throw Error(data.detail||'State data unavailable');
   if(selectedStation?.id!==station.id||Number($('#history-range').value)!==hours)return;
   const csvRows=[],series=[],cards=[];
   for(const [key,label,unit,interval,color] of [['flow','Hourly discharge','cfs',60,'#285e78'],['stage','Gauge height','ft',60,'#237c72'],['daily','Daily mean discharge','cfs',1440,'#8e6541']]){
    const stream=data[key],current=latest[key]?.rows?.at(-1)||stream?.rows?.at(-1),rows=(stream?.rows||[]).map(r=>({received_at:r.observed_at,value:r.value}));
    const stale=current&&key!=='daily'&&Date.now()-Date.parse(current.observed_at)>27*3600000;
    cards.push([label,current?waterFixed(current.value):'—',unit,detailTime(current?.observed_at),(stale?'Stale · ':'')+((latest[key]?.stored_fallback||stream?.stored_fallback)?'Stored observation':key==='daily'?'Provisional daily mean':'Utah Division of Water Rights')]);
    series.push({label,unit,interval,color,rows});for(const r of stream?.rows||[])csvRows.push([data.station_id,key,unit,r.observed_at,r.value]);
   }
   sec.append(detailCards(cards),el('h3','detail-section-title','Measurement history'),detailChart(series,station,hours));
   sec.append(el('p','workspace-source',latest.sync?.last_success_at?'Last state sync · '+meshFormat(latest.sync.last_success_at):'No successful daily sync recorded'),stateSyncButton(station,g));
   sec.append(detailTable(['Observed · MT','Gauge height · ft','Discharge · cfs'],stateHourlyRows(data).reverse().map(r=>[detailTime(r.observed_at),waterFixed(r.height_ft),waterFixed(r.discharge_cfs)])));
   const raw=el('details');raw.append(el('summary','','Full hourly table and raw CSV'));appendStateHourlyTable(raw,data,hours);sec.append(raw);
   const link=el('a','workspace-button','Utah Water Rights map');link.href=g.source_url;link.target='_blank';link.rel='noopener noreferrer';sec.append(link);
   const btn=el('button','workspace-button','Download state gauge CSV');btn.type='button';btn.disabled=!csvRows.length;btn.onclick=()=>{
    const rows=[['state_station_id','series','units','observed_at_utc','value'],...csvRows];
    const blob=new Blob([rows.map(r=>r.join(',')).join(String.fromCharCode(13,10))],{type:'text/csv;charset=utf-8'}),u=URL.createObjectURL(blob),a=el('a');a.href=u;a.download='utah-gauge-'+data.station_id+'-'+hours+'h.csv';document.body.append(a);a.click();a.remove();setTimeout(()=>URL.revokeObjectURL(u),1000)
   };sec.append(btn);
  }catch(e){sec.append(el('p','workspace-alert','State gauge history unavailable: '+e.message))}
 }
}
let detailRequest=0;
function closeStationDetail(){detailRequest++;selectedStation=null;readingCache=[];$('#history').classList.remove('show');$('#lift-view').classList.remove('station-detail-open')}
async function showReadings(station,scroll=true){
 const token=++detailRequest;station=state.stations.find(s=>s.id===station.id&&s.client_id===activeClient)||station;
 selectedStation=station;readingCache=[];const box=$('#history'),content=$('#history-content'),hours=Number($('#history-range').value),linked=meshLinks(station).length||externalSources(station).length;
 $('#export-readings').disabled=true;$('#export-readings').hidden=!!linked;$('#history-title').textContent=station.name;box.classList.add('show');$('#lift-view').classList.add('station-detail-open');content.replaceChildren(el('p','','Loading station measurements…'));if(scroll)box.scrollIntoView({behavior:'smooth',block:'start'});
 const valid=()=>detailRequest===token&&selectedStation?.id===station.id;
 try{
  const data=await request('/api/readings?station='+encodeURIComponent(station.id)+'&hours='+hours);if(!valid())return;
  readingCache=data.readings;content.replaceChildren();
  if(!linked||data.readings.length){$('#export-readings').hidden=false;$('#export-readings').disabled=!data.readings.length;renderReadings(station,data.readings,hours,data.truncated);content.prepend(detailRange(hours))}
  if(meshLinks(station).length)await showLinkedHistory(station,hours,content);
  if(!valid())return;
  if(externalSources(station).length)await showStateHistory(station,hours,content)
 }catch(e){if(valid())content.textContent=e.message}
}
function downloadReadings(){if(!selectedStation)return;const channels=stationConfig(selectedStation)?.channels||[],safe=v=>typeof v==='string'&&(['=','+','-','@'].includes(v.trim()[0])||[9,13].includes(v.charCodeAt(0)))?"'"+v:v??'';const lines=[['received_at','observed_at','alarm','level','battery','note',...channels.map(c=>safe(c.key+(c.unit?' ('+c.unit+')':'')))],...readingCache.map(r=>[r.received_at,r.observed_at||'',r.alarm?'1':'0',r.level??'',r.battery??'',safe(r.note),...channels.map(c=>safe(readValues(r)[c.key]))])],csv=lines.map(row=>row.map(value=>'"'+String(value).replaceAll('"','""')+'"').join(',')).join(String.fromCharCode(13,10)),blob=new Blob([csv],{type:'text/csv;charset=utf-8'}),url=URL.createObjectURL(blob),link=document.createElement('a');link.href=url;link.download='cces-'+selectedStation.name.toLowerCase().replace(/[^a-z0-9]+/g,'-')+'-'+$('#history-range').value+'h.csv';document.body.append(link);link.click();link.remove();setTimeout(()=>URL.revokeObjectURL(url),1000)}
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
  const station=pumpStations().find(s=>s.id===$('#pump-station').value),box=$('#pump-results');
  if(!station){box.replaceChildren(el('div','empty','No station is available for pump diagnostics.'));return}
  const hours=Number($('#pump-range').value);box.replaceChildren(el('p','','Loading motor evidence…'));
  try{const data=await request('/api/pump-diagnostics?station='+encodeURIComponent(station.id)+'&hours='+hours);if($('#pump-station').value===station.id&&Number($('#pump-range').value)===hours)renderPumpDiagnostics(data,station)}catch(e){box.replaceChildren(el('div','notice',e.message))}
}

/* CCES firmware library: authenticated administrator endpoints only. */
let fwData=null;
function fwMsg(message){document.querySelector('#fw-message').textContent=message}
function fwStat(label,value){const item=el('div','fw-stat');item.append(el('small','',label),el('strong','',String(value)));return item}
function fwWhen(value){return value?meshFormat(value):'No report'}
function fwTable(target,rows){const box=document.querySelector(target);box.replaceChildren();if(!rows.length){box.append(el('p','fw-hint','No records yet.'));return}const table=el('table','fw-table');for(const row of rows){const tr=el('tr');tr.append(el('td','',row[0]),el('td','',row[1]));table.append(tr)}box.append(table)}
function drawFirmware(){
 if(!fwData)return;
 const d=fwData,g=d.gateway||{},h=d.health?.[0]||{},now=Date.now(),received=h.received_at?Date.parse(h.received_at.replace(' ','T')+'Z'):0;
 const fresh=received&&now-received<30*60*1000;
 const phase=String(h.note||'').split('phase=')[1]?.split(',')[0];
 const stages={'0':'Idle / download retry','1':'Image staged','2':'Installing','3':'Booted','4':'Cloud boot confirmed','5':'Recovery required'};
 const stats=document.querySelector('#fw-stats');stats.replaceChildren(
   fwStat('Cloudflare policy','Version '+(g.version??'—')+(g.ota_enabled?' · OTA enabled':' · OTA off')),
   fwStat('Gateway last seen',fwWhen(h.received_at)),
   fwStat('Recovery loader',fresh&&h.note?.includes('loader_ready=1')?'Ready':'Not recently verified'),
   fwStat('Installer status',stages[phase]||'Not reported'),
   fwStat('Installed revision',String(h.note||'').split('applied=')[1]?.split(',')[0]||h.firmware||'Unknown'),
   fwStat('Continuous uptime',h.uptime_seconds==null?'Unknown':Math.floor(h.uptime_seconds/3600)+'h '+Math.floor(h.uptime_seconds%3600/60)+'m'));
 document.querySelector('#fw-disable').disabled=!g.ota_enabled;
 document.querySelector('#fw-release-count').textContent=d.releases.length+' stored release(s)';
 document.querySelector('#fw-updated').textContent='Checked '+new Date().toLocaleTimeString();
 const list=document.querySelector('#fw-releases');list.replaceChildren();
 for(const release of d.releases){
  const item=el('article','fw-release'),info=el('div'),label=el('div');
  const same=g.ota_version===release.version;
  label.append(el('strong','',release.version));
  info.append(label);
  const tags=el('div');
  tags.append(el('span','fw-tag'+(same?' live':''),same?(g.ota_enabled?'Approved for install':'Last selected'):'Available'));
  tags.append(el('span','fw-tag'+(release.storage==='github'?'':' off'),release.storage==='github'?'GitHub':'Cloudflare KV'));
  info.append(tags,el('small','','SHA-256: '+release.sha256),el('small','',Number(release.size_bytes).toLocaleString()+' bytes · '+fwWhen(release.created_at)),el('small','',release.storage==='github'?'Ready for V10 remote download':'Cloudflare-hosted: Heltec firmware host support required'));
  const cloudReady=release.storage==='cloudflare_kv'&&fresh&&h.note?.includes('fw_kv=1');
  const sourceReady=release.storage==='github'||cloudReady;
  const installed=String(h.note||'').includes('applied='+release.version);
  const actions=el('div'),btn=el('button','',installed?'Installed':sourceReady?'Approve & install':'Gateway V11 required');
  btn.type='button';btn.disabled=g.ota_enabled||!sourceReady||!fresh||!h.note?.includes('loader_ready=1')||installed;
  if(sourceReady&&!installed)btn.onclick=()=>fwDeploy(release);
  actions.append(btn);item.append(info,actions);list.append(item);
 }
 if(!d.releases.length)list.append(el('p','fw-hint','No firmware releases registered.'));
 fwTable('#fw-health',(d.health||[]).slice(0,8).map(x=>[fwWhen(x.received_at)+' · config '+x.config_version,'Uptime '+(x.uptime_seconds??'—')+' s · '+String(x.note||'No OTA status')]));
 fwTable('#fw-history',(d.actions||[]).slice(0,10).map(x=>[fwWhen(x.created_at)+' · '+x.action,((x.note||x.release_version||'')+' · by '+x.actor_email).slice(0,160)]));
}
async function loadFirmware(){if(me?.role!=='admin')return;try{fwData=await request('/api/firmware');drawFirmware()}catch(e){fwMsg('Could not read firmware controls: '+e.message)}}
async function fwDeploy(release){
 if(!confirm('This will reboot Heltec and replace its application remotely with '+release.version+'. Continue?'))return;
 const typed=prompt('Type DEPLOY to authorize this exact release:');
 if(typed!=='DEPLOY')return;
 await fwControl({action:'deploy',release_id:release.id,confirm:'DEPLOY'});
}
async function fwControl(payload){
 try{fwMsg('Updating gateway policy…');const r=await request('/api/firmware/action',{method:'POST',headers:{'content-type':'application/json'},body:JSON.stringify(payload)});fwMsg(r.unchanged?'Remote OTA is already disabled.':'Cloudflare policy version '+r.version+' saved. Gateway polls approximately every 5 minutes.');await loadFirmware()}
 catch(e){fwMsg('Action failed: '+e.message)}
}
document.querySelector('#fw-refresh').onclick=loadFirmware;
document.querySelector('#fw-disable').onclick=()=>fwControl({action:'disable'});
document.querySelector('#fw-upload').onsubmit=async e=>{
 e.preventDefault();const f=e.currentTarget,file=f.elements.bin.files[0],version=f.elements.version.value.trim(),button=f.querySelector('button[type=submit]');
 if(!file)return;if(file.size>6000000||file.size<4096){fwMsg('Firmware file must be 4 KB to 6 MB');return}
 button.disabled=true;fwMsg('Uploading '+file.name+' to Cloudflare KV and verifying checksum…');
 try{const response=await fetch('/api/firmware/upload',{method:'POST',credentials:'same-origin',headers:{'content-type':'application/octet-stream','X-Firmware-Version':version},body:file});const out=await response.json();if(!response.ok)throw Error(out.error||'Upload failed');fwMsg('Saved '+out.version+' · SHA-256 '+out.sha256+' · '+out.size_bytes+' bytes. Cloudflare-hosted install requires gateway host support.');f.reset();await loadFirmware()}
 catch(err){fwMsg('Upload failed: '+err.message)}finally{button.disabled=false}
};
document.querySelector('#fw-github').onsubmit=async e=>{
 e.preventDefault();const f=e.currentTarget,button=f.querySelector('button[type=submit]');button.disabled=true;fwMsg('Downloading and verifying GitHub firmware checksum…');
 try{const v={version:f.elements.version.value.trim(),url:f.elements.url.value.trim(),sha256:f.elements.sha.value.trim()};
  const out=await request('/api/firmware/register',{method:'POST',headers:{'content-type':'application/json'},body:JSON.stringify(v)});
  fwMsg('Verified & registered '+out.version+' ('+out.size_bytes+' bytes).');f.reset();await loadFirmware()}
 catch(err){fwMsg('Registration failed: '+err.message)}finally{button.disabled=false}
};
setInterval(()=>{if(!document.querySelector('#firmware-view').hidden)loadFirmware()},45000);

document.querySelectorAll('form[data-route]').forEach(form=>form.addEventListener('submit',async event=>{event.preventDefault();const route=form.dataset.route,payload=Object.fromEntries(new FormData(form));let endpoint='/api/'+route,method='POST';if(route==='stations'){payload.profile=builderProfile();payload.mesh_nodes=selectedMesh();if(builderEditing){endpoint='/api/stations/'+builderEditing+'/profile';method='PATCH'}}$('#message').textContent='Saving…';try{const result=await request(endpoint,{method,headers:{'content-type':'application/json'},body:JSON.stringify(payload)});$('#message').textContent=route==='users'?'Client contact saved. Add this email to Cloudflare Access manually before they can sign in.':'Saved.';if(result.token)showToken('Station '+result.id+' · gateway token',result.token);if(route==='stations'){builderReset()}else form.reset();await load();if(route==='clients')$('#message').textContent='Client created. Its new workspace is now available in Overview and navigation.'}catch(e){$('#message').textContent=e.message;if(route==='stations')$('#builder-status').textContent=e.message}}));
$('#pump-station').onchange=loadPumpDiagnostics;$('#pump-range').onchange=loadPumpDiagnostics;$('#pump-refresh').onclick=loadPumpDiagnostics;$('#refresh').onclick=()=>{load();if(selectedStation&&$('#history').classList.contains('show'))showReadings(selectedStation,false)};$('#close-history').onclick=closeStationDetail;$('#history-range').onchange=()=>{if(selectedStation)showReadings(selectedStation,false)};$('#detail-refresh').onclick=()=>{if(selectedStation){const st=selectedStation;externalCache.clear();showReadings(st,false);load()}};$('#export-readings').onclick=downloadReadings;$('#mesh-refresh').onclick=loadMesh;$('#home-refresh').onclick=load;setInterval(()=>{if(!$('#mesh-view').hidden)loadMesh()},60000);$('#station-search').oninput=draw;$('#site-filter').onchange=draw;load();setInterval(load,60_000);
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


/* Dedicated firmware manager. All requests pass Cloudflare Access and origin checks. */
const fwHex=buf=>Array.from(new Uint8Array(buf)).map(v=>v.toString(16).padStart(2,'0')).join('');
const fwName=v=>typeof v==='string' && /^[a-zA-Z0-9][a-zA-Z0-9._-]{2,62}$/.test(v);
async function firmwareApi(request,env,actor,url){
 const path=url.pathname,method=request.method;
 if(actor.role!=='admin')return fail('Forbidden',403);
 if(path==='/api/firmware'&&method==='GET'){
  const [g,health,releases,actions]=await Promise.all([
   env.DB.prepare("SELECT gateway_id,version,ota_enabled,ota_version,ota_url,ota_sha256,updated_at FROM mesh_gateway_config WHERE gateway_id='heltec-moab'").first(),
   env.DB.prepare("SELECT received_at,uptime_seconds,config_version,last_http_status,note FROM mesh_gateway_health WHERE gateway_id='heltec-moab' ORDER BY id DESC LIMIT 12").all(),
   env.DB.prepare("SELECT id,version,sha256,size_bytes,file_url,storage,created_at,created_by FROM mesh_firmware_releases WHERE gateway_id='heltec-moab' ORDER BY created_at DESC LIMIT 30").all(),
   env.DB.prepare("SELECT a.action,a.created_at,a.actor_email,a.note,a.config_version,r.version AS release_version FROM mesh_firmware_actions a LEFT JOIN mesh_firmware_releases r ON r.id=a.release_id WHERE a.gateway_id='heltec-moab' ORDER BY a.created_at DESC LIMIT 30").all()
  ]);
  return json({gateway:g,health:health.results,releases:releases.results,actions:actions.results,cloudflare_storage_ready:!!env.FW_BIN});
 }
 if(path==='/api/firmware/upload'&&method==='POST'){
  if(!env.FW_BIN)return fail('Firmware storage unavailable',503);
  if(!request.headers.get('content-type')?.startsWith('application/octet-stream'))return fail('Upload must be a raw .bin file',415);
  const version=request.headers.get('x-firmware-version')?.trim();
  if(!fwName(version))return fail('Release name must be 3–63 letters, numbers, dash, period, or underscore');
  if(await env.DB.prepare('SELECT id FROM mesh_firmware_releases WHERE version=?').bind(version).first())return fail('Release name already exists',409);
  const expected=Number(request.headers.get('content-length')||0);
  if(expected>6000000)return fail('Maximum firmware size is 6 MB',413);
  const bytes=await request.arrayBuffer(),arr=new Uint8Array(bytes);
  if(bytes.byteLength<4096||bytes.byteLength>6000000)return fail('Firmware must be 4 KB to 6 MB',413);
  if(arr[0]!==0xe9)return fail('Not an ESP32 application image (magic byte mismatch)',400);
  const sha=fwHex(await crypto.subtle.digest('SHA-256',bytes));
  const token=crypto.randomUUID().replace(/-/g,'')+crypto.randomUUID().replace(/-/g,'');
  const key='heltec-v10/'+token;
  await env.FW_BIN.put(key,bytes);
  const pathUrl='https://cces-mesh-remote.raspy-lake-a7f4.workers.dev/v10/firmware/'+token;
  const releaseId=crypto.randomUUID();
  try{
   await env.DB.prepare("INSERT INTO mesh_firmware_releases(id,gateway_id,version,sha256,size_bytes,file_url,storage,created_by) VALUES (?,'heltec-moab',?,?,?,?,?,?)")
    .bind(releaseId,version,sha,bytes.byteLength,pathUrl,'cloudflare_kv',actor.email).run();
  }catch(e){await env.FW_BIN.delete(key);throw e}
  await env.DB.prepare("INSERT INTO mesh_firmware_actions(id,gateway_id,action,release_id,actor_email,note) VALUES (?,'heltec-moab','upload',?,?,?)")
   .bind(crypto.randomUUID(),releaseId,actor.email,'KV image stored; requires gateway Cloudflare-host support').run();
  return json({ok:true,id:releaseId,version,sha256:sha,size_bytes:bytes.byteLength,storage:'cloudflare_kv',gateway_host_supported:false},201);
 }
 if(path==='/api/firmware/register'&&method==='POST'){
  const v=await body(request),version=clean(v.version,63),urlText=String(v.url||'').trim(),expected=String(v.sha256||'').trim().toLowerCase();
  if(!fwName(version)||!(/^[a-f0-9]{64}$/).test(expected)||urlText.length>1024)return fail('Valid name, URL and SHA-256 required');
  let link;
  try{link=new URL(urlText)}catch{return fail('Invalid URL')}
  if(link.protocol!=='https:'||link.username||link.password||link.search||link.hash||link.hostname!=='raw.githubusercontent.com'||!link.pathname.startsWith('/canyoncountryadventure/firmware/'))return fail('Only a raw BIN URL from the approved firmware repository is permitted',400);
  if(await env.DB.prepare('SELECT id FROM mesh_firmware_releases WHERE version=?').bind(version).first())return fail('Release name already exists',409);
  const response=await fetch(link.toString(),{redirect:'follow'});
  if(!response.ok)return fail('GitHub download returned '+response.status,502);
  if(Number(response.headers.get('content-length')||0)>6000000)return fail('Firmware exceeds 6 MB',413);
  const bytes=await response.arrayBuffer();
  if(bytes.byteLength<4096||bytes.byteLength>6000000||new Uint8Array(bytes)[0]!==0xe9)return fail('Invalid ESP32-S3 application BIN',400);
  const actual=fwHex(await crypto.subtle.digest('SHA-256',bytes));
  if(actual!==expected)return fail('SHA-256 mismatch. Release not registered.',400);
  const rid=crypto.randomUUID();
  await env.DB.prepare("INSERT INTO mesh_firmware_releases(id,gateway_id,version,sha256,size_bytes,file_url,storage,created_by) VALUES (?,'heltec-moab',?,?,?,?,?,?)")
   .bind(rid,version,actual,bytes.byteLength,link.toString(),'github',actor.email).run();
  await env.DB.prepare("INSERT INTO mesh_firmware_actions(id,gateway_id,action,release_id,actor_email,note) VALUES (?,'heltec-moab','register',?,?,?)")
   .bind(crypto.randomUUID(),rid,actor.email,'Verified GitHub BIN SHA-256').run();
  return json({ok:true,id:rid,version,size_bytes:bytes.byteLength,sha256:actual},201);
 }
 if(path==='/api/firmware/action'&&method==='POST'){
  const v=await body(request);
  if(v.action==='disable'){
   const current=await env.DB.prepare("SELECT version,ota_enabled FROM mesh_gateway_config WHERE gateway_id='heltec-moab'").first();
   if(!current)return fail('Gateway configuration unavailable',503);
   if(!current.ota_enabled)return json({ok:true,version:current.version,unchanged:true});
   const update=await env.DB.prepare("UPDATE mesh_gateway_config SET ota_enabled=0,version=version+1,updated_at=CURRENT_TIMESTAMP WHERE gateway_id='heltec-moab' AND ota_enabled=1 RETURNING version").first();
   if(!update)return fail('Configuration changed; refresh',409);
   await env.DB.prepare("INSERT INTO mesh_firmware_actions(id,gateway_id,action,config_version,actor_email,note) VALUES (?,'heltec-moab','disable',?,?,?)")
    .bind(crypto.randomUUID(),update.version,actor.email,'Remote firmware authorization disabled').run();
   return json({ok:true,version:update.version});
  }
  if(v.action!=='deploy'||v.confirm!=='DEPLOY')return fail('Explicit DEPLOY confirmation required',400);
  const release=await env.DB.prepare("SELECT id,version,sha256,file_url,storage,created_at FROM mesh_firmware_releases WHERE gateway_id='heltec-moab' AND id=?").bind(v.release_id).first();
  if(!release)return fail('Release does not exist',404);
  const h=await env.DB.prepare("SELECT received_at,note FROM mesh_gateway_health WHERE gateway_id='heltec-moab' ORDER BY id DESC LIMIT 1").first();
  const age=h?Date.now()-Date.parse(String(h.received_at).replace(' ','T')+'Z'):Infinity;
  if(age>1800000||!h?.note?.includes('loader_ready=1'))return fail('CCA recovery loader has not checked in during the past 30 minutes',409);
  if(String(h.note).includes('applied='+release.version))return fail('This release is already installed and verified',409);
  if(release.storage==='cloudflare_kv'){
   if(!h.note.includes('fw_kv=1'))return fail('Gateway V11 with Cloudflare firmware download support is required',409);
   const readyAt=Date.parse(String(release.created_at).replace(' ','T')+'Z')+120000;
   if(Date.now()<readyAt)return fail('New Cloudflare KV upload must propagate for two minutes before installation',409);
   const token=release.file_url.split('/').at(-1);
   if(!/^[a-f0-9]{64}$/.test(token)||!env.FW_BIN)return fail('Cloudflare firmware store unavailable',503);
   const bytes=await env.FW_BIN.get('heltec-v10/'+token,'arrayBuffer');
   if(!bytes||fwHex(await crypto.subtle.digest('SHA-256',bytes))!==release.sha256)return fail('Cloudflare BIN is missing or failed SHA-256 verification',409);
  }else if(release.storage!=='github')return fail('Unrecognized firmware storage',409);
  const update=await env.DB.prepare("UPDATE mesh_gateway_config SET ota_enabled=1,ota_version=?,ota_url=?,ota_sha256=?,version=version+1,updated_at=CURRENT_TIMESTAMP WHERE gateway_id='heltec-moab' AND ota_enabled=0 RETURNING version")
   .bind(release.version,release.file_url,release.sha256).first();
  if(!update)return fail('Remote OTA already enabled. Disable it before approving another release.',409);
  await env.DB.prepare("INSERT INTO mesh_firmware_actions(id,gateway_id,action,release_id,config_version,actor_email,note) VALUES (?,'heltec-moab','deploy',?,?,?,?)")
   .bind(crypto.randomUUID(),release.id,update.version,actor.email,'Explicit approval and loader heartbeat verified').run();
  return json({ok:true,version:update.version,approved_release:release.version});
 }
 return fail('Firmware action not found',404);
}

function v14ValidSlots(s) {
  const modes={1949224949:3,1695962694:2,1683604927:1,2004386937:1,2425602407:1,3044869407:1,1577197109:1,647393146:1,2650172798:1,4241345683:1};
  const mask=m=>m===0?1:m===1?2:m===2?3:0;
  if(!Array.isArray(s)||s.length!==4)return false;
  for(let i=0;i<4;i++){
    const x=s[i];if(!x||!Number.isInteger(x.node)||!Number.isInteger(x.interval_minutes)||!Number.isInteger(x.mode))return false;
    if(x.node===0){if(x.interval_minutes!==0||x.mode!==0)return false;continue;}
    const m=mask(x.mode);
    if(!m||!modes[x.node]||(modes[x.node]&m)!==m||![15,30,45,60,180,360,720,1440].includes(x.interval_minutes))return false;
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


const MESH_LINK_SUMMARY="SELECT l.station_id,m.node_num,m.node_id,m.long_name,m.sensor_model,m.enabled,m.report_interval_minutes,o.received_at AS water_at,o.distance_valid,o.distance_mm,o.stage_calibrated,o.stage_mm,b.received_at AS battery_at,b.battery_percent,bv.battery_voltage,bv.received_at AS voltage_at FROM station_mesh_links l JOIN stations st ON st.id=l.station_id JOIN mesh_stations m ON m.node_num=l.node_num LEFT JOIN mesh_observations o ON o.id=(SELECT id FROM mesh_observations WHERE node_num=m.node_num ORDER BY received_at DESC,id DESC LIMIT 1) LEFT JOIN mesh_device_telemetry b ON b.id=(SELECT id FROM mesh_device_telemetry WHERE node_num=m.node_num AND battery_percent BETWEEN 0 AND 100 ORDER BY received_at DESC,id DESC LIMIT 1) LEFT JOIN mesh_device_telemetry bv ON bv.id=(SELECT id FROM mesh_device_telemetry WHERE node_num=m.node_num AND battery_voltage IS NOT NULL ORDER BY received_at DESC,id DESC LIMIT 1)";
async function validateMeshNodes(env,nodes,stationId){
 if(nodes===undefined)return null;
 if(!Array.isArray(nodes)||nodes.length>16||nodes.some(n=>!Number.isSafeInteger(n)||n<1||n>4294967295)||new Set(nodes).size!==nodes.length)throw Error('Invalid mesh node selection');
 for(const n of nodes){const row=await env.DB.prepare('SELECT m.enabled,l.station_id FROM mesh_stations m LEFT JOIN station_mesh_links l ON l.node_num=m.node_num WHERE m.node_num=?').bind(n).first();if(!row||(!row.enabled&&row.station_id!==stationId)||(row.station_id&&row.station_id!==stationId))throw Error('Mesh node unavailable or assigned to another station: '+n)}
 return nodes;
}


const UTAH_GAUGES=Object.freeze({
 cvic:{name:'Castle Valley Irrigation Company diversion',lat:38.65077,lon:-109.41620,aliases:['CASTLE VALLEY IRRIGATION COMPANY DIVERSION','CASTLE VALLEY IRRIGATION CO DIVERSION','CASTLE VALLEY IRRIGATION COMPANY','CASTLE VALLEY IRRIGATION CO']}
});
const HYDRO_STATE_STREAMS=Object.freeze({
 cvic:{station_id:9921,station_name:'CVIC DIVERSION',flow:'01a04875-ee71-7c5e-93c0-694701ec8661',stage:'01a04875-f62c-7712-9b23-ebe4c620b55a',daily:'01a04875-fe2f-788e-8162-41312d0a01ff'}
});
async function hydroStateSeries(id,hours,step,now=Date.now()){
 const q=new URL("https://hydroserver.waterrights.utah.gov/api/sensorthings/v1.1/Datastreams('"+id+"')/Observations");
 q.searchParams.set('$orderby','phenomenonTime desc');q.searchParams.set('$top',String(hours===0?1:Math.min(1000,Math.ceil(hours/step)+3)));
 try{
  const r=await fetch(q.toString(),{redirect:'error',headers:{Accept:'application/json'},signal:AbortSignal.timeout(12000),cf:{cacheEverything:true,cacheTtl:300}});
  if(!r.ok)return {state:'unavailable',rows:[],detail:'HydroServer HTTP '+r.status};
  const j=await r.json();if(!Array.isArray(j.value))return {state:'unavailable',rows:[],detail:'Invalid source response'};
  const unique=new Map();
  for(const x of j.value){const t=Date.parse(x.phenomenonTime);if(typeof x.result!=='number'||!Number.isFinite(x.result)||!Number.isFinite(t)||t>now)continue;if(hours&&t<now-hours*3600000)continue;unique.set(t,{observed_at:new Date(t).toISOString(),value:x.result,quality:x.resultQuality??null})}
  const rows=[...unique.entries()].sort((a,b)=>a[0]-b[0]).map(x=>x[1]);return {state:rows.length?'ok':'empty',rows};
 }catch{return {state:'unavailable',rows:[],detail:'HydroServer unavailable'}}
}
async function readStateHistory(key,hours,db){
 const g=HYDRO_STATE_STREAMS[key];if(!g)return null;
 const fields=[['flow',g.flow,1],['stage',g.stage,1],['daily',g.daily,24]];
 const now=Date.now(),cutoff=new Date(now-(hours||48)*3600000).toISOString();
 const storedPromise=db?(async()=>{try{const q=await db.prepare('SELECT series,observed_at,value FROM state_gauge_observations WHERE source_key=? AND observed_at>=? ORDER BY observed_at').bind(key,cutoff).all();return q.results||[]}catch{return []}})():Promise.resolve([]);
 const [live,stored]=await Promise.all([Promise.all(fields.map(([,id,step])=>hydroStateSeries(id,hours,step,now))),storedPromise]);
 const output={station_id:g.station_id,station_name:g.station_name,source:'Utah DWRi HydroServer'};
 const known=new Map(stored.map(r=>[r.series+'/'+r.observed_at,r.value])),updates=[];
 for(let i=0;i<fields.length;i++){
  const [name]=fields[i],remote=live[i],rows=new Map(stored.filter(r=>r.series===name).map(r=>[r.observed_at,{observed_at:r.observed_at,value:r.value}]));
  for(const r of remote.rows){rows.set(r.observed_at,r);if(known.get(name+'/'+r.observed_at)!==r.value)updates.push([key,name,r.observed_at,r.value])}
  let ordered=[...rows.values()].sort((a,b)=>a.observed_at.localeCompare(b.observed_at));if(!hours)ordered=ordered.slice(-1);
  output[name]={state:ordered.length?'ok':remote.state,rows:ordered,stored_fallback:remote.state!=='ok'&&ordered.length>0,detail:remote.detail};
 }
 if(db&&updates.length){try{await db.prepare("INSERT INTO state_gauge_observations(source_key,series,observed_at,value) SELECT json_extract(value,'$[0]'),json_extract(value,'$[1]'),json_extract(value,'$[2]'),json_extract(value,'$[3]') FROM json_each(?) WHERE 1 ON CONFLICT(source_key,series,observed_at) DO UPDATE SET value=excluded.value WHERE value<>excluded.value").bind(JSON.stringify(updates)).run()}catch(e){console.warn('State observation persistence unavailable',e?.message)}}
 return output;
}

// Persist incremental state observations independently of dashboard visits.
// Each stream has its own watermark; never advance a stream past an incomplete page scan.
async function syncStateGauge(db,key){
 const g=HYDRO_STATE_STREAMS[key];if(!g)throw Error('Unknown state source');
 const start=new Date().toISOString(),now=Date.now(),results=[];
 for(const name of ['flow','stage','daily']){
  let added=0;
  try{
   const latest=await db.prepare('SELECT max(observed_at) AS latest FROM state_gauge_observations WHERE source_key=? AND series=?').bind(key,name).first();
   const cutoff=latest?.latest||new Date(now-30*86400000).toISOString(),stop=Date.parse(cutoff);
   const base=new URL("https://hydroserver.waterrights.utah.gov/api/sensorthings/v1.1/Datastreams('"+g[name]+"')/Observations");
   base.searchParams.set('$orderby','phenomenonTime desc');base.searchParams.set('$top','500');
   let url=base,complete=false;const records=new Map(),seen=new Set();
   for(let page=0;page<12;page++){
    if(seen.has(url.href))throw Error('Repeated upstream page');seen.add(url.href);
    let response;for(let attempt=0;attempt<2;attempt++){try{response=await fetch(url.href,{headers:{Accept:'application/json','User-Agent':'CCES-State-Sync/1.0'},redirect:'manual',signal:AbortSignal.timeout(10000),cf:{cacheTtl:0,cacheEverything:false}});if(!response.ok)throw Error('HTTP '+response.status);break}catch(e){if(attempt===1)throw e}}
    const payload=await response.json();if(!Array.isArray(payload.value))throw Error('Invalid observations response');
    let reached=false;
    for(const r of payload.value){const t=Date.parse(r.phenomenonTime);if(!Number.isFinite(t))continue;if(t<=stop)reached=true;if(t<stop||t>now||typeof r.result!=='number'||!Number.isFinite(r.result))continue;records.set(new Date(t).toISOString(),r.result)}
    const next=payload['@iot.nextLink'];if(reached||!next||!payload.value.length){complete=true;break}
    const candidate=new URL(next,url);if(candidate.origin!==base.origin||decodeURIComponent(candidate.pathname)!==decodeURIComponent(base.pathname))throw Error('Unexpected pagination endpoint');url=candidate;
   }
   if(!complete)throw Error('Catch-up exceeds 12 pages; no watermark advanced');
   const rows=[...records].map(([at,value])=>[key,name,at,value]);
   if(rows.length){const res=await db.prepare("INSERT INTO state_gauge_observations(source_key,series,observed_at,value) SELECT json_extract(value,'$[0]'),json_extract(value,'$[1]'),json_extract(value,'$[2]'),json_extract(value,'$[3]') FROM json_each(?) WHERE 1 ON CONFLICT(source_key,series,observed_at) DO UPDATE SET value=excluded.value WHERE value<>excluded.value").bind(JSON.stringify(rows)).run();added=res.meta?.changes??rows.length}
   results.push({series:name,ok:true,changed:added});
  }catch(e){results.push({series:name,ok:false,error:String(e?.message||'Sync failed').slice(0,140)})}
 }
 const ok=results.every(r=>r.ok),status=ok?'ok':results.some(r=>r.ok)?'partial':'failed';
 await db.prepare("INSERT INTO state_gauge_sync_health(source_key,attempted_at,status,last_success_at,detail) VALUES(?,?,?,?,?) ON CONFLICT(source_key) DO UPDATE SET attempted_at=excluded.attempted_at,status=excluded.status,last_success_at=COALESCE(excluded.last_success_at,state_gauge_sync_health.last_success_at),detail=excluded.detail").bind(key,start,status,ok?new Date().toISOString():null,JSON.stringify(results)).run();
 return {ok,status,results,changed:results.reduce((n,r)=>n+(r.changed||0),0)};
}
async function readStoredState(key,hours,db){
 const g=HYDRO_STATE_STREAMS[key];if(!g)return null;
 const health=await db.prepare('SELECT attempted_at,status,last_success_at,detail FROM state_gauge_sync_health WHERE source_key=?').bind(key).first();
 const now=Date.now(),cutoff=new Date(now-hours*3600000).toISOString();
 const output={station_id:g.station_id,station_name:g.station_name,source:'Utah DWRi HydroServer',sync:health||null};
 for(const name of ['flow','stage','daily']){
  const q=hours?await db.prepare('SELECT observed_at,value FROM state_gauge_observations WHERE source_key=? AND series=? AND observed_at>=? ORDER BY observed_at').bind(key,name,cutoff).all():await db.prepare('SELECT observed_at,value FROM state_gauge_observations WHERE source_key=? AND series=? ORDER BY observed_at DESC LIMIT 1').bind(key,name).all();
  const rows=q.results||[];output[name]={state:rows.length?'ok':'empty',rows,stored_fallback:health?.status==='failed'||health?.status==='partial'};
 }
 return output;
}

const STATE_GAUGE_LAYER='https://services.arcgis.com/ZzrwjTRez6FJiOq4/ArcGIS/rest/services/Utah_Diversion_Measurement_Stations/FeatureServer/0';
const STATE_GAUGE_PORTAL='https://maps.waterrights.utah.gov/EsriMap/map.asp?layersToAdd=distribution';
function gaugeName(v){return String(v||'').toUpperCase().replace(/[^A-Z0-9]+/g,' ').trim()}
function selectUtahGauge(key,features){
 const g=UTAH_GAUGES[key];if(!g||!Array.isArray(features))return null;
 const matches=features.filter(f=>{
   const a=f?.attributes||{},p=f?.geometry||{};
   if(!Number.isInteger(a.STATION_ID)||a.STATION_ID<=0||!g.aliases.includes(gaugeName(a.STATION_NAME)))return false;
   if(!Number.isFinite(p.x)||!Number.isFinite(p.y))return false;
   return Math.hypot((p.x-g.lon)*Math.cos(g.lat*Math.PI/180),p.y-g.lat)*111195<=500;
 });
 if(matches.length!==1)return null;
 const a=matches[0].attributes;
 // Preserve state-provided values and timestamp text exactly. No unit or timezone inference.
 const txt=v=>typeof v==='string'?v.slice(0,160):Number.isFinite(v)?String(v):null;
 return {station_id:a.STATION_ID,station_name:txt(a.STATION_NAME),value:txt(a.VALUE),last_reading:txt(a.LAST_READING),status:txt(a.STATUS)};
}
async function readUtahGauge(key){
 const g=UTAH_GAUGES[key];if(!g)return {state:'unverified',detail:'Unknown source'};
 const q=new URL(STATE_GAUGE_LAYER+'/query');
 for(const [k,v] of Object.entries({where:'1=1',geometry:[g.lon-.007,g.lat-.006,g.lon+.007,g.lat+.006].join(','),geometryType:'esriGeometryEnvelope',inSR:'4326',outSR:'4326',spatialRel:'esriSpatialRelIntersects',outFields:'STATION_ID,STATION_NAME,SYSTEM_NAME,VALUE,LAST_READING,STATUS',returnGeometry:'true',f:'json',resultRecordCount:'100'}))q.searchParams.set(k,v);
 try{
  const r=await fetch(q.toString(),{redirect:'error',headers:{Accept:'application/json'},signal:AbortSignal.timeout(10000),cf:{cacheTtl:300,cacheEverything:true}});
  if(!r.ok)return {state:'unavailable',detail:'State service HTTP '+r.status};
  const payload=await r.json();
  if(payload.error||payload.exceededTransferLimit||!Array.isArray(payload.features))return {state:'unavailable',detail:'Incomplete state response'};
  const found=selectUtahGauge(key,payload.features);
  return found?{state:'matched',...found}:{state:'unverified',detail:'No unique name and location match in active state feed'};
 }catch{return {state:'unavailable',detail:'State data service unavailable'}}
}

async function api(request, env, actor, url) {
  const path = url.pathname, method = request.method;
  if (method !== 'GET' && (request.headers.get('origin') !== url.origin)) return fail('Origin mismatch', 403);
  if(path==='/api/portfolio'&&method==='GET'){
    if(actor.role!=='admin')return fail('Forbidden',403);
    const [stations,gateway]=await Promise.all([
      env.DB.prepare("SELECT s.node_num,s.long_name,s.sensor_model,s.report_interval_minutes,o.received_at AS water_at,o.distance_mm,o.distance_valid,o.stage_mm,o.stage_calibrated,b.received_at AS battery_at,b.battery_percent FROM mesh_stations s LEFT JOIN mesh_observations o ON o.id=(SELECT id FROM mesh_observations WHERE node_num=s.node_num ORDER BY received_at DESC,id DESC LIMIT 1) LEFT JOIN mesh_device_telemetry b ON b.id=(SELECT id FROM mesh_device_telemetry WHERE node_num=s.node_num AND battery_percent BETWEEN 0 AND 100 ORDER BY received_at DESC,id DESC LIMIT 1) WHERE s.enabled=1 AND NOT EXISTS (SELECT 1 FROM station_mesh_links l WHERE l.node_num=s.node_num) ORDER BY s.long_name").all(),
      env.DB.prepare("SELECT gateway_id,received_at,firmware,config_version FROM mesh_gateway_health ORDER BY id DESC LIMIT 1").first()
    ]);
    return json({stations:stations.results,gateway});
  }
  if(path==='/api/workspaces/watersheds'&&method==='GET'){
    if(actor.role!=='admin')return fail('Forbidden',403);
    // Dedicated read-only Neon role: only the station_summary view is readable.
    // No owner DB credential or private Vercel cookie is forwarded.
    if(env.WATERSHED_PORTAL_DSN){
      try{
        const dsn=env.WATERSHED_PORTAL_DSN, parsed=new URL(dsn);
        if(!['postgresql:','postgres:'].includes(parsed.protocol)||!parsed.hostname.endsWith('.neon.tech')||parsed.username!=='cces_monitor_summary_reader'||parsed.pathname!=='/moab_watersheds')throw Error('Invalid summary connection');
        const query="SELECT COALESCE(jsonb_agg(to_jsonb(s) ORDER BY s.station_name),'[]'::jsonb)::text AS stations FROM cces_monitor_portal.station_summary s";
        const result=await fetch('https://'+parsed.hostname+'/sql',{method:'POST',redirect:'error',headers:{'Content-Type':'application/json','Neon-Connection-String':dsn,'Neon-Raw-Text-Output':'true','Neon-Array-Mode':'false'},body:JSON.stringify({query,params:[]}),signal:AbortSignal.timeout(12000)});
        if(!result.ok)throw Error('Summary service unavailable');
        const payload=await result.json(),raw=payload?.rows?.[0]?.stations;
        const stations=typeof raw==='string'?JSON.parse(raw):raw;
        if(!Array.isArray(stations)||stations.length>250)throw Error('Invalid station summary');
        const iso=v=>v&&Number.isFinite(Date.parse(v))?new Date(v).toISOString():null;
        return json({stations:stations.map(s=>({node_num:Number(s.node_num),station_name:s.station_name,waterbody:s.waterbody,station_type:s.station_type,latest:(s.latest||[]).map(r=>({...r,observed_at:iso(r.observed_at),received_at:iso(r.received_at)}))})),public_only:false,backup_active:false});
      }catch{/* Fail closed for private data, then offer explicitly labeled public fallback. Never log DSN or response bodies. */}
    }
    // Fallback uses only the published public feed; do not forward any cookies, keys, or identity.
    try{
      const upstream=await fetch('https://seutahwatersheds.vercel.app/api/watershed-readings?hours=6',{method:'GET',redirect:'error',headers:{Accept:'application/json'},signal:AbortSignal.timeout(12000)});
      if(!upstream.ok)return fail('Watershed public feed HTTP '+upstream.status,503);
      const data=await upstream.json();
      if(data.ok!==true||!Array.isArray(data.stations)||!Array.isArray(data.latest))return fail('Invalid watershed feed',503);
      const finite=x=>typeof x==='number'&&Number.isFinite(x)?x:null;
      const label=x=>typeof x==='string'?x.slice(0,160):'';
      const privateNodes=new Set([647393146,2650172798,4241345683,1252758033,3044869407,3943979587]);
      const stations=data.stations.filter(s=>!privateNodes.has(Number(s.node_num))).map(s=>({
        node_num:Number(s.node_num),station_name:label(s.station_name),waterbody:label(s.waterbody),station_type:label(s.station_type),
        latest:data.latest.filter(r=>Number(r.node_num)===Number(s.node_num)).map(r=>{
          const m=r.metrics||{};
          return {telemetry_type:label(r.telemetry_type),observed_at:label(r.observed_at),received_at:label(r.received_at),temperature_c:finite(r.temperature_c??m.temperature_c),
            metrics:{water_level_ft:finite(m.water_level_ft),stage_mm:finite(m.stage_mm),distance_mm:finite(m.distance_mm),stage_calibrated:m.stage_calibrated===true,distance_valid:m.distance_valid!==false,battery_level:finite(m.battery_level),soil_moisture_percent:finite(m.soil_moisture_percent)}};
        })
      }));
      return json({stations,public_only:true,backup_active:data.backup_active===true});
    }catch{return fail('Watershed public feed unavailable',503)}
  }
  if(path.startsWith('/api/firmware'))return firmwareApi(request,env,actor,url);
  
const DM_WATCH_NODES=new Set([1949224949,1695962694,1683604927,2004386937,2425602407,3044869407,1577197109,647393146,2650172798,4241345683]);
if(path==='/api/mesh/scheduled/history'&&method==='GET'){
 if(actor.role!=='admin')return fail('Forbidden',403);
 const r=await env.DB.prepare("SELECT received_at,v14_json FROM mesh_gateway_health WHERE gateway_id='heltec-moab' AND v14_json IS NOT NULL ORDER BY id DESC LIMIT 96").all();
 return json({samples:(r.results||[]).reverse().map(x=>({received_at:x.received_at,...JSON.parse(x.v14_json)}))});
}
if(path==='/api/mesh/scheduled'&&method==='POST'){
 if(actor.role!=='admin')return fail('Forbidden',403);
 const v=await body(request);
 const c=v14Control(await env.DB.prepare("SELECT * FROM mesh_gateway_v14_controls WHERE gateway_id='heltec-moab'").first());
 if(!c)return fail('V14 controls unavailable',503);
 if(v.action==='controls'){
   if(v.expected_revision!==c.control_revision||typeof v.verbose_diagnostics!=='boolean'||![0,12,24,168].includes(v.preventive_reboot_hours))return fail('Invalid or stale controls; refresh',409);
   if(v.verbose_diagnostics===c.verbose_diagnostics&&v.preventive_reboot_hours===c.preventive_reboot_hours)return json({ok:true,unchanged:true});
   const r=await env.DB.prepare("UPDATE mesh_gateway_v14_controls SET verbose_diagnostics=?,preventive_reboot_hours=?,control_revision=control_revision+1,updated_at=CURRENT_TIMESTAMP WHERE gateway_id='heltec-moab' AND control_revision=? RETURNING control_revision").bind(v.verbose_diagnostics?1:0,v.preventive_reboot_hours,c.control_revision).first();
   return r?json({ok:true,revision:r.control_revision}):fail('Controls changed; refresh',409);
 }
 if(v.expected_revision!==c.revision||!['save_slots','force_cloud','use_device'].includes(v.action))return fail('Stale schedule revision; refresh',409);
 const report=await env.DB.prepare("SELECT firmware,reported_at,snapshot_json FROM mesh_gateway_dm_state WHERE gateway_id='heltec-moab'").first();
 let actual=null;try{actual=JSON.parse(report?.snapshot_json||'null')}catch{}
 const dirty=report?.firmware==='HELTEC-GATEWAY-V14'&&actual?.schedule_dirty===true;
 if(v.action==='save_slots'&&dirty)return fail('Device has pending local changes. Adopt device or explicitly force dashboard.',409);
 let slots=v.slots;
 if(v.action==='use_device'){
   if(!dirty||Date.now()-Date.parse(report.reported_at.replace(' ','T')+'Z')>30*60000)return fail('No fresh pending device schedule',409);
   slots=actual.configured_polls;
 }
 if(!v14ValidSlots(slots))return fail('Four slots required; invalid station, mode, interval or duplicate sensor',400);
 slots=v14Slots(slots);
 if(v.action==='save_slots'&&JSON.stringify(slots)===JSON.stringify(c.slots))return json({ok:true,unchanged:true});
 const r=await env.DB.prepare("UPDATE mesh_gateway_v14_controls SET slots_json=?,schedule_revision=schedule_revision+1,force_revision=?,updated_at=CURRENT_TIMESTAMP WHERE gateway_id='heltec-moab' AND schedule_revision=? RETURNING schedule_revision")
   .bind(JSON.stringify(slots),v.action==='force_cloud'?c.revision+1:0,c.revision).first();
 return r?json({ok:true,revision:r.schedule_revision}):fail('Schedule changed; refresh',409);
}
if(path==='/api/mesh/dm'&&method==='GET'){
 if(actor.role!=='admin')return fail('Forbidden',403);
 const [g,h,overrides,reported,actions,reset,controls]=await Promise.all([
  env.DB.prepare("SELECT gateway_id,version,ota_enabled FROM mesh_gateway_config WHERE gateway_id='heltec-moab'").first(),
  env.DB.prepare("SELECT received_at,firmware,config_version,uptime_seconds,last_http_status,queue_depth,note,v14_json,datetime(received_at,'-'||uptime_seconds||' seconds') AS estimated_boot_at FROM mesh_gateway_health WHERE gateway_id='heltec-moab' ORDER BY id DESC LIMIT 1").first(),
  env.DB.prepare("SELECT node_num,enabled,interval_minutes,updated_at FROM mesh_gateway_dm_overrides ORDER BY node_num").all(),
  env.DB.prepare("SELECT reported_at,firmware,config_version,snapshot_json FROM mesh_gateway_dm_state WHERE gateway_id='heltec-moab'").first(),
  env.DB.prepare("SELECT node_num,enabled,interval_minutes,config_version,actor_email,created_at FROM mesh_gateway_dm_actions ORDER BY created_at DESC LIMIT 20").all(),
  env.DB.prepare("SELECT received_at,firmware,uptime_seconds,reset_reason,detail,boot_token,datetime(received_at,'-'||uptime_seconds||' seconds') AS estimated_boot_at FROM mesh_gateway_reset_diag WHERE gateway_id='heltec-moab' ORDER BY id DESC LIMIT 1").first(),
  env.DB.prepare("SELECT * FROM mesh_gateway_v14_controls WHERE gateway_id='heltec-moab'").first()
 ]);
 let snap=null;
 if(reported){try{snap=JSON.parse(reported.snapshot_json)}catch{}}
 return json({gateway:g,health:h,overrides:overrides.results||[],reported:reported?{reported_at:reported.reported_at,firmware:reported.firmware,config_version:reported.config_version,snapshot:snap}:null,reset,scheduled:v14Control(controls),actions:actions.results||[]});
}
if(path==='/api/mesh/dm'&&method==='POST'){
 if(actor.role!=='admin')return fail('Forbidden',403);
 const v=await body(request),node=Number(v.node_num),minutes=Number(v.interval_minutes);
 if(!Number.isInteger(node)||!DM_WATCH_NODES.has(node)||typeof v.enabled!=='boolean'||![15,30,45,60,360,720,1440].includes(minutes))return fail('Only known Heltec V9 rescue-watch nodes and supported intervals are allowed',400);
 const [old,g,amount]=await Promise.all([
  env.DB.prepare("SELECT enabled,interval_minutes FROM mesh_gateway_dm_overrides WHERE node_num=?").bind(node).first(),
  env.DB.prepare("SELECT version FROM mesh_gateway_config WHERE gateway_id='heltec-moab'").first(),
  env.DB.prepare("SELECT count(*) AS n FROM mesh_gateway_dm_overrides").first()
 ]);
 if(!g)return fail('Gateway config missing',503);
 if(old&&Number(old.enabled)===(v.enabled?1:0)&&Number(old.interval_minutes)===minutes)return json({ok:true,version:g.version,unchanged:true});
 if(!old&&Number(amount?.n||0)>=16)return fail('Maximum sixteen remote DM overrides',409);
 const changes=await env.DB.batch([
  env.DB.prepare("INSERT INTO mesh_gateway_dm_overrides(node_num,enabled,interval_minutes,updated_at) VALUES (?,?,?,CURRENT_TIMESTAMP) ON CONFLICT(node_num) DO UPDATE SET enabled=excluded.enabled,interval_minutes=excluded.interval_minutes,updated_at=CURRENT_TIMESTAMP").bind(node,v.enabled?1:0,minutes),
  env.DB.prepare("UPDATE mesh_gateway_config SET version=version+1,updated_at=CURRENT_TIMESTAMP WHERE gateway_id='heltec-moab' RETURNING version")
 ]);
 const version=changes[1]?.results?.[0]?.version;
 await env.DB.prepare("INSERT INTO mesh_gateway_dm_actions(id,gateway_id,node_num,enabled,interval_minutes,config_version,actor_email) VALUES (?,'heltec-moab',?,?,?,?,?)")
   .bind(crypto.randomUUID(),node,v.enabled?1:0,minutes,version,actor.email||'owner').run();
 return json({ok:true,version,unchanged:false});
}
if(path==='/api/mesh/remote'&&method==='GET'){
 if(actor.role!=='admin')return fail('Forbidden',403);
 const [g,h,stations,dm]=await Promise.all([
  env.DB.prepare("SELECT gateway_id,version,ota_enabled,ota_version,ota_url,ota_sha256,updated_at FROM mesh_gateway_config WHERE gateway_id='heltec-moab'").first(),
  env.DB.prepare("SELECT received_at,firmware,note FROM mesh_gateway_health WHERE gateway_id='heltec-moab' ORDER BY id DESC LIMIT 1").first(),
  env.DB.prepare('SELECT node_num,node_id,long_name,report_interval_minutes,enabled FROM mesh_stations ORDER BY long_name').all(),
  env.DB.prepare('SELECT node_num,interval_minutes,enabled FROM mesh_gateway_dm_overrides ORDER BY node_num').all()
 ]);
 return json({gateway:g,health:h,stations:stations.results,auto_dm:dm.results});
}
if(path==='/api/mesh/remote'&&method==='POST'){
 if(actor.role!=='admin')return fail('Forbidden',403);
 const v=await body(request);
 const gate=await env.DB.prepare("SELECT version FROM mesh_gateway_config WHERE gateway_id='heltec-moab'").first();
 if(!gate)return fail('Gateway config unavailable',503);
 const increment=()=>env.DB.prepare("UPDATE mesh_gateway_config SET version=version+1,updated_at=CURRENT_TIMESTAMP WHERE gateway_id='heltec-moab'");
 if(v.action==='add_node'){
   const id=String(v.node_id||'').trim().toLowerCase(),name=clean(v.long_name,80),minutes=Number(v.report_interval_minutes);
   if(!/^![0-9a-f]{8}$/.test(id)||!name||![15,30,60,180].includes(minutes))return fail('Valid node ID, station name, and interval required',400);
   const node=Number.parseInt(id.slice(1),16),count=await env.DB.prepare('SELECT count(*) AS n FROM mesh_stations WHERE enabled=1').first();
   if(count.n>=24)return fail('Maximum 24 cloud stations',409);
   if(await env.DB.prepare('SELECT node_num FROM mesh_stations WHERE node_num=? OR node_id=?').bind(node,id).first())return fail('Station already exists',409);
   await env.DB.batch([env.DB.prepare('INSERT INTO mesh_stations(node_num,node_id,long_name,sensor_model,sensor_type,report_interval_minutes,enabled) VALUES(?,?,?,?,?,?,1)').bind(node,id,name,'DYP-A08',6,minutes),increment()]);
 }else if(v.action==='set_dm'){
   const node=Number(v.node_num),minutes=Number(v.interval_minutes);
   if(!Number.isInteger(node)||node<1||node>4294967295||typeof v.enabled!=='boolean'||![15,30,45,60,360,720,1440].includes(minutes))return fail('Invalid DM station or interval',400);
   const count=await env.DB.prepare('SELECT count(*) AS n FROM mesh_gateway_dm_overrides').first();
   if(count.n>=16&&!await env.DB.prepare('SELECT node_num FROM mesh_gateway_dm_overrides WHERE node_num=?').bind(node).first())return fail('Maximum 16 DM overrides',409);
   await env.DB.batch([env.DB.prepare('INSERT INTO mesh_gateway_dm_overrides(node_num,enabled,interval_minutes,updated_at) VALUES(?,?,?,CURRENT_TIMESTAMP) ON CONFLICT(node_num) DO UPDATE SET enabled=excluded.enabled,interval_minutes=excluded.interval_minutes,updated_at=CURRENT_TIMESTAMP').bind(node,v.enabled?1:0,minutes),increment()]);
 }else if(v.action==='set_firmware'){
   const enabled=v.ota_enabled===true,version=clean(v.ota_version,63);
   const urlValue=String(v.ota_url||'').trim(),sha=String(v.ota_sha256||'').trim().toLowerCase();
   if(urlValue.length>1024)return fail('Firmware URL too long',400);
   if(enabled){
     if(!version||!/^[0-9a-f]{64}$/.test(sha)||!/^https:\/\/(raw\.githubusercontent\.com|github\.com)\/canyoncountryadventure\/firmware\//.test(urlValue))return fail('Approved GitHub URL, version, and SHA-256 required',400);
     const h=await env.DB.prepare("SELECT received_at,note FROM mesh_gateway_health WHERE gateway_id='heltec-moab' ORDER BY id DESC LIMIT 1").first();
     const age=h?Date.now()-Date.parse(String(h.received_at).replace(' ','T')+'Z'):Infinity;
     if(age>1800000||!h?.note?.includes('loader_ready=1'))return fail('Matching CCA recovery loader has not checked in',409);
   }
   await env.DB.prepare("UPDATE mesh_gateway_config SET ota_enabled=?,ota_version=?,ota_url=?,ota_sha256=?,version=version+1,updated_at=CURRENT_TIMESTAMP WHERE gateway_id='heltec-moab'").bind(enabled?1:0,version,urlValue,sha).run();
 }else return fail('Unknown remote action',400);
 const updated=await env.DB.prepare("SELECT version FROM mesh_gateway_config WHERE gateway_id='heltec-moab'").first();
 return json({ok:true,version:updated.version});
}
if(path==='/api/mesh'&&method==='GET'){
 if(actor.role!=='admin')return fail('Forbidden',403);
 const n=Number(url.searchParams.get('hours'));const hours=[24,72,168,720].includes(n)?n:168;
 const [s,w,b,h]=await Promise.all([
  env.DB.prepare('SELECT node_num,node_id,long_name,sensor_model,report_interval_minutes,enabled,last_received_at FROM mesh_stations WHERE enabled=1 ORDER BY long_name').all(),
  env.DB.prepare("SELECT node_num,received_at,distance_mm,stage_mm,stage_calibrated FROM mesh_observations WHERE received_at>=datetime('now',?) ORDER BY received_at DESC LIMIT 2000").bind('-'+hours+' hours').all(),
  env.DB.prepare("SELECT node_num,received_at,battery_voltage,battery_percent FROM mesh_device_telemetry WHERE received_at>=datetime('now',?) ORDER BY received_at DESC LIMIT 2000").bind('-'+hours+' hours').all(),
  env.DB.prepare('SELECT gateway_id,received_at,firmware,config_version FROM mesh_gateway_health ORDER BY received_at DESC LIMIT 1').first()
 ]);
 return json({stations:s.results,observations:w.results,batteries:b.results,gateway:h});
}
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
        env.DB.prepare('SELECT id,client_id,site_id,name,report_interval_minutes,offline_after_minutes,commissioned,last_seen_at,last_status,profile_json,(SELECT measurements_json FROM readings WHERE station_id=stations.id ORDER BY observed_at DESC,received_at DESC LIMIT 1) AS latest_measurements,(SELECT level FROM readings WHERE station_id=stations.id ORDER BY received_at DESC LIMIT 1) AS latest_level,(SELECT battery FROM readings WHERE station_id=stations.id ORDER BY received_at DESC LIMIT 1) AS latest_battery FROM stations ORDER BY name').all(),
        env.DB.prepare("SELECT id,client_id,station_id,kind,status,opened_at,closed_at,sent_at FROM alerts WHERE status='open' ORDER BY opened_at DESC LIMIT 100").all()
      ]);
    } else {
      const q = scope.map(() => '?').join(',');
      [clients, sites, stations, alerts] = await Promise.all([
        env.DB.prepare(`SELECT id,name,alert_email FROM clients WHERE id IN (${q}) ORDER BY name`).bind(...scope).all(),
        env.DB.prepare(`SELECT id,client_id,name,description FROM sites WHERE client_id IN (${q}) ORDER BY name`).bind(...scope).all(),
        env.DB.prepare(`SELECT id,client_id,site_id,name,report_interval_minutes,offline_after_minutes,commissioned,last_seen_at,last_status,profile_json,(SELECT measurements_json FROM readings WHERE station_id=stations.id ORDER BY observed_at DESC,received_at DESC LIMIT 1) AS latest_measurements,(SELECT level FROM readings WHERE station_id=stations.id ORDER BY received_at DESC LIMIT 1) AS latest_level,(SELECT battery FROM readings WHERE station_id=stations.id ORDER BY received_at DESC LIMIT 1) AS latest_battery FROM stations WHERE client_id IN (${q}) ORDER BY name`).bind(...scope).all(),
        env.DB.prepare(`SELECT id,client_id,station_id,kind,status,opened_at,closed_at,sent_at FROM alerts WHERE client_id IN (${q}) AND status='open' ORDER BY opened_at DESC LIMIT 100`).bind(...scope).all()
      ]);
    }
    const stationRows=stations.results||[];
    const linked=scope===null?await env.DB.prepare(MESH_LINK_SUMMARY).all():await env.DB.prepare(MESH_LINK_SUMMARY+" WHERE st.client_id IN ("+scope.map(()=>'?').join(',')+")").bind(...scope).all();
    const byStation=new Map();for(const row of linked.results||[]){if(!byStation.has(row.station_id))byStation.set(row.station_id,[]);byStation.get(row.station_id).push(row)}
    const mesh_inventory=actor.role==='admin'?(await env.DB.prepare("SELECT m.node_num,m.node_id,m.long_name,m.enabled,l.station_id,st.name AS station_name FROM mesh_stations m LEFT JOIN station_mesh_links l ON l.node_num=m.node_num LEFT JOIN stations st ON st.id=l.station_id ORDER BY m.long_name").all()).results:[];
    const extSql='SELECT e.station_id,e.source_key FROM station_external_sources e JOIN stations st ON st.id=e.station_id';
    const ext=scope===null?await env.DB.prepare(extSql).all():await env.DB.prepare(extSql+' WHERE st.client_id IN ('+scope.map(()=>'?').join(',')+')').bind(...scope).all();
    const extByStation=new Map();for(const row of ext.results||[]){const g=UTAH_GAUGES[row.source_key];if(!g)continue;if(!extByStation.has(row.station_id))extByStation.set(row.station_id,[]);extByStation.get(row.station_id).push({key:row.source_key,name:g.name,source_url:STATE_GAUGE_PORTAL,lat:g.lat,lon:g.lon})}
    return json({ clients: clients.results, sites: sites.results, stations:stationRows.map(st=>({...st,mesh_links:byStation.get(st.id)||[],external_sources:extByStation.get(st.id)||[]})), alerts: alerts.results,mesh_inventory });
  }
  if(((path==='/api/client-external'||path==='/api/client-state-history')&&method==='GET')||(path==='/api/client-state-sync'&&method==='POST')){
    const stationId=url.searchParams.get('station'),key=url.searchParams.get('source');
    const st=await env.DB.prepare('SELECT client_id FROM stations WHERE id=?').bind(stationId).first();
    if(!st||!mayAccess(actor,st.client_id))return fail('Not found',404);
    const e=await env.DB.prepare('SELECT source_key FROM station_external_sources WHERE station_id=? AND source_key=?').bind(stationId,key).first();
    if(!e||!UTAH_GAUGES[key])return fail('Not found',404);
    if(path==='/api/client-state-sync'){const result=await syncStateGauge(env.DB,key);return json(result);}
    if(path==='/api/client-state-history'){const h=url.searchParams.get('hours')??'0';if(!['0','6','12','24','48','72','168','336','720'].includes(h))return fail('Invalid history range',400);return json({source:key,...await readStoredState(key,Number(h),env.DB)});}
    return json({source:key,...await readUtahGauge(key)});
  }
  if(path==='/api/client-mesh'&&method==='GET'){
    const stationId=url.searchParams.get('station'),hours=Number(url.searchParams.get('hours')||24);
    if(![6,12,24,48,72,168,336,720].includes(hours))return fail('Choose a supported period from 6 hours through 30 days');
    const st=await env.DB.prepare('SELECT client_id FROM stations WHERE id=?').bind(stationId).first();
    if(!st||!mayAccess(actor,st.client_id))return fail('Not found',404);
    const links=await env.DB.prepare('SELECT m.node_num,m.node_id,m.long_name FROM station_mesh_links l JOIN mesh_stations m ON m.node_num=l.node_num WHERE l.station_id=? ORDER BY m.long_name').bind(stationId).all();
    const latestLinks=await env.DB.prepare(MESH_LINK_SUMMARY+' WHERE l.station_id=?').bind(stationId).all();
    const instruments=await Promise.all((links.results||[]).map(async m=>{
      const [w,b]=await Promise.all([
        env.DB.prepare("SELECT received_at,distance_valid,distance_mm,stage_calibrated,stage_mm FROM mesh_observations WHERE node_num=? AND received_at>=datetime('now',?) ORDER BY received_at DESC,id DESC LIMIT 12001").bind(m.node_num,'-'+hours+' hours').all(),
        env.DB.prepare("SELECT received_at,battery_percent,battery_voltage FROM mesh_device_telemetry WHERE node_num=? AND received_at>=datetime('now',?) ORDER BY received_at DESC,id DESC LIMIT 12001").bind(m.node_num,'-'+hours+' hours').all()
      ]);
      return {...m,latest:(latestLinks.results||[]).find(x=>Number(x.node_num)===Number(m.node_num))||null,observations:w.results.slice(0,12000).reverse(),batteries:b.results.slice(0,12000).reverse(),truncated:w.results.length>12000||b.results.length>12000};
    }));
    return json({instruments,hours});
  }
  if (path === '/api/readings' && method === 'GET') {
    const stationId = url.searchParams.get('station');
    const hours = Number(url.searchParams.get('hours') || 24);
    if (![6,12,24,48,72,168,336,720].includes(hours)) return fail('Choose a supported period from 6 hours through 30 days');
    const station = await env.DB.prepare('SELECT client_id FROM stations WHERE id=?').bind(stationId).first();
    if (!station || !mayAccess(actor, station.client_id)) return fail('Not found', 404);
    const cutoff = new Date(Date.now() - hours * 3_600_000).toISOString();
    const rows = await env.DB.prepare('SELECT received_at,observed_at,alarm,level,battery,note,pump_telemetry,measurements_json FROM readings WHERE station_id=? AND client_id=? AND received_at>=? ORDER BY received_at DESC LIMIT 12001').bind(stationId, station.client_id, cutoff).all();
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
    const existingSite=v.site_id?await env.DB.prepare('SELECT id,client_id FROM sites WHERE id=?').bind(v.site_id).first():null;
    const clientId=existingSite?.client_id||v.client_id;
    if(!name||!clientId||!await env.DB.prepare('SELECT id FROM clients WHERE id=?').bind(clientId).first())return fail('Client and station name required');
    if(v.site_id&&!existingSite)return fail('Site not found');
    const interval = Number(v.report_interval_minutes || 5), offline = Number(v.offline_after_minutes || 15);
    if (!Number.isInteger(interval) || interval < 1 || interval > 1440 || !Number.isInteger(offline) || offline < 2 || offline > 10080 || offline < interval * 2) return fail('Offline threshold must be at least twice the report interval; report interval 1–1440 minutes, offline threshold 2–10080 minutes');
    let profile=null;try{if(v.profile!=null)profile=JSON.stringify(stationProfile(v.profile))}catch(e){return fail(e.message)}
    const key = id(), token = newToken();
    let sealed; try { sealed = await sealToken(token, key, env); } catch { return fail('Token vault is not configured', 503); }
    let nodes;try{nodes=await validateMeshNodes(env,v.mesh_nodes,key)}catch(e){return fail(e.message,409)}
    const siteId=existingSite?.id||id();
    const ops=[];
    if(!existingSite)ops.push(env.DB.prepare('INSERT INTO sites(id,client_id,name,description) VALUES(?,?,?,?)').bind(siteId,clientId,name,'Internal station location'));
    ops.push(env.DB.prepare('INSERT INTO stations(id,client_id,site_id,name,token_hash,token_ciphertext,report_interval_minutes,offline_after_minutes,profile_json) VALUES(?,?,?,?,?,?,?,?,?)').bind(key,clientId,siteId,name,await hash(token),sealed,interval,offline,profile));
    for(const n of nodes||[])ops.push(env.DB.prepare('INSERT INTO station_mesh_links(station_id,node_num) VALUES(?,?)').bind(key,n));
    await env.DB.batch(ops);
    return json({ id: key, token, warning: 'The token can be revealed later by the CCES administrator.' }, 201);
  }
  const profileRoute=path.match(/^\/api\/stations\/([a-f0-9-]{36})\/profile$/);
  if(profileRoute&&method==='PATCH'){
    const st=await env.DB.prepare('SELECT id,profile_json,commissioned,last_status FROM stations WHERE id=?').bind(profileRoute[1]).first();
    if(!st)return fail('Station not found',404);
    let p,nodes;try{const v=await body(request);p=stationProfile(v.profile);nodes=await validateMeshNodes(env,v.mesh_nodes,st.id)}catch(e){return fail(e.message)}
    const old=storedProfile(st.profile_json);
    if(st.profile_json&&!old)return fail('Existing profile invalid',409);
    const history=await env.DB.prepare('SELECT 1 AS present FROM readings WHERE station_id=? LIMIT 1').bind(st.id).first();
    if(st.commissioned||history){
      if((!old||old.alarm_enabled)&&!p.alarm_enabled)return fail('Existing alarm monitoring cannot be disabled on a station with telemetry',409);
      if((!old||old.pump_enabled)&&!p.pump_enabled)return fail('Existing pump diagnostics cannot be disabled on a station with telemetry',409);
      for(const c of old?.channels||[]){const next=p.channels.find(x=>x.key===c.key);if(!next||next.kind!==c.kind||next.unit!==c.unit)return fail('Historical channel '+c.key+' must retain its key, type and units',409)}
    }
    const ops=[env.DB.prepare('UPDATE stations SET profile_json=? WHERE id=?').bind(JSON.stringify(p),st.id)];
    if(nodes!==null){ops.push(env.DB.prepare('DELETE FROM station_mesh_links WHERE station_id=?').bind(st.id));for(const n of nodes)ops.push(env.DB.prepare('INSERT INTO station_mesh_links(station_id,node_num) VALUES(?,?)').bind(st.id,n))}
    await env.DB.batch(ops);
    return json({ok:true,profile:p});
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
    if(env.MODE==='dashboard'){const result=await syncStateGauge(env.DB,'cvic');if(!result.ok)throw Error('State gauge sync '+result.status);return;}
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
