// ╔══════════════════════════════════════════════════════════════╗
// ║ 01. AARC EXPERIMENT / EXPERIMENTO AARC                       ║
// ╚══════════════════════════════════════════════════════════════╝
// Reuse the original root probe; compare direct and planned execution.
// Reutiliza la prueba original de raiz; compara ejecucion directa y planificada.
// No reservation, segmentation or mathematical modification is implemented here.
// No implementa reserva, segmentacion ni modificacion matematica.
#[path = "../../core/administrador_responsabilidades.rs"]
mod aarc;
use aarc::{ObjetoFisico, Responsabilidad, Variante, Resultado, optimizar, paralelismo_observado};
use std::{collections::{BTreeMap, BTreeSet}, fs, path::Path, process::Command, time::Instant};

// ╔══════════════════════════════════════════════════════════════╗
// ║ 02. PHYSICAL OBSERVATION / OBSERVACION FISICA                ║
// ╚══════════════════════════════════════════════════════════════╝
// Linux host availability intersected with visible cgroup v2 headroom.
// Disponibilidad Linux intersectada con margen visible de cgroup v2.
// Snapshot, not a grant. Unknown observations stop the experiment.
fn capacity() -> Result<u64, String> {
    let info = fs::read_to_string("/proc/meminfo").map_err(|e| e.to_string())?;
    let mut ram = info.lines().find_map(|l| l.strip_prefix("MemAvailable:")?.split_whitespace().next()?.parse::<u64>().ok()).ok_or("MemAvailable missing")?.checked_mul(1024).ok_or("overflow")?;
    let cg = fs::read_to_string("/proc/self/cgroup").map_err(|e| e.to_string())?;
    let rel = cg.lines().find_map(|l| l.strip_prefix("0::/")).ok_or("cgroup v2 required")?;
    let root = Path::new("/sys/fs/cgroup");
    let mut dir = root.join(rel);
    loop {
        let max = dir.join("memory.max");
        if max.exists() {
            let m = fs::read_to_string(max).map_err(|e| e.to_string())?;
            let current = fs::read_to_string(dir.join("memory.current")).map_err(|e| e.to_string())?.trim().parse::<u64>().map_err(|e| e.to_string())?;
            println!("CGROUP path={} max={} current={}", dir.display(), m.trim(), current);
            if m.trim() != "max" { ram = ram.min(m.trim().parse::<u64>().map_err(|e| e.to_string())?.saturating_sub(current)); }
        } else if dir != root { return Err("cgroup memory observation unavailable".into()); }
        if dir == root { break; }
        if !dir.pop() { return Err("invalid cgroup path".into()); }
    }
    Ok(ram)
}

// ╔══════════════════════════════════════════════════════════════╗
// ║ 03. ORIGINAL PROBE / PRUEBA ORIGINAL                        ║
// ╚══════════════════════════════════════════════════════════════╝
fn execute(binary: &str, bits: u64, label: &str) -> Result<(), String> {
    println!("BEGIN arm={label} bits={bits}");
    let status = Command::new("/usr/bin/time").args(["-f", "elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x", binary, &bits.to_string(), "root"]).status().map_err(|e| e.to_string())?;
    println!("END arm={label} bits={bits} status={status}");
    if status.success() { Ok(()) } else { Err(format!("probe interrupted: {status}")) }
}

// ╔══════════════════════════════════════════════════════════════╗
// ║ 04. PLAN AND CONTROL / PLAN Y CONTROL                        ║
// ╚══════════════════════════════════════════════════════════════╝
// Historical RSS is a declared estimate, not an upper bound.
// RSS historico es una estimacion declarada, no una cota garantizada.
// 20G estimate uses exact integer scaling from the 15G observation.
// No new execution alternative is invented. AARC can admit or reject the model.
fn main() -> Result<(), String> {
    let args: Vec<String> = std::env::args().collect();
    let binary = args.get(1).ok_or("missing original probe")?;
    let cases = [(1_000_000_000u64,860708u64),(2_000_000_000,1750808),(5_000_000_000,4426008),(10_000_000_000,8769344),(15_000_000_000,13416160),(20_000_000_000,17888214)];
    for (bits,kib) in cases {
        if args.len()>2 && !args[2..].iter().any(|s| s==&bits.to_string()) { continue; }
        let ram=capacity()?;
        let cpu=paralelismo_observado().ok_or("CPU observation unavailable")? as u64;
        let demand=kib*1024;
        let projected=bits==20_000_000_000;
        println!("MODEL bits={bits} ram_bytes={ram} logical_cpu={cpu} demand_bytes={demand} projected={projected} guaranteed=false");
        let object=ObjetoFisico{identidad:"runner".into(),denominacion:"GitHub/Linux".into(),capacidades:BTreeSet::from(["root".into()]),disponible:BTreeMap::from([("bytes".into(),ram),("cpu".into(),cpu)])};
        let task=Responsabilidad{identidad:format!("root-{bits}"),variantes:vec![Variante{identidad:"original".into(),objeto:"runner".into(),requiere:BTreeSet::from(["root".into()]),demanda:BTreeMap::from([("bytes".into(),demand),("cpu".into(),1)]),coste:0}]};
        // Exactly two search nodes suffice for one task and one variant.
        let t=Instant::now();
        let result=optimizar(&[object], &[task], 2).map_err(str::to_owned)?;
        println!("AARC bits={bits} decision={result:?} planner_ns={}",t.elapsed().as_nanos());
        match result {
            Resultado::Optimo(_) => {
                // The projected case is planning-only: no verified demand bound.
                if projected { println!("PROJECTED_CASE_PLAN_ONLY bits={bits}"); continue; }
                execute(binary,bits,"direct")?;
                let fresh=capacity()?;
                if fresh<demand { println!("MANAGED_DEFERRED bits={bits} fresh_bytes={fresh}"); continue; }
                execute(binary,bits,"managed")?;
            }
            Resultado::SinPlan => println!("DEFERRED_MODEL bits={bits}; no mathematical result"),
            Resultado::PresupuestoAgotado(_) => return Err("unexpected incomplete plan".into()),
        }
    }
    Ok(())
}
