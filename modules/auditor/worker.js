'use strict';
let engine;
async function start(){
  const res=await fetch('core_pinza.wasm');
  if(!res.ok)throw Error('CORE · HTTP '+res.status);
  const {instance}=await WebAssembly.instantiate(await res.arrayBuffer(),{});
  self.corePinza=instance.exports.core_pinza_segmento;
  if(typeof self.corePinza!=='function')throw Error('CORE sin función de admisión');
  importScripts('auditor_wasm.js');
  const mod=await createAuditor();
  // Use heap buffers, not ccall stack strings, for large certificate inputs.
  return (method,input)=>{
    const allocate=s=>{
      const bytes=mod.lengthBytesUTF8(s)+1;
      const p=mod._malloc(bytes);
      if(!p)throw Error('Memoria Wasm insuficiente');
      mod.stringToUTF8(s,p,bytes);
      return p;
    };
    let m=0,x=0;
    try{
      m=allocate(method);x=allocate(input);
      return mod.UTF8ToString(mod._auditor_call(m,x));
    }finally{mod._free(m);mod._free(x);}
  };
}
self.onmessage=async ({data:{id,method,input}})=>{
  try{
    engine??=start();
    const call=await engine;
    self.postMessage({id,output:call(method,input)});
  }catch(e){engine=null;self.postMessage({id,error:String(e.message||e)});}
};
