#[path = "../../core/administrador_responsabilidades.rs"]
mod aarc;
mod observation;
use aarc::*;
use std::{collections::{BTreeMap,BTreeSet},fs::{self,File,OpenOptions},io::Write,path::{Path,PathBuf},process::Command};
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
    Ok(ObjetoFisico{identidad:"runner".into(),denominacion:"Linux experimental cooperative model".into(),capacidades:BTreeSet::from(["auditor-real".into()]),disponible:BTreeMap::from([("bytes".into(),ram), ("disk_bytes".into(),disk(path)?), ("cpu".into(),u64::try_from(paralelismo_observado().ok_or("cpu unknown")?).map_err(err)?)])})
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

struct Audit { dir:PathBuf, exe:PathBuf, mode:String, bits:u64, seen:Option<PathBuf> }
impl Audit {
 fn stages(&self)->&[&str] {if self.mode=="root" {&["construct","sqrt","lower","upper"]} else {&["construct","compute"]}}
 fn identity(&self)->String {format!("auditor-real-v4:{}:{}",self.mode,self.bits)}
 fn state(&self, frontier:u128, reference:String)->EstadoContinuo {EstadoContinuo{identidad:self.identity(),contrato:"auditor-real-v4".into(),total:self.stages().len() as u128,frontera:frontier,referencia:reference,coste:0}}
 fn receipt(&self,f:u128)->PathBuf {self.dir.join(format!("checkpoint-{f}"))}
 fn demand(&self,stage:&str,next:u128)->Result<BTreeMap<String,u64>,E>{
  // The adapter invents no frontier: the instrument declares its own verifiable
  // demand (`ext BITS MODE STAGE --demand`, derived from real limb sizes). It is
  // a lower bound of resident operands, not a certified RSS bound. The only term
  // added here is the exact byte length of the receipt this adapter will write.
  let o=Command::new(&self.exe).arg(self.bits.to_string()).arg(&self.mode).arg(stage).arg("--demand").output().map_err(err)?;
  if !o.status.success(){return Err(format!("instrument declares no demand for stage {stage}: {}",o.status))}
  let mut d=BTreeMap::new();
  for l in String::from_utf8(o.stdout).map_err(err)?.lines(){let (k,v)=l.split_once('=').ok_or("demand line")?;if d.insert(k.to_string(),v.parse::<u64>().map_err(err)?).is_some(){return Err("duplicate demand key".into())}}
  if !["bytes","disk_bytes","cpu"].iter().all(|k|d.contains_key(*k)) || d.len()!=3 {return Err("incomplete demand declaration".into())}
  let receipt=u64::try_from(format!("{}:{next}",self.identity()).len()).map_err(err)?;
  let disk=d.get_mut("disk_bytes").ok_or("disk_bytes")?;*disk=disk.checked_add(receipt).ok_or("overflow")?;
  // Observed physical peak of this same stage in a smaller case of this run, scaled
  // proportionally to this magnitude. An extrapolation from a measurement, not a
  // certified bound; it only ever raises the declared lower bound.
  if let Some((pb,pp))=self.observed(stage){ if pb>0 && u128::from(self.bits)>=pb {
   let proj=pp.checked_mul(u128::from(self.bits)).ok_or("overflow")?.div_ceil(pb);
   let proj=u64::try_from(proj).map_err(err)?;
   let b=d.get_mut("bytes").ok_or("bytes")?;
   println!("OBSERVED_PEAK_PROJECTION stage={stage} from_bits={pb} peak_bytes={pp} projected_bytes={proj} declared_bytes={b}");
   if proj>*b {*b=proj}
  }}
  Ok(d)
 }
 fn seen_file(&self,stage:&str)->Option<PathBuf>{self.seen.as_ref().map(|p|p.join(format!("{}-{stage}",self.mode)))}
 fn observed(&self,stage:&str)->Option<(u128,u128)>{let t=fs::read_to_string(self.seen_file(stage)?).ok()?;let mut w=t.split_whitespace();Some((w.next()?.parse().ok()?,w.next()?.parse().ok()?))}
 fn record(&self,stage:&str,peak:u128)->Result<(),E>{
  let Some(f)=self.seen_file(stage) else {return Ok(())};
  if self.observed(stage).is_some_and(|(b,_)|b>u128::from(self.bits)){return Ok(())}
  let tmp=f.with_extension("tmp");fs::write(&tmp,format!("{} {peak}",self.bits)).map_err(err)?;fs::rename(tmp,f).map_err(err)
 }
}
impl ContratoContinuidad for Audit {
 type Parcial=();
 fn validar_estado(&self,s:&EstadoContinuo)->Result<(),E>{if *s!=self.state(s.frontera,s.referencia.clone()) || s.frontera>s.total {return Err("invalid state".into())} Ok(())}
 fn recuperar(&self,r:&str)->Result<EstadoContinuo,E>{
  let p=Path::new(r); let f:u128=p.file_name().and_then(|x|x.to_str()).and_then(|x|x.strip_prefix("checkpoint-")).ok_or("checkpoint name")?.parse().map_err(err)?;
  if f==0 || f>self.stages().len() as u128 || p!=self.receipt(f) || fs::read_to_string(p).map_err(err)?!=format!("{}:{f}",self.identity()){return Err("invalid checkpoint".into())}
  for name in ["n.raw","r.raw"] {if name=="r.raw" && (self.mode!="root" || f<2){continue} if !self.dir.join(name).is_file(){return Err("missing payload".into())}}
  println!("RECOVERED frontier={f}"); Ok(self.state(f,r.into()))
 }
 fn segmentos<'a>(&'a self,s:&'a EstadoContinuo,objects:&'a [ObjetoFisico])->Box<dyn Iterator<Item=Result<SegmentoContinuo,E>>+'a>{
  let result:Result<Option<SegmentoContinuo>,E>=(||{let o=objects.first().ok_or("no executor")?;let stage=*self.stages().get(s.frontera as usize).ok_or("stage")?;let provider:CantidadesU128=self.demand(stage,s.frontera+1)?.into_iter().map(|(k,v)|(k,u128::from(v))).collect();
  // T-CCAC-15 self-administration: the administrator's own observed resident memory is added, not assumed.
  let admin:CantidadesU128=BTreeMap::from([("bytes".to_string(),observation::own_resident()?)]);
  let total=demanda_total_administrativa(&admin,&provider).map_err(err)?;
  let demand:BTreeMap<String,u64>=total.iter().map(|(k,v)|u64::try_from(*v).map(|x|(k.clone(),x)).map_err(err)).collect::<Result<_,_>>()?;
  let cap=o.disponible.iter().map(|(k,v)|(k.clone(),u128::from(*v))).collect();
  let model=total.iter().map(|(k,v)| (k.clone(),DemandaLineal{fijo:0,por_unidad:*v})).collect();
  let n=cap_dinamica_determinada(&cap,&model,1).ok_or("capacity unknown")?;println!("TCCAC stage={stage} admissible={n} demand_declared_or_projected_not_certified_bound={demand:?}");
  if n==0{return Ok(None)} Ok(Some(SegmentoContinuo{magnitud:1,variante:Variante{identidad:stage.into(),objeto:o.identidad.clone(),requiere:BTreeSet::from(["auditor-real".into()]),demanda:demand,coste:0}}))})();Box::new(result.transpose().into_iter())
 }
 fn ejecutar(&mut self,s:&EstadoContinuo,seg:&SegmentoContinuo)->Result<(),E>{let stage=self.stages()[s.frontera as usize];if seg.variante.identidad!=stage{return Err("stage mismatch".into())} let tf=self.dir.join("time.out");let status=Command::new("/usr/bin/time").arg("-o").arg(&tf).args(["-f","elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x"]).arg(&self.exe).arg(self.bits.to_string()).arg(&self.mode).arg(stage).arg(&self.dir).status().map_err(err)?;
  let t=fs::read_to_string(&tf).unwrap_or_default();print!("{t}");
  if !status.success(){return Err(format!("auditor stage {stage} failed: {status}"))}
  let kib:u128=t.split("RSS_KiB=").nth(1).and_then(|x|x.split_whitespace().next()).and_then(|x|x.parse().ok()).ok_or("peak RSS not measured")?;
  self.record(stage,kib.checked_mul(1024).ok_or("overflow")?)}
 fn consolidar_y_congelar(&mut self,_:&EstadoContinuo,seg:&SegmentoContinuo,_:(),next:&EstadoContinuo)->Result<String,E>{
  let name=match seg.variante.identidad.as_str(){"construct"=>Some("n"),"sqrt"=>Some("r"),_=>None};
  if let Some(n)=name {let tmp=self.dir.join(format!("{n}.tmp"));File::open(&tmp).and_then(|f|f.sync_all()).map_err(err)?;fs::rename(tmp,self.dir.join(format!("{n}.raw"))).map_err(err)?;sync_dir(&self.dir)?;}
  let tmp=self.dir.join("receipt.tmp");let mut f=OpenOptions::new().create_new(true).write(true).open(&tmp).map_err(err)?;write!(f,"{}:{}",self.identity(),next.frontera).map_err(err)?;f.sync_all().map_err(err)?;drop(f);let p=self.receipt(next.frontera);fs::rename(tmp,&p).map_err(err)?;sync_dir(&self.dir)?;println!("COMMITTED frontier={}",next.frontera);p.to_str().map(str::to_owned).ok_or("path".into())}
 fn liberar_temporales(&mut self)->Result<(),E>{for n in ["receipt.tmp","n.tmp","r.tmp","time.out"]{let p=self.dir.join(n);if p.exists(){fs::remove_file(p).map_err(err)?;}}println!("TEMPORARIES_DROPPED");Ok(())}
}
fn main()->Result<(),E>{let mut a=std::env::args().skip(1);let exe=PathBuf::from(a.next().ok_or("exe")?);let dir=PathBuf::from(a.next().ok_or("dir")?);let mode=a.next().ok_or("mode")?;let bits:u64=a.next().ok_or("bits")?.parse().map_err(err)?;if bits<2{return Err("bits".into())}
let seen=a.next().map(PathBuf::from);if let Some(p)=&seen{fs::create_dir_all(p).map_err(err)?}
fs::create_dir_all(&dir).map_err(err)?;let mut audit=Audit{dir:dir.clone(),exe,mode,bits,seen};let mut resources=Resources{dir,held:false};audit.liberar_temporales()?;let mut initial=audit.state(0,String::new());for f in (1..=initial.total).rev(){let p=audit.receipt(f);if p.exists(){initial=recuperar_estado_continuo(&audit,&audit.state(f,p.to_str().ok_or("path")?.into()))?;break;}}
match tccac_completar(&mut audit,&mut resources,initial){ResultadoContinuo::Completado(s)=>{println!("COMPLETED_REAL {:?}",s);Ok(())},ResultadoContinuo::Suspendido(s)=>Err(format!("SUSPENDED frontier={}",s.frontera)),ResultadoContinuo::Interrumpido{estado,causa}=>Err(format!("INTERRUPTED frontier={} checkpoint={} cause={causa}",estado.frontera,estado.referencia))} }

