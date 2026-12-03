// Generado desde panel_monitoreo_rio.html
const char INDEX_HTML[] PROGMEM = R"=====(<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<title>Monitoreo fluvial · ITZ</title>
<!--
  PANEL WEB DEL ESP32 #2. Archivo único, sin CDN ni fuentes externas.
  API del ESP32 (192.168.4.1):  GET /api/data -> {"nivel":8.2,"velocidad":1.4,"estado":"NORMAL","ok":true,"edad":350}
                                POST /api/config -> {"H":38,"box":15,"warn":10,"bad":13,"fast":5}
  Fuera del ESP32 (archivo abierto en la compu) funciona en MODO DEMOSTRACIÓN.
  Clima: usa Open-Meteo (gratis, sin clave) SOLO si el celular tiene Internet (datos móviles). Si no, muestra el último pronóstico guardado.
-->
<style>
:root{--bg:#eef2fb;--card:#fff;--txt:#0f1b3d;--mut:#5b6785;--line:#dfe5f3;--blue:#2563eb;--teal:#0d9488;--vio:#7c3aed;--ora:#f97316;--ok:#16a34a;--warn:#f59e0b;--bad:#dc2626;--off:#64748b;--sh:0 2px 4px rgba(15,27,61,.05),0 10px 24px rgba(15,27,61,.07);color-scheme:light}
@media (prefers-color-scheme:dark){:root:not([data-theme="light"]){--bg:#0a1124;--card:#121b33;--txt:#e8edf8;--mut:#98a6c3;--line:#24304f;--ok:#34d27b;--warn:#fbbf24;--bad:#ff6b6b;--blue:#60a5fa;--teal:#2dd4bf;--vio:#a78bfa;--ora:#fb923c;--sh:0 2px 4px rgba(0,0,0,.4);color-scheme:dark}}
:root[data-theme="dark"]{--bg:#0a1124;--card:#121b33;--txt:#e8edf8;--mut:#98a6c3;--line:#24304f;--ok:#34d27b;--warn:#fbbf24;--bad:#ff6b6b;--blue:#60a5fa;--teal:#2dd4bf;--vio:#a78bfa;--ora:#fb923c;--sh:0 2px 4px rgba(0,0,0,.4);color-scheme:dark}
*{box-sizing:border-box}html,body{margin:0}
body{background:var(--bg);color:var(--txt);font:15px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,Arial,sans-serif;padding-bottom:env(safe-area-inset-bottom,0px)}
.top{background:linear-gradient(120deg,#1e3a8a,#2563eb 55%,#06b6d4);color:#fff;padding:calc(14px + env(safe-area-inset-top,0px)) 16px 54px}
.wrap{max-width:1100px;margin:0 auto}
.in{padding:0 16px}
header{display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap}
.brand{display:flex;align-items:center;gap:12px}
.logo{width:46px;height:46px;border-radius:14px;background:rgba(255,255,255,.18);display:grid;place-items:center;border:1px solid rgba(255,255,255,.3)}
h1{font-size:20px;margin:0}.sub{font-size:12.5px;opacity:.85}
.pills{display:flex;gap:8px;flex-wrap:wrap}
.pill{display:inline-flex;align-items:center;gap:7px;padding:6px 12px;border-radius:999px;background:rgba(255,255,255,.16);border:1px solid rgba(255,255,255,.3);font-size:12.5px;font-weight:600}
.dot{width:9px;height:9px;border-radius:50%;background:#cbd5e1}.pill.ok .dot{background:#4ade80;box-shadow:0 0 0 4px rgba(74,222,128,.3)}.pill.bad .dot{background:#f87171}
nav{display:flex;gap:4px;background:var(--card);border-radius:14px;padding:5px;margin:-30px 0 16px;box-shadow:var(--sh);overflow-x:auto}
nav button{flex:1;white-space:nowrap;border:0;background:none;color:var(--mut);font:600 14px inherit;font-family:inherit;padding:10px 14px;border-radius:10px;cursor:pointer}
nav button[aria-selected="true"]{background:linear-gradient(120deg,var(--blue),var(--teal));color:#fff}
.view{display:none}.view.on{display:block}
.grid{display:grid;gap:14px}
.card{background:var(--card);border:1px solid var(--line);border-radius:18px;padding:16px;box-shadow:var(--sh);position:relative;overflow:hidden}
.card h2{font-size:12px;text-transform:uppercase;letter-spacing:.9px;color:var(--mut);margin:0 0 10px;font-weight:700}
#bn{display:none;margin-bottom:14px;padding:14px 16px;border-radius:14px;color:#fff;font-weight:700;align-items:center;gap:10px}
#bn.on{display:flex}#bn.PELIGRO{background:linear-gradient(120deg,#b91c1c,#ef4444);animation:bl 1s infinite}#bn.PRECAUCION{background:linear-gradient(120deg,#d97706,#f59e0b)}
@keyframes bl{50%{opacity:.7}}
.main{grid-template-columns:1.5fr 1fr}
.hero{--st:var(--ok);background:linear-gradient(135deg,color-mix(in srgb,var(--st) 20%,var(--card)),var(--card) 75%);border-color:color-mix(in srgb,var(--st) 50%,var(--line));display:grid;grid-template-columns:1fr 120px;gap:14px;align-items:center}
.hero[data-s="PRECAUCION"]{--st:var(--warn)}.hero[data-s="PELIGRO"]{--st:var(--bad)}.hero[data-s="FALLO"]{--st:var(--off)}
.badge{display:inline-block;background:var(--st);color:#fff;font-weight:800;letter-spacing:1px;padding:5px 13px;border-radius:999px;font-size:13px}
.big{font-size:60px;font-weight:800;line-height:1;margin:12px 0 4px;font-variant-numeric:tabular-nums}.big small{font-size:22px;color:var(--mut);font-weight:600}
.msg{color:var(--mut);margin:6px 0 0}
.tank{position:relative;height:210px;border-radius:14px;border:3px solid var(--line);background:color-mix(in srgb,var(--blue) 7%,var(--card));overflow:hidden}
.water{position:absolute;left:0;right:0;bottom:0;height:0;background:linear-gradient(var(--st),color-mix(in srgb,var(--st) 55%,#0b3b8c));transition:height 1s,background 1s;opacity:.9}
.water:before{content:"";position:absolute;top:-8px;left:0;width:calc(100% + 20px);height:9px;background:radial-gradient(circle at 10px 10px,transparent 6px,var(--st) 7px) repeat-x;background-size:20px 9px;animation:wv 2.4s linear infinite}
@keyframes wv{to{transform:translateX(-20px)}}
.ln{position:absolute;left:0;right:0;border-top:2px dashed;font-style:normal}.ln:after{content:attr(data-v);position:absolute;right:3px;top:-16px;font-size:10px;font-weight:700}
.ln.w{border-color:var(--warn);color:var(--warn)}.ln.b{border-color:var(--bad);color:var(--bad)}
.kp{grid-template-columns:repeat(2,1fr)}
.kpi{padding-left:20px}.kpi:before{content:"";position:absolute;left:0;top:0;bottom:0;width:6px;background:var(--c)}
.kpi .l{font-size:12px;color:var(--mut);font-weight:600}.kpi .v{font-size:25px;font-weight:800;margin-top:2px;font-variant-numeric:tabular-nums}.kpi .v small{font-size:13px;color:var(--mut)}
.wx{grid-template-columns:repeat(3,1fr);margin-top:14px}
.wc{color:#fff;border:0}.wc h2{color:rgba(255,255,255,.85)}.wc .big{font-size:44px;margin:4px 0}.wc .sub{opacity:.9}
.w1{background:linear-gradient(135deg,#f97316,#ec4899)}.w2{background:linear-gradient(135deg,#2563eb,#06b6d4)}.w3{background:linear-gradient(135deg,var(--rc,#16a34a),color-mix(in srgb,var(--rc,#16a34a) 55%,#0f1b3d))}
.bars{display:flex;align-items:flex-end;gap:3px;height:42px;margin-top:8px}.bars i{flex:1;background:rgba(255,255,255,.85);border-radius:3px 3px 0 0;min-height:3px}
.gz{width:100%;max-width:190px;display:block;margin:0 auto}
.two{grid-template-columns:1fr 1fr;margin-top:14px}
svg.ch{width:100%;height:auto;display:block}.ax{fill:var(--mut);font-size:10.5px}
.lg{display:flex;gap:14px;font-size:12px;color:var(--mut);margin-top:6px;flex-wrap:wrap}.lg i{display:inline-block;width:14px;border-top:2px dashed;vertical-align:middle;margin-right:5px}
table{width:100%;border-collapse:collapse;font-size:14px}th,td{text-align:left;padding:10px 8px;border-bottom:1px solid var(--line)}th{font-size:12px;color:var(--mut);text-transform:uppercase}
.tag{padding:3px 10px;border-radius:999px;color:#fff;font-size:12px;font-weight:700}
.tools{display:flex;gap:8px;margin-bottom:12px;flex-wrap:wrap;align-items:center}
.btn{border:1px solid var(--line);background:var(--card);color:var(--txt);font:600 13.5px inherit;font-family:inherit;padding:9px 15px;border-radius:10px;cursor:pointer}.btn.pri{background:linear-gradient(120deg,var(--blue),var(--teal));border:0;color:#fff}
.form{grid-template-columns:repeat(2,1fr)}.form h3{grid-column:1/-1;margin:8px 0 0;font-size:14px;color:var(--blue)}
label{display:block;font-size:13px;font-weight:600}label span{display:block;color:var(--mut);font-weight:400;font-size:12px;margin:2px 0 6px}
input,select{width:100%;padding:10px 12px;border:1px solid var(--line);border-radius:10px;background:var(--bg);color:var(--txt);font:inherit}input[type=checkbox]{width:auto}
.note{font-size:12.5px;color:var(--mut);margin-top:14px;padding:10px 12px;border-left:3px solid var(--warn);background:color-mix(in srgb,var(--warn) 9%,transparent);border-radius:0 8px 8px 0}
.st{display:flex;gap:10px;align-items:flex-start;margin:8px 0}.st b{padding:3px 10px;border-radius:999px;color:#fff;font-size:12px;white-space:nowrap}
.team{display:grid;grid-template-columns:repeat(3,1fr);gap:10px}.team div{padding:12px;border-radius:12px;background:color-mix(in srgb,var(--blue) 8%,var(--card));font-size:13px}
.empty{color:var(--mut);padding:16px 0;text-align:center}footer{text-align:center;color:var(--mut);font-size:12px;margin:22px 0 10px}
@media (max-width:780px){.main,.two,.form,.wx,.team{grid-template-columns:1fr}.big{font-size:48px}}
</style>
</head>
<body>
<div class="top"><div class="wrap"><header>
  <div class="brand"><div class="logo"><svg width="26" height="26" viewBox="0 0 24 24" fill="none" stroke="#fff" stroke-width="2" stroke-linecap="round"><path d="M2 8c3-3 5-3 8 0s5 3 8 0 3-2 4-1M2 14c3-3 5-3 8 0s5 3 8 0 3-2 4-1M2 20c3-3 5-3 8 0s5 3 8 0 3-2 4-1"/></svg></div>
  <div><h1>Monitoreo del nivel del río</h1><div class="sub" id="rioN">Instituto Tecnológico de Zacatepec</div></div></div>
  <div class="pills"><span class="pill" id="link"><span class="dot"></span><span id="linkT">Sin datos</span></span><span class="pill" id="demoP" hidden>🧪 Modo demostración</span><span class="pill" id="clk">--:--:--</span></div>
</header></div></div>
<div class="wrap in">
<nav role="tablist"><button data-v="panel" aria-selected="true">📊 Panel</button><button data-v="historial" aria-selected="false">🕒 Historial</button><button data-v="ajustes" aria-selected="false">⚙️ Ajustes</button><button data-v="proyecto" aria-selected="false">ℹ️ Proyecto</button></nav>
<div id="bn"></div>

<section class="view on" id="v-panel">
 <div class="grid main">
  <div class="card hero" id="hero" data-s="NORMAL">
   <div><span class="badge" id="estado">NORMAL</span><div class="big"><span id="nivel">–</span> <small>cm</small></div><div class="sub" style="color:var(--mut)" id="borde">Nivel del agua</div><p class="msg" id="msg">Esperando datos del sensor…</p></div>
   <div class="tank"><div class="water" id="wt"></div><i class="ln w" id="lw"></i><i class="ln b" id="lb"></i></div>
  </div>
  <div class="grid kp">
   <div class="card kpi" style="--c:var(--vio)"><div class="l">📈 Velocidad de subida</div><div class="v"><span id="vel">–</span> <small>cm/min</small></div></div>
   <div class="card kpi" style="--c:var(--teal)"><div class="l">📏 Distancia del sensor</div><div class="v"><span id="dist">–</span> <small>cm</small></div></div>
   <div class="card kpi" style="--c:var(--ora)"><div class="l">⏱️ Última actualización</div><div class="v" id="upd" style="font-size:19px">–</div></div>
   <div class="card kpi" style="--c:var(--ok)"><div class="l">📡 Sensor SR04M-2</div><div class="v" id="sens" style="font-size:19px">–</div></div>
  </div>
 </div>
 <div class="grid wx">
  <div class="card wc w1"><h2>🌡️ Temperatura</h2><div class="big"><span id="tmp">–</span><small style="color:#fff">°C</small></div><div id="wdesc" style="font-weight:700">Sin pronóstico</div><div class="sub" id="whum"></div></div>
  <div class="card wc w2"><h2>🌧️ Probabilidad de lluvia</h2><div class="big"><span id="rp">–</span><small style="color:#fff">%</small></div><div class="sub">Máximo en las próximas 6 h</div><div class="bars" id="bars"></div></div>
  <div class="card wc w3" id="rc"><h2>🌊 Riesgo de crecida</h2><svg class="gz" viewBox="0 0 200 115"><path d="M20 100A80 80 0 0 1 180 100" pathLength="100" fill="none" stroke="rgba(255,255,255,.3)" stroke-width="16" stroke-linecap="round"/><path id="gp" d="M20 100A80 80 0 0 1 180 100" pathLength="100" fill="none" stroke="#fff" stroke-width="16" stroke-linecap="round" stroke-dasharray="0 100" style="transition:stroke-dasharray 1s"/><text id="gt" x="100" y="88" text-anchor="middle" font-size="34" font-weight="800" fill="#fff">–</text><text id="gl" x="100" y="108" text-anchor="middle" font-size="12" font-weight="700" fill="#fff">Calculando…</text></svg><div class="sub" id="wsrc" style="text-align:center"></div></div>
 </div>
 <div class="grid two">
  <div class="card"><h2>Nivel del agua</h2><svg class="ch" id="c1" viewBox="0 0 600 220"></svg><div class="lg"><span><i style="color:var(--warn)"></i>Precaución</span><span><i style="color:var(--bad)"></i>Peligro</span></div></div>
  <div class="card"><h2>Velocidad de subida</h2><svg class="ch" id="c2" viewBox="0 0 600 220"></svg><div class="lg"><span><i style="color:var(--bad)"></i>Umbral de subida rápida</span></div></div>
 </div>
 <p class="sub" style="margin:12px 4px 0">El riesgo de crecida es una estimación del prototipo: combina lluvia pronosticada, nivel actual y velocidad de subida. No es un pronóstico oficial.</p>
</section>

<section class="view" id="v-historial"><div class="card"><h2>Historial de alertas</h2>
 <div class="tools"><button class="btn pri" id="csv">⬇️ Descargar CSV</button><button class="btn" id="clr">Borrar historial</button><span class="sub" id="stat"></span></div>
 <div style="overflow-x:auto"><table><thead><tr><th>Hora</th><th>Estado</th><th>Nivel</th><th>Velocidad</th></tr></thead><tbody id="tb"></tbody></table></div><div class="empty" id="emp">Aún no hay cambios de estado registrados.</div></div></section>

<section class="view" id="v-ajustes"><div class="card"><h2>Ajustes</h2>
 <div class="grid form">
  <h3>📍 Ubicación y clima</h3>
  <label>Río monitoreado<span>Define la ubicación del pronóstico.</span><select id="f-rio"><option value="tembembe">Río Tembembe · Puente de Ixtla</option><option value="dulce">Río Dulce · Tlaltizapán</option><option value="maqueta">Maqueta · Zacatepec</option></select></label>
  <label>Ventana de las gráficas<span>Tiempo mostrado.</span><select id="f-win"><option value="2">2 minutos</option><option value="5">5 minutos</option><option value="10">10 minutos</option></select></label>
  <h3>📐 Calibración y umbrales</h3>
  <label>Altura del sensor al fondo (H)<span>cm, de la cara del sensor al fondo.</span><input id="f-H" type="number" step="0.1"></label>
  <label>Alto interior de la caja<span>Borde del río (cm).</span><input id="f-box" type="number" step="0.1"></label>
  <label>Nivel de precaución<span>Amarillo (cm).</span><input id="f-warn" type="number" step="0.1"></label>
  <label>Nivel de peligro<span>Rojo y buzzer (cm).</span><input id="f-bad" type="number" step="0.1"></label>
  <label>Subida rápida<span>cm/min que generan alerta preventiva.</span><input id="f-fast" type="number" step="0.1"></label>
  <h3>🎛️ Preferencias</h3>
  <label>Tema<span>Aspecto de la página.</span><select id="f-theme"><option value="auto">Automático</option><option value="light">Claro</option><option value="dark">Oscuro</option></select></label>
  <label><input type="checkbox" id="f-snd"> Sonido de alarma en el celular<span>Suena al pasar a PELIGRO (toca esta casilla para activarlo).</span></label>
 </div>
 <div class="tools" style="margin-top:16px"><button class="btn pri" id="save">Guardar</button><button class="btn" id="rst">Restablecer</button><span class="sub" id="saved"></span></div>
 <div class="note">Los valores son de prueba para la maqueta. Un sistema real requiere calibración en el río, umbrales validados y pruebas en campo.</div></div></section>

<section class="view" id="v-proyecto"><div class="grid">
 <div class="card"><h2>Sobre el proyecto</h2><p style="margin:0">Prototipo a escala de un sistema de alerta de crecidas pensado para nuestras comunidades, en especial para quienes cruzan por zonas cercanas a los ríos <b>Tembembe</b> (Puente de Ixtla) y <b>Dulce</b> (Tlaltizapán). Un ESP32 mide el nivel con un sensor ultrasónico, calcula qué tan rápido sube y avisa por ESP-NOW al semáforo y a este panel, sin necesidad de Internet.</p></div>
 <div class="card"><h2>Significado de los estados</h2>
  <div class="st"><b style="background:var(--ok)">NORMAL</b><span>Nivel bajo y sin subida rápida. Se puede pasar con normalidad.</span></div>
  <div class="st"><b style="background:var(--warn)">PRECAUCIÓN</b><span>El nivel se acerca al límite o sube rápido. Tomen precauciones y consideren otra ruta.</span></div>
  <div class="st"><b style="background:var(--bad)">PELIGRO</b><span>Riesgo de desbordamiento. Eviten la carretera y busquen caminos alternos.</span></div>
  <div class="st"><b style="background:var(--off)">FALLO</b><span>Sin lectura válida o sin enlace con el medidor. No se asume que el nivel sea normal.</span></div></div>
 <div class="card"><h2>Equipo</h2><div class="team"><div><b>Benitez Garcia Alexia</b><br>24090837</div><div><b>Jaimes Escobar Diego</b><br>24090897</div><div><b>Longares Cabrera Juan Cristobal</b><br>24090902</div></div><p class="sub" style="margin:12px 0 0">Docente: Pérez Estudillo José Luis · Arquitectura de Computadoras · Tecnológico Nacional de México, campus Zacatepec.</p></div>
</div></section>
<footer>Prototipo académico · ESP32 + ESP-NOW · Zacatepec, Morelos</footer>
</div>

<script>
const $=id=>document.getElementById(id);
const DEF={H:38,box:15,warn:10,bad:13,fast:5,rio:'tembembe',win:2,theme:'auto',snd:false};
const LOC={maqueta:{n:'Maqueta · Zacatepec',la:18.6558,lo:-99.1819},tembembe:{n:'Río Tembembe · Puente de Ixtla',la:18.6167,lo:-99.3167},dulce:{n:'Río Dulce · Tlaltizapán',la:18.6869,lo:-99.1272}};
const ST={NORMAL:{c:'var(--ok)',t:'NORMAL',m:'Nivel normal. El sistema sigue midiendo.'},PRECAUCION:{c:'var(--warn)',t:'PRECAUCIÓN',m:'El nivel o la velocidad de subida requieren atención.'},PELIGRO:{c:'var(--bad)',t:'PELIGRO',m:'Riesgo de desbordamiento. Eviten el paso por la carretera.'},FALLO:{c:'var(--off)',t:'FALLO DEL SENSOR',m:'Lectura no válida o sin enlace. No se asume nivel normal.'}};
function load(k,d){try{const v=localStorage.getItem('rio_'+k);return v?(Array.isArray(d)?JSON.parse(v):Object.assign({},d,JSON.parse(v))):d}catch(e){return d}}
function store(k,v){try{localStorage.setItem('rio_'+k,JSON.stringify(v))}catch(e){}}
let cfg=load('cfg',DEF),hist=[],events=load('ev',[]),lastRx=0,lastSt=null,demo=true,fast=0,tick=0,wx=load('wx',null),cur={n:0,ok:false,s:'NORMAL',v:0},aud=null;
if(!Array.isArray(events))events=[];
const hh=d=>d.toLocaleTimeString('es-MX',{hour12:false});

function applyTheme(){document.documentElement.dataset.theme=cfg.theme==='auto'?'':cfg.theme}
document.querySelectorAll('nav button').forEach(b=>b.onclick=()=>show(b.dataset.v));
function show(v){document.querySelectorAll('nav button').forEach(b=>b.setAttribute('aria-selected',b.dataset.v===v));document.querySelectorAll('.view').forEach(s=>s.classList.toggle('on',s.id==='v-'+v));try{location.hash=v}catch(e){}if(v==='panel')draw()}
const h0=(location.hash||'').slice(1);if(['historial','ajustes','proyecto'].includes(h0))show(h0);

/* datos */
function classify(n,ok,vel){if(!ok)return'FALLO';fast=vel>=cfg.fast?fast+1:0;if(n>=cfg.bad)return'PELIGRO';if(n>=cfg.warn||fast>=3)return'PRECAUCION';return'NORMAL'}
function speed(){const k=hist.length;if(k<3)return 0;const a=hist[Math.max(0,k-6)],b=hist[k-1];const dt=(b.t-a.t)/60000;return dt>0?(b.n-a.n)/dt:0}
function beep(){try{aud=aud||new (window.AudioContext||window.webkitAudioContext)();[0,.35,.7].forEach(t=>{const o=aud.createOscillator(),g=aud.createGain();o.frequency.value=880;g.gain.value=.15;o.connect(g);g.connect(aud.destination);o.start(aud.currentTime+t);o.stop(aud.currentTime+t+.2)})}catch(e){}}
function push(n,ok,est,vel){const now=Date.now();hist.push({t:now,n:ok?n:null,v:0});if(hist.length>300)hist.shift();
  const v=(vel!=null)?vel:speed();hist[hist.length-1].v=v;lastRx=now;const s=est&&ST[est]?est:classify(n,ok,v);
  if(s!==lastSt){if(lastSt!==null){events.unshift({h:hh(new Date()),s,n:ok?n:null,v});events=events.slice(0,50);store('ev',events);renderEv();if(s==='PELIGRO'&&cfg.snd)beep()}lastSt=s}
  cur={n:ok?n:0,ok,s,v};render()}

/* riesgo de crecida (estimación) */
function riesgo(){const w=wx&&Date.now()-wx.t<3*3600e3?wx:null,p=w?Math.max(...w.prob.slice(0,6))/100:0,mm=w?Math.min(1,w.mm.slice(0,3).reduce((a,b)=>a+b,0)/10):0;
  const lv=Math.min(1,cur.n/cfg.bad),sp=Math.min(1,Math.max(0,cur.v)/(cfg.fast*2));let r=100*(.35*p+.2*mm+.3*lv+.15*sp);
  if(cur.s==='PELIGRO')r=Math.max(r,90);else if(cur.s==='PRECAUCION')r=Math.max(r,55);return{r:Math.round(Math.min(100,r)),w}}

function render(){const S=ST[cur.s],ok=cur.ok;$('hero').dataset.s=cur.s;$('estado').textContent=S.t;$('msg').textContent=S.m;
  $('nivel').textContent=ok?cur.n.toFixed(1):'–';$('vel').textContent=ok?cur.v.toFixed(1):'–';$('dist').textContent=ok?Math.max(0,cfg.H-cur.n).toFixed(1):'–';
  $('borde').textContent='Borde de la caja: '+cfg.box+' cm';$('sens').textContent=ok?'Correcto':'Sin lectura';$('sens').style.color=ok?'var(--ok)':'var(--bad)';
  const pc=l=>Math.min(100,Math.max(0,l/cfg.box*100));$('wt').style.height=(ok?pc(cur.n):0)+'%';
  $('lw').style.bottom=pc(cfg.warn)+'%';$('lw').dataset.v=cfg.warn;$('lb').style.bottom=pc(cfg.bad)+'%';$('lb').dataset.v=cfg.bad;
  const b=$('bn');b.className=(cur.s==='PELIGRO'||cur.s==='PRECAUCION')?'on '+cur.s:'';b.textContent=cur.s==='PELIGRO'?'🚨 PELIGRO: no crucen por la carretera. Busquen un camino alterno.':'⚠️ PRECAUCIÓN: el río está subiendo. Tomen precauciones.';
  const k=riesgo(),lab=k.r<25?['Bajo','#16a34a']:k.r<50?['Moderado','#ca8a04']:k.r<75?['Alto','#ea580c']:['Muy alto','#dc2626'];
  $('gp').setAttribute('stroke-dasharray',k.r+' 100');$('gt').textContent=k.r+'%';$('gl').textContent=lab[0];$('rc').style.setProperty('--rc',lab[1]);
  $('wsrc').textContent=k.w?'Lluvia + nivel + velocidad':'Sin pronóstico: solo nivel y velocidad';draw()}
function drawWx(){const w=wx&&Date.now()-wx.t<3*3600e3?wx:null;
  if(!w){$('tmp').textContent='–';$('rp').textContent='–';$('wdesc').textContent='Sin Internet · sin pronóstico';$('whum').textContent='Active los datos móviles del celular';$('bars').textContent='';return}
  const d=wxd(w.code);$('tmp').textContent=Math.round(w.T);$('wdesc').textContent=d[1]+' '+d[0];$('whum').textContent='Humedad '+w.h+'% · Viento '+Math.round(w.w)+' km/h · '+LOC[cfg.rio].n.split(' · ')[1];
  $('rp').textContent=Math.max(...w.prob.slice(0,6));$('bars').innerHTML=w.prob.map((p,i)=>'<i title="+'+i+' h: '+p+'%" style="height:'+Math.max(3,p*.42)+'px"></i>').join('')}
function wxd(c){return c==0?['Despejado','☀️']:c<=2?['Parcialmente nublado','⛅']:c==3?['Nublado','☁️']:c<=48?['Neblina','🌫️']:c<=57?['Llovizna','🌦️']:c<=67?['Lluvia','🌧️']:c<=77?['Nieve','❄️']:c<=82?['Chubascos','🌧️']:c<=86?['Nieve','❄️']:['Tormenta','⛈️']}
async function getWx(){const L=LOC[cfg.rio];
  try{const ctl=new AbortController(),to=setTimeout(()=>ctl.abort(),6000);
    const r=await fetch('https://api.open-meteo.com/v1/forecast?latitude='+L.la+'&longitude='+L.lo+'&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m&hourly=precipitation_probability,precipitation&forecast_days=2&timezone=auto',{signal:ctl.signal});clearTimeout(to);
    const j=await r.json(),i=Math.max(0,j.hourly.time.indexOf(j.current.time.slice(0,13)+':00'));
    wx={t:Date.now(),T:j.current.temperature_2m,h:j.current.relative_humidity_2m,w:j.current.wind_speed_10m,code:j.current.weather_code,prob:j.hourly.precipitation_probability.slice(i,i+12),mm:j.hourly.precipitation.slice(i,i+12)};store('wx',wx)}catch(e){}
  drawWx();render()}

/* gráficas */
function draw(){const n=cfg.win*30,d=hist.slice(-n);
  chart($('c1'),d.map(p=>p.n),{min:0,max:cfg.box,lines:[[cfg.warn,'var(--warn)'],[cfg.bad,'var(--bad)']],c:'var(--blue)',N:n});
  chart($('c2'),d.map(p=>p.n==null?null:p.v),{min:-Math.max(2,cfg.fast/2),max:Math.max(cfg.fast*1.6,4),lines:[[cfg.fast,'var(--bad)']],c:'var(--vio)',N:n})}
function chart(svg,d,o){const W=600,H=220,L=40,R=10,T=10,B=22,iw=W-L-R,ih=H-T-B,N=o.N,X=i=>L+(i/(N-1))*iw,Y=v=>T+ih-((v-o.min)/(o.max-o.min))*ih;let s='';
  for(let k=0;k<=4;k++){const v=o.min+(o.max-o.min)*k/4,y=Y(v);s+='<line x1="'+L+'" x2="'+(W-R)+'" y1="'+y+'" y2="'+y+'" stroke="var(--line)"/><text class="ax" x="'+(L-6)+'" y="'+(y+3)+'" text-anchor="end">'+v.toFixed(1)+'</text>'}
  o.lines.forEach(l=>{if(l[0]>=o.min&&l[0]<=o.max)s+='<line x1="'+L+'" x2="'+(W-R)+'" y1="'+Y(l[0])+'" y2="'+Y(l[0])+'" stroke="'+l[1]+'" stroke-width="1.5" stroke-dasharray="6 4"/>'});
  s+='<text class="ax" x="'+L+'" y="'+(H-6)+'">hace '+cfg.win+' min</text><text class="ax" x="'+(W-R)+'" y="'+(H-6)+'" text-anchor="end">ahora</text>';
  const off=N-d.length,pts=[];d.forEach((v,i)=>{if(v!=null)pts.push([X(i+off),Y(Math.min(o.max,Math.max(o.min,v)))])});
  if(pts.length>1){const ln=pts.map(p=>p[0].toFixed(1)+','+p[1].toFixed(1)).join(' ');
    s+='<polygon points="'+pts[0][0]+','+Y(o.min)+' '+ln+' '+pts[pts.length-1][0]+','+Y(o.min)+'" fill="'+o.c+'" opacity=".15"/><polyline points="'+ln+'" fill="none" stroke="'+o.c+'" stroke-width="2.8" stroke-linejoin="round" stroke-linecap="round"/><circle cx="'+pts[pts.length-1][0]+'" cy="'+pts[pts.length-1][1]+'" r="4.5" fill="'+o.c+'"/>'}
  else s+='<text class="ax" x="'+W/2+'" y="'+H/2+'" text-anchor="middle">Esperando datos…</text>';svg.innerHTML=s}

/* historial */
function renderEv(){const tb=$('tb');tb.textContent='';events.forEach(e=>{const tr=document.createElement('tr'),S=ST[e.s]||ST.NORMAL;
  tr.innerHTML='<td></td><td><span class="tag"></span></td><td></td><td></td>';tr.children[0].textContent=e.h;const g=tr.querySelector('.tag');g.textContent=S.t;g.style.background=S.c;
  tr.children[2].textContent=e.n==null?'–':e.n.toFixed(1)+' cm';tr.children[3].textContent=e.n==null?'–':e.v.toFixed(1)+' cm/min';tb.appendChild(tr)});
  $('emp').hidden=events.length>0;const mx=hist.reduce((a,p)=>p.n!=null&&p.n>a?p.n:a,0);$('stat').textContent=events.length+' cambios de estado · máx. de la sesión: '+mx.toFixed(1)+' cm'}
$('clr').onclick=()=>{events=[];store('ev',events);renderEv()};
$('csv').onclick=()=>{const r=['hora,estado,nivel_cm,velocidad_cm_min'].concat(events.map(e=>[e.h,e.s,e.n==null?'':e.n.toFixed(1),e.n==null?'':e.v.toFixed(1)].join(',')));
  const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([r.join('\n')],{type:'text/csv'}));a.download='historial_alertas.csv';a.click()};

/* ajustes */
const NUM=['H','box','warn','bad','fast'],SEL=['rio','win','theme'];
function fill(){NUM.concat(SEL).forEach(k=>$('f-'+k).value=cfg[k]);$('f-snd').checked=!!cfg.snd;$('rioN').textContent=LOC[cfg.rio].n}
$('f-snd').onchange=e=>{if(e.target.checked)beep()};
$('save').onclick=()=>{const c=Object.assign({},cfg);for(const k of NUM){const v=parseFloat($('f-'+k).value);if(isNaN(v)||v<=0){$('saved').textContent='Revisa los valores.';return}c[k]=v}
  if(!(c.warn<c.bad&&c.bad<c.box)){$('saved').textContent='Debe cumplirse: precaución < peligro < borde.';return}
  SEL.forEach(k=>c[k]=k==='win'?+$('f-'+k).value:$('f-'+k).value);c.snd=$('f-snd').checked;const riverChanged=c.rio!==cfg.rio;
  cfg=c;store('cfg',cfg);try{fetch('/api/config',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(cfg)}).catch(()=>{})}catch(e){}
  applyTheme();fill();$('saved').textContent='Guardado ✓';if(riverChanged){wx=null;drawWx()}getWx();render()};
$('rst').onclick=()=>{cfg=Object.assign({},DEF);store('cfg',cfg);applyTheme();fill();$('saved').textContent='Valores restablecidos.';render()};

/* enlace con el ESP32 */
const ON_ESP=/^192\.168\./.test(location.hostname);
function demoLevel(){tick++;const c=tick%150;let n=6.5+Math.sin(tick/9)*.4;if(c>25&&c<=70)n+=(c-25)/45*6.6;else if(c>70&&c<=100)n+=6.6;else if(c>100)n+=Math.max(0,6.6-(c-100)/50*6.6);return n+(Math.random()-.5)*.25}
async function poll(){let got=false;
  try{const ctl=new AbortController(),to=setTimeout(()=>ctl.abort(),1500);const r=await fetch('/api/data',{cache:'no-store',signal:ctl.signal});clearTimeout(to);
    if(r.ok){const j=await r.json();demo=false;got=true;const age=(j.edad==null)?-1:+j.edad,fresh=age>=0&&age<6000;
      if(fresh)push(+j.nivel,j.ok!==false,j.estado,j.velocidad!=null?+j.velocidad:null);else push(0,false,'FALLO',0);lastRx=age>=0?Date.now()-age:0}}catch(e){}
  if(!got){if(ON_ESP){demo=false;push(0,false,'FALLO',0);lastRx=0}else{demo=true;push(demoLevel(),true,null,null)}}
  $('demoP').hidden=!demo}
function clock(){const a=(Date.now()-lastRx)/1000,on=lastRx&&a<6;$('link').className='pill '+(on?'ok':'bad');$('clk').textContent=hh(new Date());
  $('linkT').textContent=on?(demo?'Datos simulados':'ESP-NOW conectado'):(ON_ESP?'Sin señal del medidor':'Sin datos');$('upd').textContent=lastRx?(a<2?'ahora':'hace '+Math.round(a)+' s'):'–'}
applyTheme();fill();renderEv();drawWx();poll();getWx();setInterval(poll,2000);setInterval(clock,1000);setInterval(getWx,600000);
</script>
</body>
</html>
)=====";
