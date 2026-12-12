// ╔══════════════════════════════════════════════════════════════╗
// ║ 01. EXACT SPECIALIZED ROOT / RAIZ ESPECIALIZADA EXACTA       ║
// ╚══════════════════════════════════════════════════════════════╝
// For b=2k, (2^k-1)^2 <= 2^b-1 < (2^k)^2.
// The root is k one-bits. Store complete bytes, then a partial byte
// if necessary (low bits set, little endian). This is a specialized
// representation experiment, NOT a general GMP square-root benchmark.
#[path = "../../core/administrador_responsabilidades.rs"]
mod aarc;
mod observation;
use aarc::*;
use std::{collections::{BTreeMap,BTreeSet},fs::{self,File,OpenOptions},io::{Read,Write},path::{Path,PathBuf},process::Command};
type E = String;
fn err(e: impl std::fmt::Display)->E { e.to_string() }
fn disk(path:&Path)->Result<u64,E>{
    let o=Command::new("df").arg("-B1").arg("--output=avail").arg(path).output().map_err(err)?;
    if !o.status.success(){return Err("df failed".into())}
    String::from_utf8(o.stdout).map_err(err)?.lines().last().ok_or("df empty")?.trim().parse().map_err(err)
}
fn sync_dir(p:&Path)->Result<(),E>{File::open(p).and_then(|f|f.sync_all()).map_err(err)}
fn object(path:&Path)->Result<ObjetoFisico,E>{
    let mut ram=observation::capacity()?;
    // Optional explicit experimental grant, never a domain limit.
    if let Some(value)=std::env::var_os("SPARTACO_TEST_RAM_GRANT") {
        ram=ram.min(value.to_str().ok_or("invalid grant")?.parse::<u64>().map_err(err)?);
    }
    Ok(ObjetoFisico{identidad:"runner".into(),denominacion:"Linux experimental cooperative model".into(),capacidades:BTreeSet::from(["root-even-stream".into()]),disponible:BTreeMap::from([("bytes".into(),ram), ("disk_bytes".into(),disk(path)?), ("cpu".into(),u64::try_from(paralelismo_observado().ok_or("cpu unknown")?).map_err(err)?)])})
}
// ╔══════════════════════════════════════════════════════════════╗
// ║ 02. COOPERATIVE PERMIT / PERMISO COOPERATIVO                 ║
// ╚══════════════════════════════════════════════════════════════╝
// Exclusive inside this serial experiment only; not a kernel reservation.
struct Resources{dir:PathBuf,held:bool}
impl RecursosContinuos for Resources{
    type Permiso=();
    fn observar(&mut self)->Result<Vec<ObjetoFisico>,E>{Ok(vec![object(&self.dir)?])}
    fn admitir(&mut self,v:&Variante)->Result<Option<()>,E>{
        let o=object(&self.dir)?;
        if self.held || v.objeto!=o.identidad || !v.requiere.is_subset(&o.capacidades) || !v.demanda.iter().all(|(k,d)|o.disponible.get(k).is_some_and(|c|d<=c)){return Ok(None)}
        self.held=true; println!("ADMITTED {:?}",v.demanda); Ok(Some(()))
    }
    fn liberar(&mut self,_:())->Result<(),((),E)>{self.held=false;println!("PERMIT_RELEASED");Ok(())}
    fn retener(&mut self,_:()){self.held=true;}
}
// ╔══════════════════════════════════════════════════════════════╗
// ║ 03. DURABLE PREFIX / PREFIJO DURABLE                         ║
// ╚══════════════════════════════════════════════════════════════╝
// Each segment is an immutable file; checkpoint records the chain.
// No large payload is restored into the administrator.
struct Root{dir:PathBuf,bits:u128, pending:Option<PathBuf>}
impl Root{
    fn total(&self)->u128{let k=self.bits/2;k/8+u128::from(k%8!=0)}
    fn identity(&self)->String{format!("root-even-{}",self.bits)}
    fn checkpoint(&self,n:u128)->PathBuf{self.dir.join(format!("checkpoint-{n}"))}
    fn payload(&self,start:u128,end:u128)->PathBuf{self.dir.join(format!("root-{start}-{end}.bin"))}
    fn last_byte(&self)->u8{let r=self.bits/2%8;if r==0{255}else{((1u16<<r)-1) as u8}}
    fn read_checkpoint(&self,p:&Path)->Result<(u128,u128),E>{
        let s=fs::read_to_string(p).map_err(err)?;let mut it=s.split_whitespace();
        if it.next()!=Some("root-even-v1") || it.next()!=Some(self.identity().as_str()){return Err("checkpoint identity".into())}
        let start=it.next().ok_or("start")?.parse::<u128>().map_err(err)?;
        let end=it.next().ok_or("end")?.parse::<u128>().map_err(err)?;
        if it.next().is_some()||start>=end||end>self.total()||p!=self.checkpoint(end){return Err("checkpoint range".into())}
        Ok((start,end))
    }
    fn verify_payload(&self,start:u128,end:u128)->Result<(),E>{
        let mut f=File::open(self.payload(start,end)).map_err(err)?;
        if u128::from(f.metadata().map_err(err)?.len())!=end-start{return Err("payload length".into())}
        // Buffer size is the actual filesystem preferred I/O block size.
        use std::os::unix::fs::MetadataExt;
        let size=usize::try_from(f.metadata().map_err(err)?.blksize()).map_err(err)?;
        if size==0{return Err("unknown I/O block".into())}
        let mut buf=vec![0u8;size];let mut pos=start;
        loop{let n=f.read(&mut buf).map_err(err)?;if n==0{break}for &v in &buf[..n]{pos+=1;let expected=if pos==self.total(){self.last_byte()}else{255};if v!=expected{return Err("payload mismatch".into())}}}
        if pos!=end{return Err("payload coverage".into())} Ok(())
    }
}
impl ContratoContinuidad for Root{
    type Parcial=(u128,u128);
    fn validar_estado(&self,s:&EstadoContinuo)->Result<(),E>{
        if s.identidad!=self.identity()||s.contrato!="root-even-v1"||s.total!=self.total()||s.frontera>s.total||s.coste!=0{return Err("state mismatch".into())} Ok(())
    }
    fn recuperar(&self,reference:&str)->Result<EstadoContinuo,E>{
        let (_,end)=self.read_checkpoint(Path::new(reference))?;
        let mut cursor=end;
        while cursor>0{let (start,stop)=self.read_checkpoint(&self.checkpoint(cursor))?;if stop!=cursor{return Err("chain gap".into())} self.verify_payload(start,stop)?;cursor=start;}
        println!("RECOVERED frontier_bytes={end}");
        Ok(EstadoContinuo{identidad:self.identity(),contrato:"root-even-v1".into(),total:self.total(),frontera:end,referencia:reference.into(),coste:0})
    }
    fn segmentos<'a>(&'a self,s:&'a EstadoContinuo,objects:&'a [ObjetoFisico])->Box<dyn Iterator<Item=Result<SegmentoContinuo,E>>+'a>{
        let result: Result<Option<SegmentoContinuo>,E>=(||{
            let o=objects.first().ok_or("no executor")?;
            let cap=o.disponible.iter().map(|(k,v)|(k.clone(),u128::from(*v))).collect();
            // One byte of materialized payload per unit, plus fixed I/O block.
            // This models explicit payload, not a certified total RSS bound.
            use std::os::unix::fs::MetadataExt;
            let block=u128::from(fs::metadata(&self.dir).map_err(err)?.blksize());
            if block==0{return Err("unknown I/O block".into())}
            let model=BTreeMap::from([("bytes".into(),DemandaLineal{fijo:block,por_unidad:1}), ("disk_bytes".into(),DemandaLineal{fijo:block,por_unidad:1}), ("cpu".into(),DemandaLineal{fijo:1,por_unidad:0})]);
            let n=cap_dinamica_determinada(&cap,&model,s.total-s.frontera).ok_or("unknown capacity")?;
            println!("TCCAC frontier={} remaining={} admissible={} model=payload_not_RSS_bound",s.frontera,s.total-s.frontera,n);
            if n==0{return Ok(None)}
            let mut demand=BTreeMap::new();for(k,d)in model{demand.insert(k,u64::try_from(d.demanda(n).ok_or("demand overflow")?).map_err(err)?);}
            Ok(Some(SegmentoContinuo{magnitud:n,variante:Variante{identidad:"materialize-root-prefix".into(),objeto:o.identidad.clone(),requiere:BTreeSet::from(["root-even-stream".into()]),demanda:demand,coste:0}}))
        })();
        Box::new(result.transpose().into_iter())
    }
    fn ejecutar(&mut self,s:&EstadoContinuo,seg:&SegmentoContinuo)->Result<Self::Parcial,E>{
        let end=s.frontera.checked_add(seg.magnitud).ok_or("frontier overflow")?;
        let path=self.payload(s.frontera,end);let tmp=path.with_extension("tmp");if tmp.exists(){fs::remove_file(&tmp).map_err(err)?;}self.pending=Some(tmp.clone());
        let n=usize::try_from(seg.magnitud).map_err(err)?;let mut data:Vec<u8>=Vec::new();data.try_reserve_exact(n).map_err(err)?;data.resize(n,255);
        if end==self.total(){*data.last_mut().ok_or("empty segment")?=self.last_byte();}
        let mut f=OpenOptions::new().write(true).create_new(true).open(&tmp).map_err(err)?;f.write_all(&data).and_then(|_|f.sync_all()).map_err(err)?;drop(f);drop(data);
        fs::rename(&tmp,&path).map_err(err)?;self.pending=None;sync_dir(&self.dir)?;
        println!("EXECUTED start={} end={end}",s.frontera);Ok((s.frontera,end))
    }
    fn consolidar_y_congelar(&mut self,_:&EstadoContinuo,_:&SegmentoContinuo,p:Self::Parcial,next:&EstadoContinuo)->Result<String,E>{
        if p.1!=next.frontera{return Err("commit mismatch".into())}self.verify_payload(p.0,p.1)?;
        let path=self.checkpoint(p.1);let tmp=path.with_extension("tmp");if tmp.exists(){fs::remove_file(&tmp).map_err(err)?;}self.pending=Some(tmp.clone());
        let mut f=OpenOptions::new().write(true).create_new(true).open(&tmp).map_err(err)?;writeln!(f,"root-even-v1 {} {} {}",self.identity(),p.0,p.1).and_then(|_|f.sync_all()).map_err(err)?;drop(f);fs::rename(&tmp,&path).map_err(err)?;self.pending=None;sync_dir(&self.dir)?;
        println!("COMMITTED frontier_bytes={}",p.1);path.to_str().map(str::to_owned).ok_or("non UTF8 path".into())
    }
    fn liberar_temporales(&mut self)->Result<(),E>{if let Some(p)=self.pending.as_ref(){if p.exists(){fs::remove_file(p).map_err(err)?;}self.pending=None;}println!("TEMPORARIES_DROPPED");Ok(())}
}
fn main()->Result<(),E>{
    let mut args=std::env::args().skip(1);let base=PathBuf::from(args.next().ok_or("output directory")?);
    for arg in args{let bits=arg.parse::<u128>().map_err(err)?;if bits<2||bits%2!=0{return Err("specialized root requires positive even b >= 2".into())}
        let dir=base.join(format!("root-{bits}"));fs::create_dir_all(&dir).map_err(err)?;
        let mut root=Root{dir:dir.clone(),bits,pending:None};let mut resources=Resources{dir:dir.clone(),held:false};
        let mut state=EstadoContinuo{identidad:root.identity(),contrato:"root-even-v1".into(),total:root.total(),frontera:0,referencia:String::new(),coste:0};
        let mut latest=0;for entry in fs::read_dir(&dir).map_err(err)?{let entry=entry.map_err(err)?;if let Some(n)=entry.file_name().to_str().and_then(|s|s.strip_prefix("checkpoint-")).and_then(|s|s.parse::<u128>().ok()){latest=latest.max(n);}}
        if latest>0{state=root.recuperar(root.checkpoint(latest).to_str().ok_or("path")?)?;}
        match tccac_completar(&mut root,&mut resources,state){
            ResultadoContinuo::Completado(s)=>println!("COMPLETED_SPECIALIZED bits={bits} root_bits={} bytes={} checkpoint={}",bits/2,s.frontera,s.referencia),
            ResultadoContinuo::Suspendido(s)=>{println!("SUSPENDED bits={bits} frontier={} checkpoint={}",s.frontera,s.referencia);return Err("incomplete physical model".into())},
            ResultadoContinuo::Interrumpido{estado,causa}=>return Err(format!("INTERRUPTED bits={bits} frontier={} checkpoint={} cause={causa}",estado.frontera,estado.referencia)),
        }
    }Ok(())
}
