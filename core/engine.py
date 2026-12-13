"""EXPERIMENT. Arranque desde la raíz con la biblioteca estándar de Python.

python3 engine.py             construye y sirve la aplicación en localhost
python3 engine.py --web       prepara site/ para publicación
python3 engine.py --native    construye los componentes nativos
python3 engine.py --all       construye ambos destinos y sirve la web
python3 engine.py --list      inventario sin ejecutar ni modificar el proyecto

Cada componente puede ofrecer build_native.sh y/o build_wasm.sh en su
directorio. Los scripts se ejecutan desde la raíz. Los documentos se
inventarían como recursos y nunca se interpretan como instrucciones.
"""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer

ROOT = Path(__file__).resolve().parent
SKIP = {'build','site','dist','target','node_modules','__pycache__','venv'}
PUBLIC = {'.html','.css','.js','.mjs','.wasm','.svg','.png','.webp','.jpg',
          '.jpeg','.ico','.woff','.woff2','.ttf','.webmanifest','.gif','.avif'}
DOC = {'.md','.pdf','.txt','.rst','.odt','.docx'}

def inventory():
    for base, dirs, names in os.walk(ROOT):
        folder = Path(base)
        dirs[:] = sorted(d for d in dirs if not d.startswith('.') and d not in SKIP
                         and not (folder/d).is_symlink())
        for name in sorted(names):
            f = folder/name
            if not name.startswith('.') and f.is_file() and not f.is_symlink():
                yield f.relative_to(ROOT)

def kind(f):
    if f.name in ('build_native.sh','build_wasm.sh'):
        return 'compilación'
    if f.suffix.lower() in DOC:
        return 'documento'
    if f.suffix.lower() in PUBLIC:
        return 'recurso'
    return 'archivo'

def run(*args, cwd=ROOT):
    print('→', *args, flush=True)
    subprocess.run(list(map(str,args)), cwd=cwd, check=True)

def components(files):
    # Las pruebas y documentos no son puntos de entrada.
    return sorted({Path(*p.parts[:2]) for p in files
                   if p.parts[0]=='modules' and len(p.parts)>2})

def hooks(files, target):
    name = 'build_'+target+'.sh'
    for directory in [Path('core'), *components(files)]:
        script = directory/name
        if script in files:
            yield script
        elif target=='native' and any(p.parent==directory and p.match('*_motor.cpp') for p in files):
            continue
        elif directory != Path('core') and any(
                p.is_relative_to(directory) and p.suffix in ('.cpp','.rs','.c','.cc')
                for p in files):
            raise RuntimeError(f'Falta la entrada de compilación {script}')

def native(files):
    scripts = list(hooks(files,'native'))
    out = ROOT/'build'
    out.mkdir(exist_ok=True)
    if Path('core/build_native.sh') not in scripts:
        for src in sorted(files):
            if src.parent==Path('core') and src.suffix=='.rs':
                run(os.getenv('RUSTC','rustc'),'--edition=2021','-O','--crate-type=rlib',
                    src,'-o',out/('lib'+src.stem+'.rlib'))
    for script in scripts:
        run('bash',script)
    for src in sorted(files):
        if (src.parent not in components(files) or not src.match('*_motor.cpp')
                or src.parent/'build_native.sh' in scripts):
            continue
        name = src.stem[:-6]
        flags = ['-shared','-fPIC']
        lib = 'lib'+name+'.so'
        libs = ['-lgmpxx','-lgmp']
        if sys.platform=='darwin':
            gmp = Path(subprocess.check_output(['brew','--prefix','gmp'],text=True).strip())
            flags = ['-dynamiclib','-I'+str(gmp/'include')]
            libs = [gmp/'lib/libgmpxx.a',gmp/'lib/libgmp.a']
            lib = 'lib'+name+'.dylib'
        elif os.name=='nt' or sys.platform=='msys':
            flags = ['-shared','-Wl,--export-all-symbols,--out-implib,build/lib'+name+'.dll.a']
            lib = name+'.dll'
        run(os.getenv('CXX','g++'),'-std=c++23','-O2',*flags,src,*libs,'-o',out/lib)

