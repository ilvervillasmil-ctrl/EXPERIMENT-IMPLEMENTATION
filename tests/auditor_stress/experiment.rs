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
    let ram=observation::capacity()?;
    // R-02/R-06 eliminados: sin límite artificial de RAM por variable de entorno
    Ok(ObjetoFisico{
        identidad:"runner".into(),
        denominacion:"Linux experimental cooperative model".into(),
        capacidades:BTreeSet::from(["auditor-real".into()]),
        disponible:BTreeMap::from([
            ("bytes".into(),ram), 
            ("disk_bytes".into(),disk(path)?), 
            ("cpu".into(),u64::try_from(paralelismo_observado().ok_or("cpu unknown")?).map_err(err)?)
        ])
    })
}

// ╔══════════════════════════════════════════════════════════════╗
// ║ 02. COOPERATIVE PERMIT / PERMISO COOPERATIVO                 ║
// ╚══════════════════════════════════════════════════════════════╝
struct Resources{dir:PathBuf,held:bool}
impl RecursosContinuos for Resources{
    type Permiso=();
    fn observar(&mut self)->Result<Vec<ObjetoFisico>,E>{Ok(vec![object(&self.dir)?])}
    fn admitir(&mut self,v:&Variante)->Result<Option<()>,E>{
        let o=object(&self.dir)?;
        if self.held || v.objeto!=o.identidad || !v.requiere.is_subset(&o.capacidades) || !v.demanda.iter().all(|(k,d)|o.disponible.get(k).is_some_and(|c|d<=c)){return Ok(None)}
        self.held=true; println!("ADMITTED {:?}",v.demanda); Ok(Some(()))
    }
    fn liberar(&mut self,_:())->Result<(),E>{self.held=false;println!("PERMIT_RELEASED");Ok(())}
    fn retener(&mut self,_:()){self.held=true;}
}

struct Audit { dir:PathBuf, exe:PathBuf, mode:String, bits:u64 }

impl Audit {
 fn stages(&self)->&[&str] {if self.mode=="root" {&["construct","sqrt","lower","upper"]} else {&["construct","compute"]}}
 fn identity(&self)->String {format!("auditor-real-v6:{}:{}",self.mode,self.bits)}
 
 // EL DOMINIO AHORA ES EL NÚMERO DE BITS MATEMÁTICOS
 fn state(&self, frontier:u128, reference:String)->EstadoContinuo {
     EstadoContinuo{
         identidad:self.identity(),
         contrato:"auditor-real-v6".into(),
         total:u128::from(self.bits), 
         frontera:frontier,
         referencia:reference,
         coste:0
     }
 }
 
 fn receipt(&self,f:u128)->PathBuf {self.dir.join(format!("checkpoint-{f}"))}
 
 // CALCULA LA DEMANDA PARA EL SEGMENTO "n", NO PARA EL TOTAL DE BITS
 fn demand(&self,n:u64,stage:&str)->Result<(u64,u64),E>{
  let n_bytes=n.div_ceil(8); let r_bytes=n.div_ceil(16);
  let ram=match stage {
      "construct"=>n.checked_mul(4).and_then(|x|x.checked_div(5)).and_then(|x|x.checked_add(16*1024*1024)).ok_or("overflow")?,
      "sqrt"=>n_bytes.checked_add(r_bytes).ok_or("overflow")?,
      "lower"=>n_bytes.checked_mul(2).and_then(|x|x.checked_add(r_bytes)).ok_or("overflow")?,
      "upper"=>n_bytes.checked_mul(2).and_then(|x|x.checked_add(r_bytes.checked_mul(2)?)).and_then(|x|x.checked_add(2)).ok_or("overflow")?,
      _=>n_bytes
  };
  let disk=match stage {"construct"=>n_bytes,"sqrt"=>r_bytes,_=>0};
  Ok((ram,disk.checked_add(8192).ok_or("overflow")?))
 }
}

impl ContratoContinuidad for Audit {
 type Parcial=();
 
