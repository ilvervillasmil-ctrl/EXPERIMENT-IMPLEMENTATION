// ╔══════════════════════════════════════════════════════════════╗
// ║ 01. AARC EXPERIMENT / EXPERIMENTO AARC                       ║
// ╚══════════════════════════════════════════════════════════════╝
// Reuse the original root probe under independent AARC admission.
// Reutiliza la prueba original de raiz bajo admision independiente de AARC.
//
// The experiment observes and executes; AARC decides admission.
// El experimento observa y ejecuta; AARC decide la admision.
//
// No reservation, segmentation or mathematical modification is implemented.
// No implementa reserva, segmentacion ni modificacion matematica.

#[path = "../../core/administrador_responsabilidades.rs"]
mod aarc;

use aarc::{
    ObjetoFisico,
    Responsabilidad,
    Variante,
    Resultado,
    optimizar,
    paralelismo_observado,
};

use std::{
    collections::{BTreeMap, BTreeSet},
    fs,
    path::Path,
    process::Command,
    time::Instant,
};

// ╔══════════════════════════════════════════════════════════════╗
// ║ 02. PHYSICAL OBSERVATION / OBSERVACION FISICA                ║
// ╚══════════════════════════════════════════════════════════════╝
// Linux host availability intersected with visible cgroup v2 headroom.
// Disponibilidad Linux intersectada con margen visible de cgroup v2.
//
// Snapshot, not a grant. Unknown observations stop the experiment.
// Observacion instantanea, no concesion. La ausencia de datos
// impide establecer el modelo experimental.

fn capacity() -> Result<u64, String> {
    let info = fs::read_to_string("/proc/meminfo")
        .map_err(|e| e.to_string())?;

    let mut ram = info
        .lines()
        .find_map(|l| {
            l.strip_prefix("MemAvailable:")?
                .split_whitespace()
                .next()?
                .parse::<u64>()
                .ok()
        })
        .ok_or("MemAvailable missing")?
        .checked_mul(1024)
        .ok_or("overflow")?;

    let cg = fs::read_to_string("/proc/self/cgroup")
        .map_err(|e| e.to_string())?;

    let rel = cg
        .lines()
        .find_map(|l| l.strip_prefix("0::/"))
        .ok_or("cgroup v2 required")?;

    let root = Path::new("/sys/fs/cgroup");
    let mut dir = root.join(rel);

    loop {
        let max = dir.join("memory.max");

        if max.exists() {
            let m = fs::read_to_string(max)
                .map_err(|e| e.to_string())?;

            let current = fs::read_to_string(
                dir.join("memory.current")
            )
            .map_err(|e| e.to_string())?
            .trim()
            .parse::<u64>()
            .map_err(|e| e.to_string())?;

            println!(
                "CGROUP path={} max={} current={}",
                dir.display(),
                m.trim(),
                current
            );

            if m.trim() != "max" {
                ram = ram.min(
                    m.trim()
                        .parse::<u64>()
                        .map_err(|e| e.to_string())?
                        .saturating_sub(current)
                );
            }
        } else if dir != root {
            return Err(
                "cgroup memory observation unavailable".into()
            );
        }

        if dir == root {
            break;
        }

        if !dir.pop() {
            return Err("invalid cgroup path".into());
        }
    }

    Ok(ram)
}

// ╔══════════════════════════════════════════════════════════════╗
// ║ 03. ORIGINAL PROBE / PRUEBA ORIGINAL                        ║
// ╚══════════════════════════════════════════════════════════════╝
// Execute the original mathematical instrument without modification.
// Ejecuta el instrumento matematico original sin modificaciones.
//
// Observe execution time, CPU consumption, peak RSS and exit status.
// Observa tiempo, consumo de CPU, RSS maximo y estado de salida.