def public(f):
    if f.name in ('core_import.js','server.mjs'):
        return False
    if f.parts[0] in ('assets','public','docs','static'):
        return f.suffix.lower() in PUBLIC | DOC | {'.json'}
    return (len(f.parts)==1 or f.parts[0] in ('modules','core')) and f.suffix.lower() in PUBLIC

# El HTML de salida nace bloqueado. Las mismas instancias atienden la interfaz.
GATE = r"""<style id="engine-lock">body>*:not(#engine-state){display:none!important}</style>
<script>
(() => {
 let closed=false;
 const workers=new Map();
 function stop(reason){
   if(closed)return;
   closed=true;
   for(const w of workers.values())w.terminate();
   const show=()=>{
     document.body.inert=true;
     const error=document.createElement('pre');
     error.id='engine-state';
     error.style.cssText='white-space:pre-wrap;color:#dc4949;background:white;padding:1rem';
     error.textContent='EXPERIMENT bloqueado · '+reason;
     document.body.replaceChildren(error);
   };
   if(document.readyState==='loading') document.addEventListener('DOMContentLoaded',show);
   else show();
 }
 window.addEventListener('error',e=>{
   if(e.target instanceof HTMLScriptElement && e.target.src.startsWith(location.origin+'/'))
     stop(e.target.src);
   else if(e.message && (!e.filename||e.filename.startsWith(location.origin+'/')))stop(e.message);
 },true);
 window.engineWorker=path=>{
   if(closed||!workers.has(path))throw Error('Motor no disponible '+path);
   return workers.get(path);
 };
 function start(path,request,accept){
   return new Promise((resolve,reject)=>{
     const w=new Worker(path);
     workers.set(path,w);
     w.addEventListener('error',e=>stop(path+' · '+(e.message||'error de carga')));
     w.addEventListener('messageerror',()=>stop(path+' · respuesta ilegible'));
     w.addEventListener('message',event=>{
       const d=event.data;
       if(d?.error){stop(path+' · '+d.error);return;}
       if(d?.id!==-1)return;
       event.stopImmediatePropagation();
       try{
         if(!accept(d))throw Error(d.result?.error||'respuesta de arranque inválida');
         resolve();
       }catch(e){reject(path+' · '+e.message);}
     });
     w.postMessage({id:-1,...request});
   });
 }
 Promise.all([
   start('modules/auditor/worker.js',{method:'identidad_numero',input:'2'},
         d=>JSON.parse(d.output).N_str==='2'),
   start('modules/T_TAC/ttac_graphics.js',{L:'1',B:'1',G:1,p:'2',mode:'st'},
         d=>d.result?.ok===true && d.result.cells?.length===1),
   new Promise(resolve=>window.addEventListener('load',resolve,{once:true}))
 ]).then(()=>{
    if(closed)return;
    if(typeof window.auditorBridge!=='function')throw Error('Puente del auditor ausente');
    document.getElementById('engine-state').remove();
    document.getElementById('engine-lock').remove();
    document.body.inert=false;
 }).catch(stop);
})();
</script>"""

def protect(site):
    html = site/'index.html'
    page = html.read_text(encoding='utf8')
    if '<head>' not in page or '<body>' not in page:
        raise RuntimeError('No se pudo instalar el bloqueo de arranque en index.html')
    for script, worker in [('modules/auditor/bridge.js','modules/auditor/worker.js'),
                           ('modules/T_TAC/ttac_graphics.js','modules/T_TAC/ttac_graphics.js')]:
        js = site/script
        source = js.read_text(encoding='utf8')
        old = f"new Worker('{worker}')"
        if script not in page or source.count(old)!=1:
            raise RuntimeError(f'Contrato de arranque no reconocido en {script}')
        js.write_text(source.replace(old,f"window.engineWorker('{worker}')"),encoding='utf8')
        run('node','--check',js)
    html.write_text(page.replace('<head>','<head><meta charset="utf-8">'+GATE,1).replace(
        '<body>','<body inert><div id="engine-state">EXPERIMENT · Iniciando…</div>',1),
        encoding='utf8')

