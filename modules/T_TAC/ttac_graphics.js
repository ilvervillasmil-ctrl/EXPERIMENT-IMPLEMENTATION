// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// ▓  UIS–TANA–OMEGA / SPARTACO — T-TAC
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
//
// RESOURCE:             T-TAC GRAPHICAL REPRESENTATION AND NAVIGATION
// Author:               Ilver Villasmil
// Container module:     T_TAC
// File:                 modules/T_TAC/ttac_graphics.js
// Language:             JavaScript
// Runtime:              Browser main thread and dedicated Web Worker
// ··────────────────────────────────────────────────────────────────────··
// • GOVERNING PRINCIPLE
// ··────────────────────────────────────────────────────────────────────··
//
// Arithmetic identity is independent of physical resolution (T-TAC-22.6).
// Refinement selects a region of the original cube (T-TAC-22.9).
// The camera may change how a point appears. Its position on the screen
// never determines its integer identity, absolute coordinates or cycle.
//
// ··────────────────────────────────────────────────────────────────────··
// • FUNCTION
// ··────────────────────────────────────────────────────────────────────··
//
// Connect user interaction to the compiled T-TAC engine. Request exact
// geometry, partitions and arithmetic results through the existing bridge.
// Render cubic and toroidal views on Canvas 2D. Retain window bounds and
// cycle information for navigation. Discard obsolete scene responses.
//
// ··────────────────────────────────────────────────────────────────────··
// • DESIGN DECISION
// ··────────────────────────────────────────────────────────────────────··
//
// Keep logical subdivision G separate from the physical drawing grid.
// The local torus orders samples by exact u and v labels. Its spacing
// represents sample order, not distance on the original torus.
// Use decimal strings for arbitrary-precision values across the bridge.
// Use floating point for visual projection and camera transformations.
//
// ··────────────────────────────────────────────────────────────────────··
// • AUTHORITY AND SCOPE
// ··────────────────────────────────────────────────────────────────────··
//
// T-TAC owns arithmetic identities, spatial mappings and occupancy.
// AUDITOR owns primality verdicts and certificate verification.
// CORE owns computational resource policy. This file manages browser
// interaction and rendering. It does not grant execution budgets,
// certify integers or infer mathematical results from pixels or colors.
// A failed request is an execution error, never an arithmetic verdict.
//
// ··────────────────────────────────────────────────────────────────────··
// • EXECUTION CONTRACT
// ··────────────────────────────────────────────────────────────────────··
//
// Main thread: window.ttacCall(name, args) and window.ttacLab(a, b, m).
// Worker: load ttac_bridge.js and instantiate ttac_bridge.wasm.
// Bridge calls: ttac_call, ttac_scene, ttac_lab and its buffer accessors.
// Runtime support depends on the exports of the deployed module.
// ··────────────────────────────────────────────────────────────────────··

/* T-TAC: original controls and camera, native mathematical scene.
   Page-level API (mathematics lives in C++/GMP, never here):
     window.ttacCall(name,args)  -> Promise of the result of the real T-TAC function
     window.ttacLab(a,b,m)       -> Promise of the Laboratorio domain computed by T-TAC */