fn execute(
    binary: &str,
    bits: u64,
    label: &str,
) -> Result<(), String> {

    println!("BEGIN arm={label} bits={bits}");

    let status = Command::new("/usr/bin/time")
        .args([
            "-f",
            "elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x",
            binary,
            &bits.to_string(),
            "root",
        ])
        .status()
        .map_err(|e| e.to_string())?;

    println!(
        "END arm={label} bits={bits} status={status}"
    );

    if status.success() {
        Ok(())
    } else {
        Err(format!("probe interrupted: {status}"))
    }
}

// ╔══════════════════════════════════════════════════════════════╗
// ║ 04. PLAN AND CONTROL / PLAN Y CONTROL                       ║
// ╚══════════════════════════════════════════════════════════════╝
// Historical RSS is a declared estimate, not an upper bound.
// RSS historico es una estimacion declarada, no una cota garantizada.
//
// 20G estimate uses integer scaling from the 15G observation.
// La estimacion de 20G utiliza escalamiento entero desde 15G.
//
// Projected status is documentary and does not restrict execution.
// El estado proyectado es documental y no restringe la ejecucion.
//
// No external admission condition overrides AARC decisions.
// Ninguna condicion externa de admision sustituye la decision de AARC.
//
// No new execution alternative is invented.
// No se inventan alternativas de ejecucion.

fn main() -> Result<(), String> {

    let args: Vec<String> = std::env::args().collect();

    let binary = args
        .get(1)
        .ok_or("missing original probe")?;

    let cases = [
        (1_000_000_000u64, 860708u64),
        (2_000_000_000, 1750808),
        (5_000_000_000, 4426008),
        (10_000_000_000, 8769344),
        (15_000_000_000, 13416160),
        (20_000_000_000, 17888214),
    ];

    for (bits, kib) in cases {

        if args.len() > 2
            && !args[2..]
                .iter()
                .any(|s| s == &bits.to_string())
        {
            continue;
        }

        let ram = capacity()?;

        let cpu = paralelismo_observado()
            .ok_or("CPU observation unavailable")?
            as u64;

        let demand = kib * 1024;

        // Documentary information only.
        // Informacion exclusivamente documental.
        let projected = bits == 20_000_000_000;

        println!(
            "MODEL bits={bits} ram_bytes={ram} \
             logical_cpu={cpu} demand_bytes={demand} \
             projected={projected} guaranteed=false"
        );

        let object = ObjetoFisico {
            identidad: "runner".into(),
            denominacion: "GitHub/Linux".into(),

            capacidades: BTreeSet::from([
                "root".into()
            ]),

            disponible: BTreeMap::from([
                ("bytes".into(), ram),
                ("cpu".into(), cpu),
            ]),
        };

        let task = Responsabilidad {
            identidad: format!("root-{bits}"),

            variantes: vec![
                Variante {
                    identidad: "original".into(),
                    objeto: "runner".into(),

                    requiere: BTreeSet::from([
                        "root".into()
                    ]),

                    demanda: BTreeMap::from([
                        ("bytes".into(), demand),
                        ("cpu".into(), 1),
                    ]),

                    coste: 0,
                }
            ],
        };

        // Exactly two search nodes suffice for this model.
        // Dos nodos de busqueda bastan para este modelo:
        // one responsibility and one execution variant.
        // una responsabilidad y una variante de ejecucion.

        let t = Instant::now();

        let result = optimizar(
            &[object],
            &[task],
            2
        )
        .map_err(str::to_owned)?;

        println!(
            "AARC bits={bits} decision={result:?} planner_ns={}",
            t.elapsed().as_nanos()
        );

        // AARC is the sole admission authority in this experiment.
        // AARC es la unica autoridad de admision en este experimento.
        //
        // An admitted projected case is executed normally.
        // Un caso proyectado admitido se ejecuta normalmente.

        match result {

            Resultado::Optimo(_) => {
                execute(binary, bits, "managed")?;
            }

            Resultado::SinPlan => {
                println!(
                    "DEFERRED_MODEL bits={bits}; \
                     no mathematical result"
                );
            }

            Resultado::PresupuestoAgotado(_) => {
                return Err(
                    "unexpected incomplete plan".into()
                );
            }
        }
    }

    Ok(())
}