def validate(site):
    required = ['index.html','modules/auditor/worker.js','modules/auditor/bridge.js',
                'modules/auditor/core_pinza.wasm','modules/auditor/auditor_wasm.js',
                'modules/auditor/auditor_wasm.wasm','modules/T_TAC/ttac_graphics.js',
                'modules/T_TAC/ttac_bridge.js','modules/T_TAC/ttac_bridge.wasm']
    for p in required:
        if not (site/p).is_file() or not (site/p).stat().st_size:
            raise RuntimeError(f'Recurso ausente o vacío en site/{p}')
    for wasm in site.rglob('*.wasm'):
        with wasm.open('rb') as stream:
            if stream.read(8)!=b'\0asm\x01\0\0\0':
                raise RuntimeError(f'WebAssembly inválido en {wasm}')
        if wasm.name=='core_pinza.wasm':
            run('node','-e',"""const m=new WebAssembly.Module(require('fs').readFileSync(process.argv[1]));
if(typeof new WebAssembly.Instance(m,{}).exports.core_pinza_segmento!=='function')
throw Error('CORE no exporta core_pinza_segmento');""",wasm)

def web(files):
    scripts = list(hooks(files,'wasm'))
    if not scripts:
        raise RuntimeError('No se encontró ningún build_wasm.sh en core/ o modules/')
    dest = ROOT/'site'
    if dest.is_symlink() or (dest.exists() and not dest.is_dir()):
        raise RuntimeError('site/ debe ser un directorio de salida local')
    with tempfile.TemporaryDirectory(dir=ROOT,prefix='.engine-') as temp:
        temp = Path(temp)
        work, stage = temp/'src', temp/'site'
        stage.mkdir()
        for p in files:
            if p.parts[0]=='tests' or p.suffix=='.wasm':
                continue
            (work/p).parent.mkdir(parents=True,exist_ok=True)
            shutil.copy2(ROOT/p,work/p)
        for script in scripts:
            run('bash',script,cwd=work)
        for src in work.rglob('*'):
            p = src.relative_to(work)
            if (not src.is_file() or src.is_symlink() or not public(p)
                    or any(k.startswith('.') for k in p.parts)):
                continue
            (stage/p).parent.mkdir(parents=True,exist_ok=True)
            shutil.copy2(src,stage/p)
        validate(stage)
        protect(stage)
        (stage/'.nojekyll').touch()
        # Conservar archivos del usuario si site/ ya existía.
        if dest.exists():
            if any(dest.iterdir()) and not ((dest/'index.html').is_file() and 'id="engine-lock"' in (dest/'index.html').read_text(encoding='utf8')):
                raise RuntimeError('site/ contiene archivos sin identificar. Se conserva intacto.')
            dest.rename(temp/'old')
        try:
            stage.rename(dest)
        except BaseException:
            if (temp/'old').exists():
                (temp/'old').rename(dest)
            raise
    print('Aplicación preparada en',dest)

def main():
    parser = argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    modes = parser.add_mutually_exclusive_group()
    for mode in ('list','native','web','all'):
        modes.add_argument('--'+mode,action='store_true')
    parser.add_argument('--port',type=int,default=8000)
    opt = parser.parse_args()
    files = set(inventory())
    if opt.list:
        for p in sorted(files):
            print(f'{kind(p):13} {p}')
        return
    if not any(p.parts[0]=='core' for p in files) or not components(files):
        raise RuntimeError('Se requieren core/ y modules/ junto a engine.py')
    for rel in ('core/administrador_responsabilidades.rs','modules/auditor/arithmetic.cpp',
                'modules/T_TAC/ttac_motor.cpp'):
        if Path(rel) not in files:
            raise RuntimeError(f'Falta {rel}')
    rust = (ROOT/'core/administrador_responsabilidades.rs').read_text(encoding='utf8')
    if 'fn core_pinza_segmento(' not in rust:
        raise RuntimeError('CORE no declara core_pinza_segmento. Arranque bloqueado.')
    if opt.native or opt.all:
        native(files)
    if opt.native:
        return
    web(files)
    if not opt.web:
        handler = partial(SimpleHTTPRequestHandler,directory=str(ROOT/'site'))
        with ThreadingHTTPServer(('127.0.0.1',opt.port),handler) as http:
            print(f'http://127.0.0.1:{http.server_port}/',flush=True)
            http.serve_forever()

if __name__=='__main__':
    try:
        main()
    except KeyboardInterrupt:
        pass
    except (OSError,RuntimeError,subprocess.CalledProcessError) as error:
        sys.exit(f'EXPERIMENT · {error}')