if(typeof document==='undefined'){
 let ready; self.onmessage=async ({data:d})=>{try{if(!ready){importScripts('ttac_bridge.js');ready=createTTAC({locateFile: name => new URL(name, self.location.href).href}).catch(error=>{ready=null;throw error;});} const m=await ready;
  if(d.call){const f=m.cwrap('ttac_call','string',['string','string']); self.postMessage({id:d.id,output:f(d.call.fn,JSON.stringify(d.call.args))}); return;}
  if(d.cellBytes){const f=m.cwrap('ttac_cell_demand','string',['string','string','string','string']); const q=d.cellBytes; self.postMessage({id:d.id,output:f(q.L,q.B,q.p,q.mode)}); return;}
  if(d.core){const f=m.cwrap('ttac_core','string',['string','string']); self.postMessage({id:d.id,output:f(d.core.op,d.core.demand)}); return;}
  if(d.lab){const f=m.cwrap('ttac_lab','string',['string','string','string']); const out=f(d.lab.a,d.lab.b,d.lab.m); const ok=JSON.parse(out).ok; const view=w=>{const p=m._ttac_lab_ptr(w)>>>2,n=m._ttac_lab_len(w); return m.HEAPU32.slice(p,p+n);}; const spf=ok?view(0):null, primes=ok?view(1):null; self.postMessage({id:d.id,output:out,spf,primes},ok?[spf.buffer,primes.buffer]:[]); return;}
  const f=m.cwrap('ttac_scene','string',['string','string','string','number','string']); self.postMessage({id:d.id,result:JSON.parse(f(d.L,d.B,d.p,d.G,d.mode))});}catch(e){self.postMessage({id:d.id,result:{ok:false,error:String(e)}});}};
}else (function(){'use strict';
let sharedWorker=null,rpcSeq=0;const pending=new Map();
function getWorker(){
 if(sharedWorker)return sharedWorker;
 sharedWorker=new Worker('modules/T_TAC/ttac_graphics.js');
 sharedWorker.addEventListener('message',({data:d})=>{const p=pending.get(d.id);if(!p)return;pending.delete(d.id);p.resolve(d);});
 const instance=sharedWorker;
 const lost=e=>{if(sharedWorker!==instance)return;instance.terminate();sharedWorker=null;const why=new Error((e&&e.message)||'T-TAC worker stopped');for(const p of pending.values())p.reject(why);pending.clear();};
 sharedWorker.addEventListener('error',lost);sharedWorker.addEventListener('messageerror',lost);
 return sharedWorker;
}
function rpc(message){return new Promise((resolve,reject)=>{const id='r'+(++rpcSeq);pending.set(id,{resolve,reject});try{getWorker().postMessage({id,...message});}catch(e){pending.delete(id);reject(e);}});}
// BigInt is serialized as decimal text. Never round an identity through Number.
function decimalJSON(key,value){
 if(typeof value==='bigint')return value.toString();
 return value;
}
const out=d=>{if(d.output==null)throw new Error(d.result&&d.result.error||'T-TAC: sin respuesta');return JSON.parse(d.output);};
function checkTransport(value){
 if(typeof value==='number'&&!Number.isSafeInteger(value))
  throw Error('T-TAC: envía los enteros grandes como cadenas decimales');
 if(value&&typeof value==='object')Object.values(value).forEach(checkTransport);
}
window.ttacCall=async(fn,args)=>{checkTransport(args);const r=out(await rpc({call:{fn,args:JSON.parse(JSON.stringify(args,decimalJSON))}}));if(!r.ok)throw new Error(r.error);return r.result;};
// Exact results travel as decimal strings; they become JS numbers here only to be painted.
function labShape(r,spf,primes){const N=Number,o={unit:N(r.unit),a:N(r.a),b:N(r.b),m:N(r.m),lo:N(r.lo),hi:N(r.hi),K:N(r.K),O:N(r.O),O_tc:N(r.O_tc),O_mob:N(r.O_mob),A:N(r.A),A_rec:N(r.A_rec),caoOk:r.caoOk,conserv:r.conserv,spf,primes:Array.from(primes),direct:r.direct,ex:r.ex,omegaCount:r.omegaCount};o.cao=r.cao.map(x=>({q:x.q,q2:N(x.q2),L:N(x.L),U:N(x.U),tc:N(x.tc),mob:N(x.mob),dir:x.dir,terms:x.terms,ok:x.ok,maxOmBound:x.maxOmBound,omActual:x.omActual}));return o;}
window.ttacLab=async(a,b,m)=>{const d=await rpc({lab:{a,b,m}});const r=out(d);if(!r.ok)throw new Error(r.error);return labShape(r,d.spf,d.primes);};
window.__ttacLabShape=labShape;
const $=id=>document.getElementById(id), Lg=(es,en)=>document.documentElement.lang==='en'?en:es;
const V={rx:-22,ry:35,rz:0,zoom:.8,px:0,py:0}; let W=0,H=0,scene=null,serial=0,frame=0,cv,ctx;
  var built = false, subtab = 'geo';
  function sl(id, lab, min, max, step, val) { return '<label class="tt-f">' + lab + ' <input type="range" id="' + id + '" min="' + min + '" max="' + max + '" step="' + step + '" value="' + val + '"><output id="' + id + '-o"></output></label>'; }
  function ck(id, lab, on) { return '<label class="tt-c"><input type="checkbox" id="' + id + '"' + (on ? ' checked' : '') + '>' + lab + '</label>'; }
  function build() {
    var bar = $('user-hbar') || document.querySelector('.hbar'), lab = $('tab-lab') || $('tab-about'), about = $('view-about'), host = $('view-lab') || about; if (!bar || !lab || !host || $('view-tor')) return false;
    var btn = document.createElement('button'); btn.id = 'tab-tor'; btn.textContent = Lg('Teoría Toroidal', 'Toroidal Theory'); btn.setAttribute('onclick', "showTab('tor')"); bar.insertBefore(btn, lab.nextSibling);
    var sec = document.createElement('section'); sec.id = 'view-tor'; sec.className = 'hidden';
    sec.innerHTML = '<div class="panel"><h2>' + Lg('Teoría Toroidal Aritmética Coacoplada (T-TAC)', 'Coupled Arithmetic Toroidal Theory (T-TAC)') + '</h2>' +
      '<p class="note">' + Lg('Toroide, cubo y superficies cuadráticas comunicados por identidades aritméticas exactas (C++/GMP). La representación manifiesta las relaciones aritméticas exactas; la primalidad la determinan los proveedores existentes (OM337, certificados, Laboratorio).', 'Torus, cube and quadratic surfaces linked by exact arithmetic identities (C++/GMP). The representation manifests the exact arithmetic relations; primality is determined by the existing providers (OM337, certificates, Laboratory).') + '</p>' +
      '<div class="tt-sub"><button type="button" data-st="geo" class="active">' + Lg('Geometría', 'Geometry') + '</button><button type="button" data-st="teo">' + Lg('Teoremas', 'Theorems') + '</button><button type="button" data-st="exp">' + Lg('Experimentos', 'Experiments') + '</button></div>' +
      '<div id="tt-geo">' +
      '<div class="tt-grid">' +
      '<label class="tt-f">L <input id="tt-L" value="1"></label><label class="tt-f">B <button type="button" class="btn secondary mini" id="tt-Bm" title="B − 1">−</button><input id="tt-B" value="7" style="width:90px"><button type="button" class="btn secondary mini" id="tt-Bp" title="B + 1">+</button> <span class="tt-dim" id="tt-B3"></span></label><label class="tt-f">' + Lg('Representación', 'Representation') + ' <select id="tt-rep"><option value="ind">' + Lg('individual por píxeles (adaptativa)', 'individual by pixels (adaptive)') + '</option><option value="den">' + Lg('densidad regional (opción)', 'regional density (option)') + '</option></select></label><label class="tt-f">' + Lg('Presupuesto de memoria MB (0 = automático)', 'Memory budget MB (0 = automatic)') + ' <input id="tt-mem" type="number" min="0" value="0" style="width:80px"></label><label class="tt-f">' + Lg('Presupuesto de proceso ms/fotograma (Canvas 2D)', 'Processing budget ms/frame (Canvas 2D)') + ' <input id="tt-fms" type="number" min="0" placeholder="Auto" style="width:80px"></label><label class="tt-f">' + Lg('Primo p', 'Prime p') + ' <input id="tt-p" value="7"></label>' +
      '<label class="tt-f">' + Lg('Columnas toroide', 'Torus columns') + ' <input id="tt-Ct" type="number" min="2" value="40"></label><label class="tt-f">' + Lg('Primos generadores', 'Generator primes') + ' <input id="tt-Ng" type="number" min="1" value="300"></label>' +
      '<label class="tt-f">' + Lg('Nivel primorial j', 'Primorial level j') + ' <input id="tt-j" type="number" min="1" value="3"></label></div>' +
      '<div class="tt-grid"><label class="tt-f">' + Lg('Modalidad', 'Mode') + ' <select id="tt-mode"><option value="st">' + Lg('estructura', 'structure') + '</option><option value="mult" selected>' + Lg('múltiplos de p', 'multiples of p') + '</option><option value="fam">' + Lg('familia T-PART de p', 'T-PART family of p') + '</option><option value="pr">' + Lg('primos conocidos', 'known primes') + '</option><option value="co">' + Lg('residuos coprimos con P_j', 'residues coprime to P_j') + '</option></select></label>' +
      '<label class="tt-f">' + Lg('Vista', 'View') + ' <select id="tt-view"><option value="all">' + Lg('todo', 'all') + '</option><option value="frontera">' + Lg('solo frontera', 'boundary only') + '</option><option value="interior">' + Lg('solo interior', 'interior only') + '</option></select></label>' +
      '<label class="tt-f">' + Lg('Sección', 'Section') + ' <select id="tt-sec"><option value="none">' + Lg('ninguna', 'none') + '</option><option value="z">z = k</option><option value="y">y = k</option><option value="x">x = k</option><option value="xy">x = y</option><option value="xz">x = z</option><option value="yz">y = z</option></select></label>' +
      '<label class="tt-f">k <input id="tt-k" type="number" min="0" value="0" style="width:80px"></label>' +
      '<label class="tt-f">' + Lg('Capa (−1 = todas)', 'Layer (−1 = all)') + ' <input id="tt-lay" type="number" min="-1" value="-1" style="width:80px"></label>' +
      '<label class="tt-f">' + Lg('Separación', 'Separation') + ' <select id="tt-sepm"><option value="caras">' + Lg('seis caras', 'six faces') + '</option><option value="capasZ">' + Lg('capas z', 'z layers') + '</option><option value="capasY">' + Lg('capas y', 'y layers') + '</option><option value="capasX">' + Lg('capas x', 'x layers') + '</option><option value="conc">' + Lg('capas concéntricas', 'concentric layers') + '</option></select></label>' + sl('tt-sep', '', 0, 1, 0.01, 0) +
      '<label class="tt-f">' + Lg('Toroide', 'Torus') + ' <select id="tt-tk"><option value="gen">' + Lg('generadores (primos)', 'generators (primes)') + '</option><option value="lab">' + Lg('primos del Laboratorio', 'Lab primes') + '</option><option value="uis">' + Lg('primos certificados UIS', 'certified UIS primes') + '</option><option value="prim">' + Lg('residuos primoriales', 'primorial residues') + '</option><option value="dom" selected>' + Lg('dominio completo (u = x, v = y + B·z)', 'full domain (u = x, v = y + B·z)') + '</option></select></label>' + '<label class="tt-f">' + Lg('Certificados UIS', 'UIS certificates') + ' <input id="tt-cf" type="file" accept=".json,application/json" multiple></label><span id="tt-cfs" class="tt-dim"></span>' +
      sl('tt-alpha', Lg('Transparencia', 'Transparency'), 0.05, 1, 0.05, 0.55) + '</div>' +
      '<div class="tt-row">' + ck('tt-cube', Lg('cubo', 'cube'), true) + ck('tt-tor', Lg('toroide', 'torus'), true) + ck('tt-axes', Lg('ejes y coordenadas', 'axes and coordinates'), true) + ck('tt-lbl', Lg('rótulos n · primos', 'labels n · primes'), true) + ck('tt-cen', Lg('centro', 'centre'), true) + ck('tt-con', Lg('conexiones', 'connections'), true) + ck('tt-inc', Lg('solo incidencias', 'incidences only'), false) + '</div>' +
      '<div class="tt-row"><b>' + Lg('Certificados', 'Certificates') + '</b><button type="button" class="btn secondary mini" id="tt-csa">' + Lg('Sincronizar dominio (automático)', 'Sync domain (automatic)') + '</button>' + ck('tt-csa-on', Lg('mantener sincronizado', 'keep in sync'), false) + '<button type="button" class="btn secondary mini" id="tt-csn">' + Lg('Sincronizar n seleccionado (individual)', 'Sync selected n (individual)') + '</button><span id="tt-css" class="tt-dim"></span></div>' +
      '<div class="tt-row tt-anim"><button type="button" class="btn secondary mini" id="tt-play">⏸</button><button type="button" class="btn secondary mini" id="tt-rev">⇄</button><button type="button" class="btn secondary mini" id="tt-step">+5°</button><button type="button" class="btn secondary mini" id="tt-reset">' + Lg('Restablecer vista', 'Reset view') + '</button>' +
      sl('tt-speed', Lg('Velocidad °/s', 'Speed °/s'), 0, 180, 1, 20) + sl('tt-ratio', Lg('Toroide/cubo', 'Torus/cube'), -3, 3, 0.1, 1.6) + ck('tt-sync', Lg('sincronizar', 'sync'), true) + '<span class="tt-dim"><span id="tt-angle">0°</span> · <span id="tt-raf"></span></span></div>' +
      '<div class="tt-grid">' + sl('tt-rx', 'X°', -180, 180, 1, -22) + sl('tt-ry', 'Y°', -180, 180, 1, 35) + sl('tt-rz', 'Z°', -180, 180, 1, 0) + '<label class="tt-f">Zoom <input type="number" id="tt-zoom" step="any" value="0.8"></label></div>' +
      '<div class="tt-row"><label>G <input id="tt-G" inputmode="numeric" placeholder="Auto" style="width:8em"></label><label>Malla visual <input id="tt-draw" inputmode="numeric" placeholder="Auto" style="width:6em"></label><button type="button" id="tt-back" disabled>Volver</button><button type="button" id="tt-prev">Anterior</button><button type="button" id="tt-next">Siguiente</button><label><input type="checkbox" id="tt-local" checked> Toroide local</label></div>' +
      '<div class="tt-row"><label class="tt-f">' + Lg('Ir a n', 'Go to n') + ' <input id="tt-go" placeholder="37, 1000003" style="width:200px"></label><button type="button" class="btn secondary mini" id="tt-gob">' + Lg('Ir', 'Go') + '</button><button type="button" class="btn secondary mini" id="tt-focc" title="' + Lg('acercar y centrar el cubo en n', 'zoom and centre the cube on n') + '">⌖ ' + Lg('cubo', 'cube') + '</button><button type="button" class="btn secondary mini" id="tt-foct" title="' + Lg('acercar y centrar el toroide en n', 'zoom and centre the torus on n') + '">⌖ ' + Lg('toroide', 'torus') + '</button><span id="tt-err" class="tt-warn"></span></div>' +
      '<div class="tt-row"><label class="tt-f">' + Lg('Renderizador', 'Renderer') + ' <select id="tt-rend"><option value="canvas">Canvas 2D</option><option value="gl">WebGL2 (' + Lg('instanciado', 'instanced') + ')</option></select></label><span class="tt-dim" id="tt-rendmsg">Canvas 2D</span></div>' +
      '<div style="position:relative;width:100%;height:540px"><canvas id="tt-gl" style="position:absolute;left:0;top:0;width:100%;height:100%;display:none;background:#050d1a;border-radius:8px"></canvas><canvas id="tt-cv" style="position:absolute;left:0;top:0;width:100%;height:100%;touch-action:none;background:#050d1a;border:1px solid rgba(34,211,238,.25);border-radius:8px;display:block" tabindex="0"></canvas>' +
      '<div id="tt-hud" class="tt-hud"></div>' +
      '<div class="tt-pad" role="group" aria-label="' + Lg('desplazar vista', 'pan view') + '"><span></span><button type="button" id="tt-pu" title="' + Lg('arriba', 'up') + '">↑</button><span></span><button type="button" id="tt-pl" title="' + Lg('izquierda', 'left') + '">←</button><button type="button" id="tt-p0" title="' + Lg('restablecer vista', 'reset view') + '">⟲</button><button type="button" id="tt-pr" title="' + Lg('derecha', 'right') + '">→</button><button type="button" id="tt-zm" title="' + Lg('alejar', 'zoom out') + '">−</button><button type="button" id="tt-pd" title="' + Lg('abajo', 'down') + '">↓</button><button type="button" id="tt-zp" title="' + Lg('acercar', 'zoom in') + '">+</button></div></div>' +
      '<div id="tt-status" class="tt-dim"></div><div id="tt-rstat" class="tt-dim"></div><div id="tt-notes" class="tt-warn"></div>' +
      '<div class="tt-two"><div><h3>' + Lg('Entero seleccionado', 'Selected integer') + '</h3><div id="tt-sel"></div></div><div><h3>' + Lg('Identidades del experimento', 'Experiment identities') + '</h3><div id="tt-info"></div></div></div>' +
      '</div><div id="tt-teo" class="hidden"><div id="tt-theorems"></div></div><div id="tt-exp" class="hidden"><div id="tt-exps"></div></div></div>';
    host.parentNode.insertBefore(sec, host.nextSibling); built = true; return true;
  }
  var CSS = '#view-tor input:not([type=range]):not([type=checkbox]),#view-tor select{background:#0a1628;color:inherit;border:1px solid rgba(34,211,238,.3);border-radius:6px;padding:6px 8px}' + '#view-tor .tt-sub{display:flex;gap:6px;margin:8px 0}#view-tor .tt-sub button{padding:6px 12px;border:1px solid rgba(34,211,238,.35);background:transparent;color:inherit;border-radius:6px;cursor:pointer}#view-tor .tt-sub button.active{background:rgba(34,211,238,.2)}' +
    '#view-tor .tt-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(170px,1fr));gap:6px 12px;margin:6px 0}#view-tor .tt-f{display:flex;flex-direction:column;font-size:.8rem;gap:2px}#view-tor .tt-f input,#view-tor .tt-f select{max-width:100%}' +
    '#view-tor .tt-row{display:flex;flex-wrap:wrap;gap:8px 14px;align-items:center;margin:6px 0}#view-tor .tt-c{font-size:.82rem;display:flex;gap:4px;align-items:center}#view-tor .tt-dim{opacity:.7;font-size:.8rem}#view-tor .tt-warn{color:#ffb454;font-size:.82rem}' +
    '#view-tor .tt-two{display:grid;grid-template-columns:repeat(auto-fit,minmax(300px,1fr));gap:12px;margin-top:10px}#view-tor .tt-id{display:inline-block;min-width:76px;color:#22d3ee;font-family:ui-monospace,monospace;font-size:.78rem}#view-tor #tt-info .tt-row{display:block;margin:5px 0;font-size:.82rem}#view-tor #tt-info .tt-row b{margin-right:.45em}#view-tor #tt-info .tt-row>span:last-child{display:block;font-family:ui-monospace,monospace;font-size:.8rem;opacity:.92;padding:2px 0 4px 6px;border-left:2px solid rgba(34,211,238,.25);word-break:break-word}' +
    '#view-tor .tt-th{border:1px solid rgba(34,211,238,.2);border-radius:6px;padding:6px 10px;margin:6px 0}#view-tor .tt-formula{font-family:ui-monospace,monospace;background:rgba(0,0,0,.25);padding:6px;border-radius:4px;margin:6px 0;overflow:auto;font-size:.82rem}#view-tor .tt-res.ok{color:#4ade80}#view-tor .tt-res.bad{color:#f87171}' +
    '#view-tor .tt-hud{position:absolute;left:8px;bottom:8px;max-width:min(62%,340px);background:rgba(5,13,26,.84);border:1px solid rgba(34,211,238,.35);border-radius:8px;padding:6px 9px;font:12px/1.35 ui-monospace,monospace;pointer-events:none;color:#dbeafe}#view-tor .tt-hud .tt-hk{opacity:.75;font-size:11px}#view-tor .tt-hud .tt-hn{font-weight:700;font-size:14px;word-break:break-all}#view-tor .tt-hud .tt-hp{font-weight:400;font-size:12px;color:#dbeafe}#view-tor .pr{color:#4ade80}#view-tor .tt-hud .tt-hv{color:#ffd24a;margin-top:3px;word-break:break-all}#view-tor .tt-hud .tt-hl{opacity:.7;font-size:10.5px;margin-top:4px}' +
    '#view-tor .tt-pad{position:absolute;right:8px;bottom:8px;display:grid;grid-template-columns:repeat(3,38px);gap:4px}#view-tor .tt-pad button{width:38px;height:38px;border-radius:8px;border:1px solid rgba(34,211,238,.45);background:rgba(5,13,26,.82);color:#e0f2fe;font-size:18px;line-height:1;cursor:pointer;touch-action:manipulation}#view-tor .tt-pad button:active{background:rgba(34,211,238,.3)}' +
    '#view-tor .tt-chips{display:flex;flex-wrap:wrap;gap:6px;margin:6px 0}#view-tor .tt-chip{border:1px solid rgba(34,211,238,.35);border-radius:999px;padding:2px 9px;font-size:.82rem;font-family:ui-monospace,monospace}#view-tor .tt-chip i{opacity:.7;font-style:normal}#view-tor .tt-chip.pr{border-color:#4ade80;color:#4ade80}#view-tor #tt-sel>div{padding:3px 0;border-bottom:1px solid rgba(255,255,255,.07);font-size:.86rem;word-break:break-word}' +
    '#view-tor .tt-thx{margin-top:8px;padding-top:6px;border-top:1px dashed rgba(34,211,238,.25);font-size:.84rem}#view-tor .tt-thx .tt-xr{display:flex;flex-wrap:wrap;gap:6px 10px;align-items:center;margin:4px 0}#view-tor .tt-thxo{margin-top:4px}' +
    '@media (max-width:560px){#view-tor .tt-hud{font-size:11px;max-width:58%}#view-tor .tt-pad{grid-template-columns:repeat(3,34px)}#view-tor .tt-pad button{width:34px;height:34px;font-size:16px}}' +
    '#view-tor .tt-tab{border-collapse:collapse;font-size:.78rem;margin:6px 0}#view-tor .tt-tab th,#view-tor .tt-tab td{border:1px solid rgba(255,255,255,.15);padding:2px 8px;text-align:right}#view-tor .tt-pre{font-size:.76rem;background:rgba(0,0,0,.25);padding:8px;border-radius:4px;overflow:auto;max-height:340px}';
  function rotMat(ay) {
    var d = Math.PI / 180, a = V.rx * d, b = (V.ry + ay) * d, c = V.rz * d, ca = Math.cos(a), sa = Math.sin(a), cb = Math.cos(b), sb = Math.sin(b), cc = Math.cos(c), sc = Math.sin(c);
    /* R = Rz · Rx · Ry */
    var m00 = cc * cb - sc * sa * sb, m01 = -sc * ca, m02 = cc * sb + sc * sa * cb, m10 = sc * cb + cc * sa * sb, m11 = cc * ca, m12 = sc * sb - cc * sa * cb, m20 = -ca * sb, m21 = sa, m22 = ca * cb;
    return [m00, m01, m02, m10, m11, m12, m20, m21, m22];
  }
  var DIST = 5.2;
  var QP = [0, 0, 0];
  function P3(m, x, y, z, o) { if (o) { var ox_ = m[0] * o[0] + m[1] * o[1] + m[2] * o[2], oy_ = m[3] * o[0] + m[4] * o[1] + m[5] * o[2], oz_ = m[6] * o[0] + m[7] * o[1] + m[8] * o[2], X1 = m[0] * x + m[1] * y + m[2] * z + ox_, Y1 = m[3] * x + m[4] * y + m[5] * z + oy_, Z1 = m[6] * x + m[7] * y + m[8] * z + oz_, f1 = Math.min(W, H) * 0.34 * V.zoom * DIST / (DIST + Z1 + 0.0001); return [W / 2 + V.px + X1 * f1, H / 2 + V.py - Y1 * f1, Z1, f1]; }
    var X = m[0] * x + m[1] * y + m[2] * z, Y = m[3] * x + m[4] * y + m[5] * z, Z = m[6] * x + m[7] * y + m[8] * z, f = Math.min(W, H) * 0.34 * V.zoom * DIST / (DIST + Z + 0.0001); return [W / 2 + V.px + X * f, H / 2 + V.py - Y * f, Z, f]; }

function draw(){frame=0;if(!cv||$('view-tor').classList.contains('hidden'))return;const rect=cv.getBoundingClientRect(),dpr=devicePixelRatio||1;W=rect.width;H=rect.height;if(!W||!H)return;if(cv.width!==Math.round(W*dpr)||cv.height!==Math.round(H*dpr)){cv.width=Math.round(W*dpr);cv.height=Math.round(H*dpr);}ctx.setTransform(dpr,0,0,dpr,0,0);ctx.clearRect(0,0,W,H);if(!scene)return;
const mat=rotMat(0),items=[],both=$('tt-cube').checked&&$('tt-tor').checked;for(const cell of scene.cells){for(const [key,enabled,offset] of [['c',$('tt-cube').checked,both?-W*.23:0],['t',$('tt-tor').checked,both?W*.23:0]]){if(!enabled)continue;const a=key==='t' && $('tt-local').checked ? cell.localView : cell[key],q=P3(mat,a[0],a[1],a[2]);items.push({x:q[0]+offset,y:q[1],z:q[2],size:q[3]*.65/scene.G,cell});}}
items.sort((a,b)=>b.z-a.z);ctx.globalAlpha=Number($('tt-alpha').value);for(const a of items){ctx.fillStyle=a.cell.flag===3?'hsl(29 90% '+(25+45*a.cell.intensity)+'%)':({1:'#22c55e',2:scene.mode==='pr'?'#e11d48':'#33465f',4:'#fb923c'})[a.cell.flag]||'#94a3b8';ctx.fillRect(a.x-a.size/2,a.y-a.size/2,a.size,a.size);}ctx.globalAlpha=1;cv._items=items;
}
function request(){if(!frame)frame=requestAnimationFrame(draw);}
// Only scene geometry is kept in the current frame. History stores exact
// addresses and window bounds, never arrays of rendered cells.
let path=[], moving=false, selection=null;
const axes=['x','y','z'];
const equalWindow=(a,b)=>axes.every(k=>a[k].lower===b[k].lower&&a[k].upper===b[k].upper);
const snapshot=r=>({window:r.window,cycle:r.cycle,focus:r.focus});
const parameters=()=>({
 L:$('tt-L').value.trim(),B:$('tt-B').value.trim(),
 j:$('tt-j').value.trim(),p:$('tt-p').value.trim(),mode:$('tt-mode').value,
 requested:$('tt-G').value.trim(),drawing:($('tt-draw').value||'').trim()
});
// CORE grants the resolution. T-TAC declares its own per-region demand (bytes of its
// region record) and the platform declares the canvas pixel size. Nothing is decided here.
async function adapter_request(op,demand){
    return out(await rpc({core:{op,demand:JSON.stringify(demand)}}));
}
// Report physical observations. CORE alone computes the available share.
// A successful reservation estimates contiguous virtual space, not free RAM.
let observedBytes;
function memoryObservation(){
    if(observedBytes)return observedBytes;
    const gb=globalThis.navigator?.deviceMemory;
    if(gb>0)return observedBytes=String(Math.floor(gb*2**30));
    let previous=0;
    for(let n=2**20;Number.isSafeInteger(n);n*=2){
        try{new ArrayBuffer(n);previous=n;}
        catch(e){if(e instanceof RangeError)break;throw e;}
    }
    if(!previous)throw Error('No se pudo medir memoria. Indica el presupuesto en MB.');
    return observedBytes=String(previous);
}
async function resolution(v){
    if(!v.L||!v.B)throw Error('Faltan L o B');
    const rect=cv.getBoundingClientRect(),dpr=devicePixelRatio||1;
    // Demand declared by T-TAC (its own scene) and by the platform (the real device pixels).
    const own=out(await rpc({cellBytes:{L:v.L,B:v.B,p:['mult','fam'].includes(v.mode)?v.p:'2',mode:JSON.stringify({mode:v.mode})}}));
    if(!own.ok)throw Error(own.error);
    const budget=$('tt-mem').value.trim()||'0';
    const concesion=await adapter_request("cap_dinamica",{
        memoria_mb:budget,memoria_total:/^0+$/.test(budget)?memoryObservation():'',dimension:own.dimension,
        ancho:String(Math.round(rect.width*dpr)),
        alto:String(Math.round(rect.height*dpr)),
        bytes_pixel:String(ctx.createImageData(1,1).data.length),
        bytes_celda:String(own.bytes_celda),
        bytes_fijo:String(own.bytes_fijo),
        solicitado:v.requested||"",
        dibujo:v.drawing||""
    });
    if(concesion.estado!=='CONCEDIDA')throw Error('CORE: '+(concesion.motivo||concesion.estado));
    return {logical:concesion.logical,draw:Number(concesion.draw),grouped:concesion.grouped};
}
function describe(cell){
 const bounds=axes.map(k=>k+' ['+cell.window[k].lower+', '+cell.window[k].upper+')').join(' · ');
 const stat=cell.density?' · '+cell.occupied+'/'+cell.capacity+' · ρ='+cell.density.num+'/'+cell.density.den:'';
 $('tt-sel').textContent=bounds+' · '+(cell.capacity==='1'?'n=':'inicio=')+cell.n+stat;
}
// A local diagram of sampled positions. Rank exact (u,v) from T-TAC before
// projecting onto a surface. The original absolute torus is also available.
function localProjection(cells){
 const rank=key=>{
  const labels=[...new Set(cells.map(c=>c.torus[key]))];
  labels.sort((a,b)=>a.length-b.length||(a<b?-1:a>b?1:0));
  return new Map(labels.map((s,i)=>[s,(i+.5)/labels.length]));
 };
 const u=rank('u'),v=rank('v');
 for(const c of cells){
  const t=2*Math.PI*u.get(c.torus.u),f=2*Math.PI*v.get(c.torus.v);
  const radius=2.1+.55*Math.cos(f);
  c.localView=[radius*Math.cos(t),.55*Math.sin(f),radius*Math.sin(t)];
 }
}
function display(r,grid){
 localProjection(r.cells);
 scene=r;selection=null;cv._items=[];
 $('tt-err').textContent='';
 $('tt-B3').textContent=r.volume;
 $('tt-status').textContent='C++/GMP · k='+r.cycle+' · '+r.cells.length+' regiones · '+r.capacity+' enteros'+
 (r.density?' · '+r.occupied+' '+({mult:'múltiplos',fam:'miembros de familia',co:'coprimos',pr:'primos'})[r.mode]+' · ρ='+r.density.num+'/'+r.density.den:'');
 $('tt-rstat').textContent='G='+grid.logical+' · malla visible='+r.G+
 (grid.grouped?' · vista agrupada, G exacta al localizar':'');
 $('tt-info').textContent=(r.focus?'Objetivo='+r.focus+' · ':'')+'N='+r.identity+' · SHA-256 '+r.sha256_N;
 $('tt-sel').textContent='';
 $('tt-back').disabled=!path.length;
 request();
}
function showError(e){$('tt-err').textContent=e.message||String(e);}
async function readScene(v,grid,state){
 const {window:box,cycle}=state;
 if(!v.L||!v.B)throw Error('Faltan L o B');
 if(v.mode==='mult'&&!v.p)throw Error('Falta el divisor');
 // Structure never uses the divisor. The legacy ABI still validates P>=2.
 const p=['mult','fam'].includes(v.mode)?v.p:'2';
 const d=await rpc({L:v.L,B:v.B,p,G:grid.draw,mode:JSON.stringify({mode:v.mode,j:v.j,window:box,cycle,focus:state.focus})});
 const r=d.result;
 if(!r?.ok)throw Error(r?.error||'Respuesta incompleta');
 if(box&&!equalWindow(box,r.window))throw Error('Ventana distinta de la solicitada');
 if(cycle!==undefined&&cycle!==r.cycle)throw Error('Ciclo distinto del solicitado');
 r.mode=v.mode;r.focus=state.focus;
 return r;
}
// A stale response cannot commit navigation or mutate the trajectory.
async function navigate(action,detail){
 const token=++serial,v=parameters(),old=scene;
 let trail=path.slice();
 try{
  const grid=await resolution(v);
  let state=old?snapshot(old):{};
  $('tt-err').textContent='Calculando en C++…';
  if(action==='root'){state={};trail=[];}
  if(action==='back'){
   if(!trail.length)throw Error('Ya estás en la raíz');
   state=trail.pop().parent;
  }
  if(action==='enter'){
   trail.push({parent:snapshot(old),child:detail.window,draw:old.grid.draw});
   state={window:detail.window,cycle:old.cycle};
  }
  if(action==='locate'){
   const n=detail;
   const geo=await window.ttacCall('extended_geometry',[v.L,v.B,n]);
   if(token!==serial)return;
   const same=old&&old.cycle===geo.cycle&&old.focus===n;
   let parent=same?snapshot(old):{cycle:geo.cycle};
   if(!same){
    if(old)trail.push({parent:snapshot(old),jump:true});
    const root=await readScene(v,{draw:1},parent);
    if(token!==serial)return;
    parent=snapshot(root);
   }
   const box=grid.logical==='1'?parent.window:await window.ttacCall('zoom',[v.B,parent.window,grid.logical,geo.cube]);
   if(token!==serial)return;
   if(!equalWindow(box,parent.window)){
    trail.push({parent,child:box,draw:grid.logical});
   }
   state={window:box,cycle:geo.cycle,focus:n};
  }
  if(action==='sibling'){
   const link=trail.at(-1);
   if(!link||link.jump)throw Error('Sin región vecina en este nivel');
   // Use the original subdivision to request a neighbor, even if the
   // current display resolution has since changed.
   const siblings=await neighbor(link,detail,token);
   if(token!==serial)return;
   trail[trail.length-1]={...link,child:siblings};
   state={window:siblings,cycle:link.parent.cycle};
  }
  if(old&&action==='refresh'&&old.mode===v.mode&&old.divisor===v.p&&old.level===v.j&&old.grid.draw===grid.draw){
   old.grid=grid;old.inputG=v.requested;old.inputDraw=v.drawing;display(old,grid);return;
  }
  const r=await readScene(v,grid,state);
  if(token!==serial)return;
  r.grid=grid;r.level=v.j;r.divisor=v.p;r.inputG=v.requested;r.inputDraw=v.drawing;
  path=trail;display(r,grid);
 }catch(e){
  if(token===serial){
   if(old&&action==='refresh'){
    $('tt-j').value=old.level;$('tt-mode').value=old.mode;$('tt-p').value=old.divisor;$('tt-G').value=old.inputG;$('tt-draw').value=old.inputDraw;
   }
   showError(e);
  }
 }
}
// Previous/next follow x-fastest enumeration from the bridge. Boundaries
// come from GMP. Increment only the discrete navigation cursor in JS.
async function neighbor(link,delta,token){
 const result={...link.child};
 for(const key of axes){
  const span=link.parent.window[key],child=link.child[key];
  const carry=delta>0?child.upper===span.upper:child.lower===span.lower;
  const point=delta>0?(carry?span.lower:child.upper):
   String(BigInt(carry?span.upper:child.lower)-1n);
  result[key]=await window.ttacCall('zoom_axis',[span,String(link.draw),point]);
  if(token!==serial)return;
  if(!carry)return result;
 }
 throw Error('Extremo de la ventana');
}
function recompute(){
 scene=null;path=[];cv._items=[];selection=null;request();
 for(const id of ['tt-info','tt-sel','tt-status','tt-rstat','tt-B3'])$(id).textContent='';
 $('tt-back').disabled=true;
 return navigate('root');
}
function enter(cell){
 if(!scene||!cell)return;
 describe(cell);
 selection=cell;
 if(cell.capacity==='1')return;
 if(equalWindow(cell.window,scene.window)){
  showError(Error('La vista contiene una región. Para subdividir, elige G mayor que uno.'));
  return;
 }
 return navigate('enter',cell);
}

function init(){if(!build())return;const st=document.createElement('style');st.textContent=CSS;document.head.append(st);cv=$('tt-cv');ctx=cv.getContext('2d');const original=window.showTab;window.showTab=function(v){if(v==='tor'){for(const x of ['audit','chain','about','lab']){$('view-'+x)?.classList.add('hidden');$('tab-'+x)?.classList.remove('active');}$('view-tor').classList.remove('hidden');$('tab-tor').classList.add('active');if(!scene)recompute();request();}else{$('view-tor').classList.add('hidden');$('tab-tor').classList.remove('active');original?.(v);}};
for(const id of ['tt-L','tt-B'])$(id).addEventListener('change',recompute);
for(const id of ['tt-p','tt-j','tt-mem','tt-G','tt-draw','tt-mode'])$(id).addEventListener('change',()=>navigate('refresh'));
$('tt-back').onclick=()=>navigate('back');
$('tt-prev').onclick=()=>navigate('sibling',-1);
$('tt-next').onclick=()=>navigate('sibling',1);
$('tt-gob').onclick=()=>{
 const target=$('tt-go').value.trim();
 if(target)return navigate('locate',target);
 showError(Error('Escribe el entero que quieres localizar'));
};
for(const id of ['rx','ry','rz'])$('tt-'+id).oninput=e=>{V[id]=Number(e.target.value);request();};
for(const id of ['tt-cube','tt-tor','tt-alpha','tt-local'])$(id).oninput=request;
function reset(){
 Object.assign(V,{rx:-22,ry:35,rz:0,zoom:.8,px:0,py:0});
 for(const k of ['rx','ry','rz','zoom'])$('tt-'+k).value=V[k];
 request();
}
$('tt-reset').onclick=$('tt-p0').onclick=reset;
for(const [id,x,y] of [['tt-pu',0,-1],['tt-pd',0,1],['tt-pl',-1,0],['tt-pr',1,0]]){
 $(id).onclick=()=>{
  const distance=ctx.measureText('0').width;
  V.px+=x*distance;V.py+=y*distance;request();
 };
}
function camera(scale){
 if(!(scale>0&&Number.isFinite(scale)&&Number.isFinite(scale*Math.max(W,H)))){
  showError(Error('Escala fuera de la precisión de la cámara'));return;
 }
 V.zoom=scale;$('tt-zoom').value=scale;request();
}
$('tt-zoom').onchange=e=>camera(Number(e.target.value));
function hit(x,y,nearest=false){
 const items=cv._items||[];
 let best=null,distance=Infinity;
 for(let i=items.length-1;i>=0;--i){
  const a=items[i],dx=Math.abs(a.x-x),dy=Math.abs(a.y-y);
  if(dx<=a.size/2&&dy<=a.size/2)return a.cell;
  if(nearest&&dx*dx+dy*dy<distance){distance=dx*dx+dy*dy;best=a.cell;}
 }
 return best;
}
function step(direction,cell,factor){
 if(direction<0&&path.length)return navigate('back');
 if(direction>0&&cell&&cell.capacity!=='1'&&!equalWindow(cell.window,scene.window))return enter(cell);
 return camera(V.zoom*factor);
}
$('tt-zm').onclick=()=>step(-1,null,1/1.1);
$('tt-zp').onclick=()=>{
 if(scene?.focus && scene.capacity!=='1' && scene.grid.logical!=='1')return navigate('locate',scene.focus);
 return step(1,selection||hit(W/2,H/2,true),1.1);
};
cv.onwheel=e=>{
 e.preventDefault();
 if(!e.deltaY)return;
 const box=cv.getBoundingClientRect();
 const cell=hit(e.clientX-box.left,e.clientY-box.top);
 const factor=Math.exp(-e.deltaY*.001);
 if(e.shiftKey)camera(V.zoom*factor);
 else step(-e.deltaY,cell,factor);
};
let drag=null;
cv.onpointerdown=e=>{moving=false;drag=[e.clientX,e.clientY];cv.setPointerCapture(e.pointerId);};
cv.onpointermove=e=>{
 if(!drag)return;
 const dx=e.clientX-drag[0],dy=e.clientY-drag[1];
 if(dx||dy)moving=true;
 V.ry+=dx*.5;V.rx+=dy*.5;drag=[e.clientX,e.clientY];request();
};
cv.onpointerup=cv.onpointercancel=()=>{drag=null;};
cv.onclick=e=>{
 if(!scene||moving)return;
 const r=cv.getBoundingClientRect();
 return enter(hit(e.clientX-r.left,e.clientY-r.top));
};
window.addEventListener('resize',()=>{if(scene)navigate('refresh');else request();});
$('tt-notes').textContent=Lg(
 'Toca una región para entrar. Rueda sobre una región para explorar, Mayús + rueda para la cámara. G vacía usa la capacidad calculada por CORE. Toroide local distribuye muestras por orden de u y v. Anterior y Siguiente recorren el orden de enumeración.',
 'Tap a region to enter. Wheel over a region to explore, Shift + wheel for the camera. Empty G uses the capacity computed by CORE. Local torus ranks samples by u and v. Previous and Next follow enumeration order.'
);
// Keep unsupported controls visible and explain missing contracts on use.
const unavailable=()=>showError(Error(Lg('Esta operación carece de conexión gráfica con el motor actual.','No graphics binding for this operation in this build.')));
for(const el of $('view-tor').querySelectorAll('input,select,button')){
 if(el.oninput||el.onchange||el.onclick||['tt-L','tt-B','tt-p','tt-j','tt-mem','tt-mode','tt-G','tt-draw','tt-go'].includes(el.id))continue;
 el.addEventListener(el.tagName==='BUTTON'?'click':'change',unavailable);
}
}

if(document.readyState==='loading')document.addEventListener('DOMContentLoaded',init);else init();})();
