// Same-origin loopback transport. Only the seven auditor routes are executable.
import {createServer} from 'node:http';
import {spawn} from 'node:child_process';
import {readFile,access} from 'node:fs/promises';
import {fileURLToPath} from 'node:url';
import {createInterface} from 'node:readline';
const root=fileURLToPath(new URL('../../',import.meta.url));
const bin=root+'build/auditor'+(process.platform==='win32'?'.exe':'');
await access(bin);
const methods=new Set(['identidad_numero','verificar_numero_manual','auditar_numero','verificar_paso_manual','inspeccionar_json','verificar_json','verificar_nodo']);
const files=new Set(['index.html','modules/auditor/bridge.js','certificados/catalogo.json',
  'modules/T_TAC/ttac_graphics.js','modules/T_TAC/ttac_bridge.js','modules/T_TAC/ttac_bridge.wasm']);
for(const name of JSON.parse(await readFile(root+'certificados/catalogo.json','utf8')))
  if(/^[\w.-]+\.json$/.test(name))files.add('certificados/'+name);
function engine(){
  const child=spawn(bin,['--bridge'],{stdio:['pipe','pipe','inherit']});
  const queue=[];
  let dead=false;
  function fail(){dead=true;for(const job of queue.splice(0))job.reject(Error('Proceso C++ detenido'));}
  child.on('error',fail);child.on('exit',fail);child.stdin.on('error',fail);
  createInterface({input:child.stdout,crlfDelay:Infinity}).on('line',line=>queue.shift()?.resolve(line));
  return (method,input)=>new Promise((resolve,reject)=>{
    if(dead)return reject(Error('Reinicia el auditor'));
    queue.push({resolve,reject});
    child.stdin.write(JSON.stringify({method,input})+'\n');
  });
}
const audit=engine();
let host;
const app=createServer(async(req,res)=>{
  const end=(code,body='',type='text/plain')=>{
    res.writeHead(code,{'Content-Type':type,'Cache-Control':'no-store','X-Content-Type-Options':'nosniff','X-Frame-Options':'DENY'});res.end(body);
  };
  try{
    if(req.headers.host!==host)return end(403);
    const path=req.url==='/'?'index.html':req.url.slice(1);
    if(req.method==='POST'&&path.startsWith('api/')&&methods.has(path.slice(4))){
      if(req.headers.origin!=='http://'+host||req.headers['content-type']!=='application/json')return end(403);
      let raw='';req.setEncoding('utf8');for await(const chunk of req)raw+=chunk;
      return end(200,await audit(path.slice(4),raw),'application/json');
    }
    if(req.method!=='GET'||!files.has(path))return end(404);
    const ext=path.split('.').pop();
    let body=await readFile(root+path);
    if(ext==='html')body=body.toString().replace('<head>','<head><meta name="auditor-native" content="local">');
    end(200,body,({html:'text/html; charset=utf-8',json:'application/json',js:'text/javascript',wasm:'application/wasm'})[ext]);
  }catch(e){console.error(e.message);end(e.code==='ENOENT'?404:500);}
});
app.listen(0,'127.0.0.1',()=>{host='127.0.0.1:'+app.address().port;console.log('http://'+host+'/');});
