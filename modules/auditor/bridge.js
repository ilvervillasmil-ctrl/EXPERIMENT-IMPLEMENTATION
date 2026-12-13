'use strict';
// Transport only. Never parse the mathematical input as a JS number.
window.auditorBridge = (() => {
  const native = document.querySelector('meta[name="auditor-native"]') !== null;
  let worker, seq=0, catalog;
  const waiting = new Map();
  const text = async url => {
    const response = await fetch(url,{cache:'no-store'});
    if(!response.ok) throw Error(url+' · HTTP '+response.status);
    return response.text();
  };
  function reset(message){
    worker?.terminate(); worker=null;
    for(const entry of waiting.values()) entry.reject(Error(message));
    waiting.clear();
  }
  function wasm(method,input){
    if(!worker){
      worker=new Worker('modules/auditor/worker.js');
      worker.onerror=e=>reset(e.message||'Worker del auditor no disponible');
      worker.onmessageerror=()=>reset('Respuesta del auditor ilegible');
      worker.onmessage=({data:{id,output,error}})=>{
        const pending=waiting.get(id);
        if(!pending)return;
        waiting.delete(id);
        if(error)pending.reject(Error(error));else pending.resolve(output);
      };
    }
    return new Promise((resolve,reject)=>{
      const id=++seq;
      waiting.set(id,{resolve,reject});
      worker.postMessage({id,method,input});
    });
  }
  return async function bridge(method,arg){
    if(location.protocol==='file:') throw Error('Inicia ./run_web y abre la dirección local indicada.');
    if(method==='listar_certificados'||method==='cargar_certificado'){
      if(!catalog){
        const names=JSON.parse(await text('certificados/catalogo.json'));
        if(!Array.isArray(names)||names.some(n=>typeof n!=='string'||!/^[\w.-]+\.json$/.test(n)))throw Error('Catálogo inválido');
        catalog=names;
      }
      if(method==='listar_certificados')return {certificados:catalog};
      if(!catalog.includes(arg))throw Error('Certificado fuera del catálogo');
      return {nombre:arg,contenido:await text('certificados/'+encodeURIComponent(arg))};
    }
    const input=['inspeccionar_json','verificar_json'].includes(method)?arg:JSON.stringify(arg);
    if(typeof input!=='string'||input.includes('\0'))throw Error('Entrada inválida');
    let output;
    if(native){
      const response=await fetch('api/'+method,{method:'POST',headers:{'Content-Type':'application/json'},body:input});
      if(!response.ok)throw Error('Auditor C++ · HTTP '+response.status);
      output=await response.text();
    } else output=await wasm(method,input);
    const result=JSON.parse(output);
    if(!result||typeof result!=='object'||result.estado==='ERROR_EJECUCION')throw Error(result?.error||'Error de ejecución C++');
    return result;
  };
})();