 fn validar_estado(&self,s:&EstadoContinuo)->Result<(),E>{
     if *s!=self.state(s.frontera,s.referencia.clone()) || s.frontera>s.total {return Err("invalid state".into())} 
     Ok(())
 }
 
 fn recuperar(&self,r:&str)->Result<EstadoContinuo,E>{
  let p=Path::new(r); 
  let f:u128=p.file_name().and_then(|x|x.to_str()).and_then(|x|x.strip_prefix("checkpoint-")).ok_or("checkpoint name")?.parse().map_err(err)?;
  if f==0 || f>self.bits as u128 || p!=self.receipt(f) || fs::read_to_string(p).map_err(err)?!=format!("{}:{f}",self.identity()){return Err("invalid checkpoint".into())}
  for name in ["n.raw","r.raw"] {
      if name=="r.raw" && (self.mode!="root" || f<2){continue} 
      if !self.dir.join(name).is_file(){return Err("missing payload".into())}
  }
  println!("RECOVERED frontier={}",f); 
  Ok(self.state(f,r.into()))
 }
 
 fn segmentos<'a>(&'a self,s:&'a EstadoContinuo,objects:&'a [ObjetoFisico])->Box<dyn Iterator<Item=Result<SegmentoContinuo,E>>+'a>{
  let result:Result<Option<SegmentoContinuo>,E>=(||{
   let o=objects.first().ok_or("no executor")?;
   let cap:CantidadesU128=o.disponible.iter().map(|(k,v)|(k.clone(),u128::from(*v))).collect();
   let pending=s.total.checked_sub(s.frontera).ok_or("frontier")?;
   
   // Busca cuántos BITS se pueden procesar a la vez
   let n=busqueda_binaria_magnitud(pending,|n| {
    if n==0{return true}
    
    let mut max_ram=0u64;
    let mut total_disk=0u64;
    for stage in self.stages() {
        if let Ok((r,d)) = self.demand(n as u64, stage) {
            max_ram=max_ram.max(r);
            total_disk=total_disk.checked_add(d).unwrap_or(u64::MAX);
        } else {
            return false;
        }
    }
    
    // CPU observada real
    let cpu_req = paralelismo_observado().unwrap_or(1) as u64; 
    
    let model=BTreeMap::from([
        ("bytes".into(),DemandaLineal{fijo:u128::from(max_ram),por_unidad:0}),
        ("disk_bytes".into(),DemandaLineal{fijo:u128::from(total_disk),por_unidad:0}),
        ("cpu".into(),DemandaLineal{fijo:u128::from(cpu_req),por_unidad:0})
    ]);
    cap_dinamica_determinada(&cap,&model,pending).is_some_and(|c|c>=n)
   });
   
   println!("TCCAC frontier={} remaining={} admissible={} unit=bit",s.frontera,pending,n);
   if n==0{return Ok(None)}
   
   let mut max_ram=0u64;
   let mut total_disk=0u64;
   for stage in self.stages() {
       let (r,d) = self.demand(n as u64, stage)?;
       max_ram = max_ram.max(r);
       total_disk = total_disk.checked_add(d).ok_or("disk overflow")?;
   }
   
   let cpu_req = paralelismo_observado().unwrap_or(1) as u64;
   
   Ok(Some(SegmentoContinuo{
       magnitud:n,
       variante:Variante{
           identidad:format!("chunk:{}:{}",s.frontera,n),
           objeto:o.identidad.clone(),
           requiere:BTreeSet::from(["auditor-real".into()]),
           demanda:BTreeMap::from([
               ("bytes".into(),max_ram),
               ("disk_bytes".into(),total_disk),
               ("cpu".into(),cpu_req)
           ]),
           coste:0
       }
   }))
  })();
  Box::new(result.transpose().into_iter())
 }
 
 fn ejecutar(&mut self,s:&EstadoContinuo,seg:&SegmentoContinuo)->Result<(),E>{
  let end=s.frontera.checked_add(seg.magnitud).ok_or("frontier overflow")?;
  if end>s.total || seg.magnitud==0 || seg.variante.identidad!=format!("chunk:{}:{}",s.frontera,seg.magnitud){return Err("chunk mismatch".into())}
  
  // Se ejecutan todas las etapas para este "trozo" de bits
  for stage in self.stages() {
   // Se pasa seg.magnitud (el tamaño del trozo) al binario externo, no el total
   let status=Command::new("/usr/bin/time").args(["-f","elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x"]).arg(&self.exe).arg((seg.magnitud as u64).to_string()).arg(&self.mode).arg(stage).arg(&self.dir).status().map_err(err)?;
   if !status.success(){return Err(format!("auditor stage {stage} failed: {status}"))}
   
   if let Some(name)=match *stage {"construct"=>Some("n"),"sqrt"=>Some("r"),_=>None} {
    let tmp=self.dir.join(format!("{name}.tmp"));File::open(&tmp).and_then(|f|f.sync_all()).map_err(err)?;
    fs::rename(tmp,self.dir.join(format!("{name}.raw"))).map_err(err)?;sync_dir(&self.dir)?;
   }
  } 
  Ok(())
 }
 
 fn consolidar_y_congelar(&mut self,_:&EstadoContinuo,_:&SegmentoContinuo,_:(),next:&EstadoContinuo)->Result<String,E>{
  let tmp=self.dir.join("receipt.tmp");let mut f=OpenOptions::new().create_new(true).write(true).open(&tmp).map_err(err)?;
  write!(f,"{}:{}",self.identity(),next.frontera).map_err(err)?;f.sync_all().map_err(err)?;drop(f);
  let p=self.receipt(next.frontera);fs::rename(tmp,&p).map_err(err)?;sync_dir(&self.dir)?;
  println!("COMMITTED frontier={}",next.frontera);p.to_str().map(str::to_owned).ok_or("path".into())
 }
 
 fn liberar_temporales(&mut self)->Result<(),E>{
     for n in ["receipt.tmp","n.tmp","r.tmp"]{
         let p=self.dir.join(n);if p.exists(){fs::remove_file(p).map_err(err)?;}
     }
     println!("TEMPORARIES_DROPPED");Ok(())
 }
}

fn main()->Result<(),E>{
    let mut a=std::env::args().skip(1);
    let exe=PathBuf::from(a.next().ok_or("exe")?);
    let dir=PathBuf::from(a.next().ok_or("dir")?);
    let mode=a.next().ok_or("mode")?;
    let bits:u64=a.next().ok_or("bits")?.parse().map_err(err)?;
    if bits<2{return Err("bits".into())}
    
    fs::create_dir_all(&dir).map_err(err)?;
    let mut audit=Audit{dir:dir.clone(),exe,mode,bits};
    let mut resources=Resources{dir,held:false};
    audit.liberar_temporales()?;
    
    // Búsqueda eficiente del último checkpoint (O(archivos) en vez de O(bits))
    let mut max_f = 0;
    if let Ok(entries) = fs::read_dir(&audit.dir) {
        for entry in entries.flatten() {
            if let Some(name) = entry.file_name().to_str() {
                if let Some(f_str) = name.strip_prefix("checkpoint-") {
                    if let Ok(f) = f_str.parse::<u128>() {
                        if f > max_f && f <= audit.bits as u128 {
                            max_f = f;
                        }
                    }
                }
            }
        }
    }
    
    let mut initial = audit.state(0, String::new());
    if max_f > 0 {
        let p = audit.receipt(max_f);
        initial = recuperar_estado_continuo(&audit, &audit.state(max_f, p.to_str().ok_or("path")?.into()))?;
    }
    
    match tccac_completar(&mut audit,&mut resources,initial){
        ResultadoContinuo::Completado(s)=>{println!("COMPLETED_REAL {:?}",s);Ok(())},
        ResultadoContinuo::Suspendido(s)=>{eprintln!("SUSPENDED frontier={}",s.frontera);std::process::exit(75)},
        ResultadoContinuo::Interrumpido{estado,causa}=>Err(format!("INTERRUPTED frontier={} checkpoint={} cause={causa}",estado.frontera,estado.referencia))
    }
}
