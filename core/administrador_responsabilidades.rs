// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// ▓ AARC — ADMINISTRADOR ADAPTATIVO DE RESPONSABILIDADES COMPUTACIONALES
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// RESOURCE: AARC | Core component | File: administrador_responsabilidades.rs
// Titular PI del ecosistema: Ilver Villasmil
// Dominio: infraestructura computacional transversal.
// Responsabilidad: optimizacion adaptativa de la ejecucion fisica.
// Autoridad: seleccion de asignaciones fisicas factibles.
// Alcance: ecosistema SPARTACO.
// SEGURIDAD = {
//   "id": "AARC", "nombre": "AARC", "visibilidad": "INTERNO",
//   "hace": "Seleccion de planes fisicos por capacidades y coste observado",
//   "persistencia": "Ninguna en este recurso", "usado_por": [],
//   "capacidades_recurso": ["optimizar", "paralelismo_observado"],
//   "capacidades_internas": ["buscar"]
// }
// Contrato: no ejecuta motores, no concede cuotas, no altera resultados.
// TCRC conserva admision y reserva. Engine conserva autoridad contractual.
// Estado: candidato independiente; no registrado ni compilado.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// T-IRF (Invariancia nominal): cambiar etiquetas no cambia factibilidad ni coste.
// T-AFA (Asignacion funcional): una variante por responsabilidad, compatible.
// T-MAC (Monotonia): agregar variantes sin quitar las previas no aumenta el minimo.
// T-EX (Exclusividad): cada responsabilidad aparece una vez en el plan.
// T-COT (Cotas): suma de demandas declaradas <= capacidad por recurso.
// T-OPT (Optimo finito): enumeracion completa de planes factibles; coste aditivo.
// T-PRES (Presupuesto): corte de busqueda explicito; nunca afirma optimo sin cierre.
// Modelo v0: reservas simultaneas conservadoras, costes aditivos no negativos.
// No modela precedencias, transferencias ni makespan; no es un ejecutor.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓

// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// PART 1 — IDENTIDAD Y REPRESENTACION DE OBJETOS FISICOS
// Define la identidad del recurso AARC y el modelo abierto de componentes
// fisicos mediante identificadores, denominaciones, capacidades y recursos
// disponibles, sin dependencia de una tecnologia determinada.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
use std::collections::{BTreeMap, BTreeSet};
pub const ID_RECURSO: &str = "AARC";
/// Identificadores abiertos, sin enum de tecnologias. Unidad incluida en la clave.
pub type Cantidades = BTreeMap<String, u64>;
#[derive(Clone, Debug)]
pub struct ObjetoFisico {
    pub identidad: String,
    pub denominacion: String,
    pub capacidades: BTreeSet<String>,
    pub disponible: Cantidades,
}

// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// PART 2 — VARIANTES DE EJECUCION Y COSTE COMPUTACIONAL
// Representa las alternativas de ejecucion de una responsabilidad,
// identificando el objeto fisico, las capacidades requeridas, la demanda
// de recursos y el coste computacional declarado por el proveedor.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
#[derive(Clone, Debug)]
pub struct Variante {
    pub identidad: String,
    pub objeto: String,
    pub requiere: BTreeSet<String>,
    pub demanda: Cantidades,
    /// Coste escalar medido/normalizado por el proveedor, misma unidad por consulta.
    pub coste: u64,
}

// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// PART 3 — RESPONSABILIDADES, PLANES Y PARALELISMO OBSERVADO
// Define las responsabilidades computacionales, sus variantes autorizadas,
// los planes de asignacion y los estados de resolucion del optimizador.
// Consulta el paralelismo disponible informado por el sistema operativo,
// sin intervenir en la admision ni en la reserva de recursos de TCRC.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
#[derive(Clone, Debug)]
pub struct Responsabilidad { pub identidad: String, pub variantes: Vec<Variante> }
#[derive(Clone, Debug, PartialEq, Eq)]
pub struct Plan { pub asignaciones: Vec<(String,String,String)>, pub coste: u128 }
#[derive(Clone, Debug, PartialEq, Eq)]
pub enum Resultado { Optimo(Plan), SinPlan, PresupuestoAgotado(Option<Plan>) }
/// Observacion del SO; no equivale a una reserva TCRC ni a inventario fisico.
pub fn paralelismo_observado() -> Option<usize> {
    std::thread::available_parallelism().ok().map(|n| n.get())
}
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
/// T-AFA / T-EX / T-COT / T-OPT / T-PRES.
/// Las variantes son implementaciones autorizadas por el motor, no codigo inferido.
/// El presupuesto limita nodos visitados, no tiempo. Pila explícita; sin profundidad fija.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
pub fn optimizar(objetos: &[ObjetoFisico], tareas: &[Responsabilidad], presupuesto: u64)
    -> Result<Resultado, &'static str> {
    let mut restante = presupuesto;
    explorar(objetos, tareas, &mut restante, |p| p.coste, true)
}

/// Presupuesto compartido; objetivo estable, minimizado sobre hojas factibles.
fn explorar<F: FnMut(&Plan) -> u128>(objetos: &[ObjetoFisico], tareas: &[Responsabilidad],
    restante: &mut u64, mut objetivo: F, poda_coste: bool) -> Result<Resultado, &'static str> {
    let mut recursos = BTreeMap::new();
    for o in objetos {
        if o.identidad.is_empty() || recursos.insert(o.identidad.clone(), o).is_some() {
            return Err("identidad de objeto invalida o duplicada");
        }
    }
    let mut ids = BTreeSet::new();
    for t in tareas {
        if t.identidad.is_empty() || !ids.insert(&t.identidad) { return Err("responsabilidad duplicada o vacia"); }
        let mut vs = BTreeSet::new();
        for v in &t.variantes {
            if v.identidad.is_empty() || !vs.insert(&v.identidad) || !recursos.contains_key(&v.objeto) {
                return Err("variante invalida");
            }
        }
    }
    let mut s = Busqueda { recursos, tareas, uso: BTreeMap::new(), ruta: Vec::new(), mejor: None, cortado: false };
    s.buscar(restante, &mut objetivo, poda_coste)?;
    Ok(if s.cortado { Resultado::PresupuestoAgotado(s.mejor) } else { match s.mejor { Some(p) => Resultado::Optimo(p), None => Resultado::SinPlan } })
}

// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// PART 4 — OPTIMIZACION Y VALIDACION DE ASIGNACIONES
// T-AFA / T-EX / T-COT / T-OPT / T-PRES.
// Valida la identidad de los objetos, responsabilidades y variantes.
// Inicializa la busqueda de asignaciones factibles bajo restricciones
// de capacidad, exclusividad, coste y presupuesto computacional.
// Distingue entre optimo alcanzado, inexistencia de un plan factible
// y agotamiento del presupuesto de busqueda.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
struct Busqueda<'a> {
    recursos: BTreeMap<String, &'a ObjetoFisico>, tareas: &'a [Responsabilidad],
    uso: BTreeMap<(String,String),u64>, ruta: Vec<(String,String,String)>,
    mejor: Option<Plan>, cortado: bool,
}

// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// PART 5 — MOTOR INTERNO DE BUSQUEDA Y ESPECIALIZACION FUNCIONAL
// T-IRF / T-AFA / T-MAC / T-EX / T-COT / T-OPT / T-PRES.
// Explora las asignaciones mediante pila explícita con poda autorizada.
// Evalua la compatibilidad funcional, controla las demandas acumuladas
// y descarta las alternativas incompatibles o de coste no competitivo.
// Conserva el mejor plan encontrado y restaura el estado de cada rama,
// sin imponer una distribucion fisica ni una especializacion predefinida.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
impl Busqueda<'_> {
    fn buscar<F: FnMut(&Plan) -> u128>(&mut self, restante: &mut u64,
        objetivo: &mut F, poda_coste: bool) -> Result<(), &'static str> {
        // Each frame owns only its cursor and undo log / cursor y restauración.
        struct Marco { siguiente: usize, coste: u128, cambios: Vec<((String,String),u64)>, entrada: bool }
        let orden: Vec<Vec<usize>> = self.tareas.iter().map(|t| {
            let mut ids: Vec<_> = (0..t.variantes.len()).collect();
            ids.sort_by(|&a,&b| (t.variantes[a].coste,&t.variantes[a].identidad).cmp(&(t.variantes[b].coste,&t.variantes[b].identidad)));
            ids
        }).collect();
        let mut pila = vec![Marco { siguiente: 0, coste: 0, cambios: Vec::new(), entrada: true }];
        let mut mejor_score = None;
        while !pila.is_empty() {
            let i = pila.len()-1;
            let m = &mut pila[i];
            let mut cerrar = false;
            if m.entrada {
                if *restante == 0 { self.cortado = true; break; }
                *restante -= 1;
                m.entrada = false;
                if poda_coste && mejor_score.is_some_and(|v| m.coste >= v) { cerrar = true; }
                else if i == self.tareas.len() {
                    let p = Plan { asignaciones: self.ruta.clone(), coste: m.coste };
                    let score = objetivo(&p);
                    if mejor_score.map_or(true, |v| score < v) { mejor_score = Some(score); self.mejor = Some(p); }
                    cerrar = true;
                }
            }
            if cerrar || m.siguiente == orden[i].len() {
                let m = pila.pop().unwrap();
                if i != 0 { self.ruta.pop(); }
                for (k,a) in m.cambios { if a == 0 { self.uso.remove(&k); } else { self.uso.insert(k,a); } }
                continue;
            }
            let t = &self.tareas[i];
            let v = &t.variantes[orden[i][m.siguiente]];
            m.siguiente += 1;
            let o = self.recursos[&v.objeto];
            if !v.requiere.is_subset(&o.capacidades) { continue; }
            let mut cambios = Vec::new();
            let mut cabe = true;
            for (k,d) in &v.demanda {
                let clave = (v.objeto.clone(),k.clone());
                let antes = self.uso.get(&clave).copied().unwrap_or(0);
                match (antes.checked_add(*d),o.disponible.get(k)) {
                    (Some(n),Some(&lim)) if n <= lim => cambios.push((clave,antes,n)),
                    _ => { cabe = false; break; }
                }
            }
            if !cabe { continue; }
            let coste = m.coste.checked_add(u128::from(v.coste)).ok_or("overflow coste")?;
            let mut undo = Vec::new();
            for (k,a,n) in cambios { self.uso.insert(k.clone(),n); undo.push((k,a)); }
            self.ruta.push((t.identidad.clone(),v.objeto.clone(),v.identidad.clone()));
            pila.push(Marco { siguiente: 0, coste, cambios: undo, entrada: true });
        }
        Ok(())
    }
}

// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// PART 6 — PRUEBAS UNITARIAS DE INVARIANTES COMPUTACIONALES
// Comprueba la invariancia nominal, la ampliacion de capacidades,
// la seleccion de asignaciones de coste minimo y el tratamiento
// del agotamiento del presupuesto de busqueda.
// Evalua los limites de capacidad, las demandas desconocidas
// y la resolucion de responsabilidades vacias.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓

#[cfg(test)]
mod pruebas {
    use super::*;
    fn objeto(id: &str, n: u64) -> ObjetoFisico { ObjetoFisico { identidad:id.into(), denominacion:"actual".into(), capacidades:BTreeSet::from(["op".into()]), disponible:BTreeMap::from([("cuota".into(),n)]) } }
    fn variante(id:&str,c:u64) -> Variante { Variante { identidad:id.into(), objeto:id.into(), requiere:BTreeSet::from(["op".into()]), demanda:BTreeMap::from([("cuota".into(),1)]), coste:c } }
    #[test] fn invariancia_y_ampliacion() {
        let mut os=vec![objeto("a",1),objeto("b",1)];
        let mut ts=vec![Responsabilidad{identidad:"A".into(),variantes:vec![variante("a",2),variante("b",8)]},Responsabilidad{identidad:"B".into(),variantes:vec![variante("a",9),variante("b",3)]}];
        let p=optimizar(&os,&ts,100).unwrap();
        assert!(matches!(&p,Resultado::Optimo(x) if x.coste==5));
        os[0].denominacion="futuro".into(); assert_eq!(p,optimizar(&os,&ts,100).unwrap());
        os.push(objeto("c",2)); for t in &mut ts {t.variantes.push(variante("c",1));}
        assert!(matches!(optimizar(&os,&ts,100).unwrap(),Resultado::Optimo(x) if x.coste==2));
        assert_eq!(optimizar(&os,&ts,0).unwrap(),Resultado::PresupuestoAgotado(None));
        assert_eq!(optimizar(&os[..1],&[],100).unwrap(),Resultado::Optimo(Plan{asignaciones:vec![],coste:0}));
    }
    #[test] fn capacidad_y_desconocido() {
        let os=vec![objeto("a",1)];
        let mut ts=vec![Responsabilidad{identidad:"A".into(),variantes:vec![variante("a",1)]},Responsabilidad{identidad:"B".into(),variantes:vec![variante("a",1)]}];
        assert_eq!(optimizar(&os,&ts,100).unwrap(),Resultado::SinPlan);
        ts.pop(); ts[0].variantes[0].demanda.insert("desconocido".into(),1);
        assert_eq!(optimizar(&os,&ts,100).unwrap(),Resultado::SinPlan);
    }
}

// ╔══════════════════════════════════════════════════════════════╗
// ║ PART 7 — T-ACIC / CONTINUOUS CONSERVATIVE ADMINISTRATION     ║
// ╚══════════════════════════════════════════════════════════════╝
// Titular PI del ecosistema: Ilver Villasmil.
// T-ACIC: if every reachable nonterminal state has a terminating,
// compatible conservative transition with positive progress, completion
// follows by well-founded descent of N - s. Mathematical validity is
// supplied by the authorized provider, not inferred by AARC.
// Si cada estado no terminal admite una transicion conservativa compatible
// que termina y avanza, N - s decrece estrictamente hasta cero.
// T-ACIC-01: I_k = I_0 (identity / identidad).
// T-ACIC-02: select authorized compatible segments / segmentacion adaptativa.
// T-ACIC-03: Q_next = T(Q, n) / conservacion acumulativa.
// T-ACIC-04: recover(freeze(Q)) equiv Q / congelacion conservativa.
// T-ACIC-05: release owned resources and observe / liberacion verificable.
// T-ACIC-06: resume committed frontier / continuidad sin reiteracion.
// T-ACIC-07: authorized compatible executor / reasignacion funcional.
// T-ACIC-08: fresh capacity per stage / adaptacion dinamica.
// T-ACIC-09: minimum declared cost over complete feasible trajectories;
// a local choice is not a global optimum / optimo global condicionado.
// SEGURIDAD = {
//   "id": "AARC-T-ACIC", "visibilidad": "INTERNO",
//   "hace": "Coordina continuidad mediante proveedores autorizados",
//   "persistencia": "Delegada a proveedor de estados durables",
//   "capacidades_recurso": ["administrar_continuo", "seleccionar_segmento"],
//   "autoridad": "No altera matematica ni concede cuotas; TCRC admite"
// }
// The original v0 contract remains unchanged. This extension coordinates
// cooperative providers; it does not implement their mathematics or OS grants.

/// Durable opaque state reference. The provider owns its format and validation.
/// Referencia opaca durable; el proveedor conserva su formato y validacion.
#[derive(Clone, Debug, PartialEq, Eq)]
pub struct EstadoContinuo {
    pub identidad: String,
    pub contrato: String,
    pub total: u128,
    pub frontera: u128,
    pub referencia: String,
    pub coste: u128,
}

/// Authorized transition; demand includes restore, work, commit and release.
/// Transicion autorizada; demanda incluye recuperacion, calculo y consolidacion.
#[derive(Clone, Debug)]
pub struct SegmentoContinuo {
    /// Total declared cost of the complete segment, not per unit.
    /// Coste total del segmento completo, en unidad comparable.
    pub variante: Variante,
    pub magnitud: u128,
}

/// Errors preserve the last committed state; no fabricated mathematical result.
#[derive(Clone, Debug, PartialEq, Eq)]
pub enum ResultadoContinuo {
    Completado(EstadoContinuo),
    Suspendido(EstadoContinuo),
    Interrumpido { estado: EstadoContinuo, causa: String },
}

/// Provider contract: observations are not grants. Admission must be atomic
/// against competing commitments. A permit is held through commit and cleanup.
/// Contrato cooperativo: la observacion no concede recursos; TCRC admite.
pub trait RecursosContinuos {
    type Permiso;
    fn observar(&mut self) -> Result<Vec<ObjetoFisico>, String>;
    fn admitir(&mut self, variante: &Variante) -> Result<Option<Self::Permiso>, String>;
    /// Release the actual permit. On failure return the outstanding obligation.
    /// Si falla, devuelve el permiso pendiente de liberacion.
    fn liberar(&mut self, permiso: Self::Permiso) -> Result<(), (Self::Permiso, String)>;
    /// Retain a grant when cleanup cannot be confirmed; provider owns recovery.
    fn retener(&mut self, permiso: Self::Permiso);
}

/// Mathematical provider. Candidate enumeration must be lazy and side-effect
/// free; it may use exact bounds to avoid enumerating every magnitude.
/// All candidates are authorized; AARC independently checks physical fit.
pub trait ContratoContinuidad {
    type Parcial;
    fn validar_estado(&self, estado: &EstadoContinuo) -> Result<(), String>;
    /// Recover a durable checkpoint without materializing the mathematical payload.
    /// Recupera los metadatos del estado durable.
    fn recuperar(&self, referencia: &str) -> Result<EstadoContinuo, String>;
    fn segmentos<'a>(&'a self, estado: &'a EstadoContinuo,
        objetos: &'a [ObjetoFisico]) -> Box<dyn Iterator<Item = Result<SegmentoContinuo, String>> + 'a>;
    /// Execute from durable state on the selected authorized executor.
    fn ejecutar(&mut self, estado: &EstadoContinuo, segmento: &SegmentoContinuo)
        -> Result<Self::Parcial, String>;
    /// Validate, consolidate and durably commit the next state atomically.
    /// On Err the previous committed state must remain recoverable.
    /// The provider must not report success before the commit is durable.
    /// The returned reference must recover exactly the proposed metadata,
    /// including cost, identity, contract, total and frontier. The previous
    /// checkpoint must remain recoverable until the caller accepts the new one.
    fn consolidar_y_congelar(&mut self, anterior: &EstadoContinuo,
        segmento: &SegmentoContinuo, parcial: Self::Parcial,
        siguiente: &EstadoContinuo) -> Result<String, String>;
    /// Release actual temporary resources, including on failed execution.
    fn liberar_temporales(&mut self) -> Result<(), String>;
}

/// T-ACIC-02 / T-AFA / T-COT: maximum immediate progress, then minimum
/// declared local cost. No claim of global trajectory optimality.
pub fn seleccionar_segmento<C: ContratoContinuidad>(contrato: &C,
    estado: &EstadoContinuo, objetos: &[ObjetoFisico])
    -> Result<Option<SegmentoContinuo>, String> {
    let pendiente = estado.total.checked_sub(estado.frontera)
        .ok_or("frontera fuera de dominio")?;
    let mut ids = BTreeSet::new();
    for o in objetos {
        if o.identidad.is_empty() || !ids.insert(&o.identidad) {
            return Err("objeto invalido o duplicado".into());
        }
    }
    let mut mejor: Option<SegmentoContinuo> = None;
    for candidato in contrato.segmentos(estado, objetos) {
        let s = candidato?;
        if s.magnitud == 0 || s.magnitud > pendiente || s.variante.identidad.is_empty() {
            return Err("segmento fuera del contrato".into());
        }
        let o = objetos.iter().find(|o| o.identidad == s.variante.objeto)
            .ok_or("ejecutor desconocido")?;
        if !s.variante.requiere.is_subset(&o.capacidades) ||
            !s.variante.demanda.iter().all(|(k,d)| o.disponible.get(k).is_some_and(|c| d <= c)) {
            continue;
        }
        if mejor.as_ref().map_or(true, |m| s.magnitud > m.magnitud ||
            (s.magnitud == m.magnitud &&
                (s.variante.coste, &s.variante.identidad, &s.variante.objeto) <
                (m.variante.coste, &m.variante.identidad, &m.variante.objeto))) {
            mejor = Some(s);
        }
    }
    Ok(mejor)
}

/// T-ACIC-01..08: execute, commit, release and reobserve. The caller supplies
/// the original or recovered state; no hardcoded identity or segment count.
/// Provider errors are explicit. A panic/process death requires external
/// recovery from the durable checkpoint; this function is not a crash supervisor.
pub fn administrar_continuo<C: ContratoContinuidad, R: RecursosContinuos>(
    contrato: &mut C, recursos: &mut R, mut estado: EstadoContinuo,
) -> ResultadoContinuo {
    macro_rules! intentar {
        ($e:expr) => { match $e { Ok(v) => v, Err(causa) =>
            return ResultadoContinuo::Interrumpido { estado, causa: causa.to_string() } } };
    }
    if estado.identidad.is_empty() || estado.contrato.is_empty() || estado.frontera > estado.total {
        return ResultadoContinuo::Interrumpido { estado, causa: "estado invalido".into() };
    }
    if estado.referencia.is_empty() {
        if estado.frontera != 0 || estado.coste != 0 {
            return ResultadoContinuo::Interrumpido { estado, causa: "estado sin referencia durable".into() };
        }
        intentar!(contrato.validar_estado(&estado));
    } else {
        estado = intentar!(recuperar_estado_continuo(contrato, &estado));
    }
    while estado.frontera < estado.total {
        let objetos = intentar!(recursos.observar());
        let segmento = match intentar!(seleccionar_segmento(contrato, &estado, &objetos)) {
            Some(s) => s, None => return ResultadoContinuo::Suspendido(estado),
        };
        let mut siguiente = estado.clone();
        siguiente.frontera = intentar!(estado.frontera.checked_add(segmento.magnitud).ok_or("overflow frontera"));
        siguiente.coste = intentar!(estado.coste.checked_add(u128::from(segmento.variante.coste)).ok_or("overflow coste"));
        let permiso = match intentar!(recursos.admitir(&segmento.variante)) {
            Some(p) => p, None => return ResultadoContinuo::Suspendido(estado),
        };
        let trabajo = contrato.ejecutar(&estado, &segmento).and_then(|parcial|
            contrato.consolidar_y_congelar(&estado, &segmento, parcial, &siguiente));
        // Validate durable metadata before publishing the new frontier.
        // El estado anterior permanece vigente si la recuperacion falla.
        let error_trabajo = match trabajo {
            Ok(referencia) => {
                siguiente.referencia = referencia;
                match recuperar_estado_continuo(contrato, &siguiente) {
                    Ok(validado) => { estado = validado; None },
                    Err(e) => Some(e),
                }
            },
            Err(e) => Some(e),
        };
        let limpieza = contrato.liberar_temporales();
        // Do not return a permit if the provider failed to release its resources.
        if let Err(e) = limpieza {
            recursos.retener(permiso);
            return ResultadoContinuo::Interrumpido { estado, causa: format!("limpieza fallida; permiso retenido: {e}") };
        }
        if let Err((permiso, causa)) = recursos.liberar(permiso) {
            recursos.retener(permiso);
            return ResultadoContinuo::Interrumpido { estado, causa: format!("liberacion fallida; permiso retenido: {causa}; trabajo: {error_trabajo:?}") };
        }
        if let Some(causa) = error_trabajo {
            return ResultadoContinuo::Interrumpido { estado, causa };
        }
    }
    ResultadoContinuo::Completado(estado)
}

/// T-ACIC-04/06/07: recover and validate the exact expected checkpoint.
/// Recuperacion explicita, sin sustituir identidad ni frontera.
pub fn recuperar_estado_continuo<C: ContratoContinuidad>(
    contrato: &C, esperado: &EstadoContinuo,
) -> Result<EstadoContinuo, String> {
    if esperado.referencia.is_empty() || esperado.identidad.is_empty()
        || esperado.contrato.is_empty() || esperado.frontera > esperado.total {
        return Err("referencia o estado invalido".into());
    }
    let recuperado = contrato.recuperar(&esperado.referencia)?;
    if &recuperado != esperado {
        return Err("metadatos recuperados incompatibles".into());
    }
    contrato.validar_estado(&recuperado)?;
    Ok(recuperado)
}

// ╔══════════════════════════════════════════════════════════════════════════╗
// ║ PART 8 — T-CCAC / TEOREMA DE CAPACIDAD COMPUTACIONAL ACUMULATIVA         ║
// ║                  CONSERVATIVA  (v1 — refinada R-01..R-12 + compl.)       ║
// ╚══════════════════════════════════════════════════════════════════════════╝
// Autor: Ilver Villasmil — SPARTACO, 2026.
//
// T-CCAC refina y generaliza la cuantificación de capacidades administrativas
// sin depender de un motor matemático, lenguaje de programación ni tecnología
// de representación particular.
//
// 15 fundamentos refinados:
//   T-CCAC-01 Independencia de la responsabilidad
//   T-CCAC-02 Cuantificación multidimensional universal
//   T-CCAC-03 Conservación de la demanda simultánea
//   T-CCAC-04 Partición adaptativa conservativa
//   T-CCAC-05 Conservación acumulativa generalizada
//   T-CCAC-06 Capacidad dinámica y estática
//   T-CCAC-07 Capacidad procesual y acumulativa
//   T-CCAC-08 Cuantificación de la representación
//   T-CCAC-09 Magnitud instrumental exacta
//   T-CCAC-10 Extensión de capacidad
//   T-CCAC-11 Optimización administrativa universal
//   T-CCAC-12 Refinación exacta de la búsqueda
//   T-CCAC-13 Conservación y congelación universal
//   T-CCAC-14 Reutilización y adaptación física
//   T-CCAC-15 Autoadministración conservativa
//
// Teorema fundamental: F(Ω) ≡_H Resultado(Q_K) con s_0 + Σ n_k = N.
// Demostración: L_k = N - s_k; 1 ≤ n_k ≤ L_k; L_{k+1} = L_k - n_k ∈ [0, L_k).
// Los naturales están bien fundados → L_K = 0 → s_K = N. ∎
//
// Refinaciones aplicadas en esta versión:
//   R-01 Eliminación de saturación aritmética injustificada (Option<u128>).
//   R-02 CotaCapacidad { Finita, SinCotaDeclarada } — ∞ ≠ u128::MAX.
//   R-03 cubre() valida magnitud positiva y cobertura exacta.
//   R-04 SegmentosIter perezoso — O(1) memoria.
//   R-05 bits_resultado exacto sin restricción artificial ni materialización.
//   R-06 busqueda_binaria sin desbordamiento en u128::MAX.
//   R-07 optimizar_magnitud_fija escala demandas antes de contabilizar.
//   R-08 optimizar_constante nunca declara óptimo tras corte (T-PRES).
//   R-09 observado ≠ garantizado; solo total() es cota superior.
//   R-10 liberacion_observada exige observación completa (no inventa).
//   R-11 tccac_completar preserva ResultadoContinuo íntegro.
//   R-12 Recurso gana campo composicion; componer_demandas().
//
// Este módulo NO sustituye a v0 ni a T-ACIC: los complementa.
// ═══════════════════════════════════════════════════════════════════════════

use std::ops::RangeInclusive;

// ───────────────────────────────────────────────────────────────────────────
// PART 8.1 — TIPOS FUNDAMENTALES
// ───────────────────────────────────────────────────────────────────────────

/// Mapa de cantidades en u128. T-CCAC usa u128 (no u64) porque las
/// magnitudes del ecosistema alcanzan 10^12 y los productos intermedios
/// pueden superar u64::MAX.
pub type CantidadesU128 = BTreeMap<String, u128>;

/// T-CCAC-02: naturaleza física declarada. Enum abierto documentalmente
/// (el contrato instrumental puede añadir semántica), cerrado en código
/// para esta versión.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Naturaleza {
    Reutilizable,
    Retenible,
    Consumible,
    Acumulativo,
    Tasa,
    Representacional,
}

/// R-12: composición efectiva. Determina cómo se combinan demandas de
/// varias responsabilidades sobre el mismo recurso. No se infiere de
/// `Naturaleza` cuando el contrato instrumental declara otra composición.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Composicion {
    /// Máximo individual: exige exclusividad temporal demostrada por el proveedor.
    MaximoSimultaneo,
    /// Suma de consumos (energía).
    Suma,
    /// Acumulación según contrato temporal (tiempo de ejecución).
    AcumulacionContractual,
    /// Compatibilidad por intervalo y tasa (comunicación).
    Tasa,
    /// Máximo de materialización: exige reutilización exclusiva demostrada.
    Materializacion,
}

impl Naturaleza {
    pub fn composicion_por_defecto(self) -> Composicion {
        match self {
            Naturaleza::Reutilizable | Naturaleza::Retenible => Composicion::Suma,
            Naturaleza::Consumible => Composicion::Suma,
            Naturaleza::Acumulativo => Composicion::AcumulacionContractual,
            Naturaleza::Tasa => Composicion::Tasa,
            Naturaleza::Representacional => Composicion::Suma,
        }
    }
}

/// R-12: recurso con composición efectiva explícita.
pub struct Recurso {
    pub identidad: String,
    pub unidad: String,
    pub naturaleza: Naturaleza,
    pub composicion: Composicion,
}

impl Recurso {
    pub fn con_naturaleza(
        identidad: impl Into<String>,
        unidad: impl Into<String>,
        naturaleza: Naturaleza,
    ) -> Self {
        Self {
            identidad: identidad.into(),
            unidad: unidad.into(),
            naturaleza,
            composicion: naturaleza.composicion_por_defecto(),
        }
    }

    pub fn con_composicion(
        identidad: impl Into<String>,
        unidad: impl Into<String>,
        naturaleza: Naturaleza,
        composicion: Composicion,
    ) -> Self {
        Self {
            identidad: identidad.into(),
            unidad: unidad.into(),
            naturaleza,
            composicion,
        }
    }
}

/// T-CCAC-03: composición temporal de la demanda.
/// D_j(t) = A_j(t) + S_j(t) + W_j(t) + J_j(t) + P_j(t).
/// R-01: `total()` devuelve Option<u128> — sin saturación.
/// R-09: `total()` es cota superior conservadora; `observado_max()` es
/// cota inferior observada. La admisión usa `total()`.
#[derive(Clone, Debug, Default)]
pub struct DemandaTemporal {
    pub auxiliares: u128,
    pub retenido: u128,
    pub trabajo: u128,
    pub consolidacion: u128,
    pub planificacion: u128,
}

impl DemandaTemporal {
    /// R-01: suma exacta con control de desbordamiento. None si excede u128.
    pub fn total(&self) -> Option<u128> {
        self.auxiliares
            .checked_add(self.retenido)?
            .checked_add(self.trabajo)?
            .checked_add(self.consolidacion)?
            .checked_add(self.planificacion)
    }

    /// R-09: máximo observado sobre muestras. NO es cota superior.
    /// Para admisión usar `total()`.
    pub fn observado_max<'a>(
        &self,
        otros: impl IntoIterator<Item = &'a DemandaTemporal>,
    ) -> Option<u128> {
        let mut max = self.total()?;
        for o in otros {
            let t = o.total()?;
            if t > max {
                max = t;
            }
        }
        Some(max)
    }
}

/// T-CCAC-06: demanda lineal por unidad. D_j(n) = fijo + por_unidad * n.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct DemandaLineal {
    pub fijo: u128,
    pub por_unidad: u128,
}

impl DemandaLineal {
    pub fn demanda(&self, n: u128) -> Option<u128> {
        self.por_unidad
            .checked_mul(n)
            .and_then(|p| p.checked_add(self.fijo))
    }
}

/// R-02: cota administrativa explícita. SinCotaDeclarada NO significa
/// infinito físico — significa "sin restricción administrativa declarada".
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum CotaCapacidad {
    Finita(u128),
    SinCotaDeclarada,
}

impl CotaCapacidad {
    pub fn finita(self) -> Option<u128> {
        match self {
            CotaCapacidad::Finita(v) => Some(v),
            CotaCapacidad::SinCotaDeclarada => None,
        }
    }

    pub fn min_cota(self, otra: CotaCapacidad) -> CotaCapacidad {
        match (self, otra) {
            (CotaCapacidad::SinCotaDeclarada, x) => x,
            (x, CotaCapacidad::SinCotaDeclarada) => x,
            (CotaCapacidad::Finita(a), CotaCapacidad::Finita(b)) => {
                CotaCapacidad::Finita(a.min(b))
            }
        }
    }
}

fn mcd(a: u128, b: u128) -> u128 {
    if b == 0 { a } else { mcd(b, a % b) }
}

/// T-CCAC-10: racional exacto. Campos privados — invariante d ≠ 0.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Racional {
    numerador: u128,
    denominador: u128,
}

impl Racional {
    pub fn nuevo(numerador: u128, denominador: u128) -> Result<Self, &'static str> {
        if denominador == 0 {
            return Err("denominador cero");
        }
        Ok(Racional { numerador, denominador }.reducido())
    }

    pub fn numerador(self) -> u128 { self.numerador }
    pub fn denominador(self) -> u128 { self.denominador }

    fn reducido(self) -> Self {
        let g = mcd(self.numerador, self.denominador);
        Racional {
            numerador: self.numerador / g,
            denominador: self.denominador / g,
        }
    }

    /// Producto con cancelación cruzada: (a/b)·(c/d) = ((a/g₁)(c/g₂))/((b/g₂)(d/g₁))
    /// con g₁ = gcd(a,d), g₂ = gcd(c,b). Reduce magnitudes intermedias.
    pub fn multiplicar(self, otro: Self) -> Result<Self, &'static str> {
        let g1 = mcd(self.numerador, otro.denominador);
        let g2 = mcd(otro.numerador, self.denominador);
        let n = (self.numerador / g1)
            .checked_mul(otro.numerador / g2)
            .ok_or("overflow en producto de racionales")?;
        let d = (self.denominador / g2)
            .checked_mul(otro.denominador / g1)
            .ok_or("overflow en producto de racionales")?;
        Self::nuevo(n, d)
    }

    /// Proyección aproximada. NO es autoridad administrativa.
    pub fn valor_f64_aproximado(self) -> f64 {
        self.numerador as f64 / self.denominador as f64
    }
}

/// T-CCAC-04: dominio discreto Ω = [inicio, fin) ∩ ℤ.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Dominio {
    pub inicio: u128,
    pub fin: u128,
}

impl Dominio {
    pub fn nuevo(inicio: u128, fin: u128) -> Result<Self, &'static str> {
        if fin < inicio {
            return Err("dominio inválido: fin < inicio");
        }
        Ok(Dominio { inicio, fin })
    }

    pub fn validar(&self) -> Result<(), &'static str> {
        if self.fin < self.inicio {
            return Err("dominio: fin < inicio");
        }
        Ok(())
    }

    pub fn magnitud(&self) -> u128 { self.fin - self.inicio }
    pub fn es_vacio(&self) -> bool { self.inicio >= self.fin }
}

/// T-CCAC-04: segmento [inicio, fin) ∩ ℤ. Invariante inicio < fin.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Segmento {
    pub inicio: u128,
    pub fin: u128,
}

impl Segmento {
    pub fn magnitud(&self) -> u128 { self.fin - self.inicio }

    pub fn validar(&self) -> Result<(), &'static str> {
        if self.fin <= self.inicio {
            return Err("segmento: fin <= inicio");
        }
        Ok(())
    }
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.2 — T-CCAC-04: PARTICIÓN ADAPTATIVA (R-03, R-04)
// ───────────────────────────────────────────────────────────────────────────

/// R-04: iterador perezoso de segmentos. O(1) memoria.
/// La magnitud del último segmento puede ser menor.
pub struct SegmentosIter {
    frontera: u128,
    fin: u128,
    magnitud: u128,
}

impl Iterator for SegmentosIter {
    type Item = Segmento;
    fn next(&mut self) -> Option<Segmento> {
        if self.frontera >= self.fin || self.magnitud == 0 {
            return None;
        }
        let sig = self.frontera + self.magnitud.min(self.fin - self.frontera);
        let s = Segmento { inicio: self.frontera, fin: sig };
        self.frontera = sig;
        Some(s)
    }
}

pub fn segmentos(dominio: &Dominio, magnitud: u128) -> SegmentosIter {
    if dominio.es_vacio() || magnitud == 0 {
        return SegmentosIter { frontera: 0, fin: 0, magnitud: 0 };
    }
    SegmentosIter { frontera: dominio.inicio, fin: dominio.fin, magnitud }
}

/// R-03: cobertura exacta — verifica orden, continuidad, magnitud positiva,
/// ausencia de solapamiento y cobertura total. Rechaza particiones inválidas.
pub fn cubre(segs: &[Segmento], dominio: &Dominio) -> bool {
    if dominio.fin < dominio.inicio {
        return false;
    }
    let mut frontera = dominio.inicio;
    for s in segs {
        if s.inicio != frontera || s.fin <= s.inicio || s.fin > dominio.fin {
            return false;
        }
        frontera = s.fin;
    }
    frontera == dominio.fin
}

/// Variante perezosa de `cubre`. Consume el iterador sin materializar.
pub fn cubre_iter<I: IntoIterator<Item = Segmento>>(segs: I, dominio: &Dominio) -> bool {
    let mut frontera = dominio.inicio;
    for s in segs {
        if s.inicio != frontera || s.fin <= s.inicio || s.fin > dominio.fin {
            return false;
        }
        frontera = s.fin;
    }
    frontera == dominio.fin
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.3 — T-CCAC-05: CONSERVACIÓN ACUMULATIVA GENERALIZADA
// ───────────────────────────────────────────────────────────────────────────

/// Caso A: acumulación asociativa. El contrato decide ⊕.
pub trait Plegable: Sized {
    fn identidad_plegado() -> Self;
    fn plegar(self, otro: Self) -> Self;
}

/// R-04: consume iterador incrementalmente.
pub fn ccac_plegar<P, I, F>(segs: I, mut f: F) -> P
where
    P: Plegable,
    I: IntoIterator<Item = Segmento>,
    F: FnMut(&Segmento) -> P,
{
    let mut acc = P::identidad_plegado();
    for s in segs {
        acc = acc.plegar(f(&s));
    }
    acc
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.4 — T-CCAC-06: CAPACIDAD DINÁMICA Y ESTÁTICA (R-02)
// ───────────────────────────────────────────────────────────────────────────

/// C_d = min(N - s, min_{j:b_j>0} floor((C_j - a_j) / b_j)).
/// Devuelve 0 si alguna demanda fija excede su capacidad.
pub fn cap_dinamica(
    capacidad: &CantidadesU128,
    demanda: &BTreeMap<String, DemandaLineal>,
    pendiente: u128,
) -> u128 {
    let mut c_d = pendiente;
    for (k, d) in demanda {
        let c = match capacidad.get(k).copied() {
            Some(v) => v,
            None => return 0,
        };
        if c < d.fijo {
            return 0;
        }
        if d.por_unidad == 0 {
            continue;
        }
        let c_dj = (c - d.fijo) / d.por_unidad;
        c_d = c_d.min(c_dj);
        if c_d == 0 {
            return 0;
        }
    }
    c_d
}

/// None = capacidad desconocida; Some(0) = imposibilidad bajo el modelo.
pub fn cap_dinamica_determinada(capacidad: &CantidadesU128,
    demanda: &BTreeMap<String, DemandaLineal>, pendiente: u128) -> Option<u128> {
    if demanda.keys().any(|k| !capacidad.contains_key(k)) { return None; }
    Some(cap_dinamica(capacidad, demanda, pendiente))
}

/// R-02: bytes_por_unidad = 0 ⇒ SinCotaDeclarada (no 0 ni u128::MAX).
pub fn cap_estatica(memoria_capacidad: u128, bytes_por_unidad: u128) -> CotaCapacidad {
    if bytes_por_unidad == 0 {
        CotaCapacidad::SinCotaDeclarada
    } else {
        CotaCapacidad::Finita(memoria_capacidad / bytes_por_unidad)
    }
}

pub fn retencion_cabe(demanda: &CantidadesU128, disponible: &CantidadesU128) -> bool {
    demanda
        .iter()
        .all(|(k, &d)| disponible.get(k).is_some_and(|&c| d <= c))
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.5 — T-CCAC-07: CAPACIDAD PROCESUAL Y ACUMULATIVA (R-01, R-02)
// ───────────────────────────────────────────────────────────────────────────

/// R-02: t = 0 ⇒ SinCotaDeclarada por esa dimensión. Resultado es la cota
/// mínima entre las dos dimensiones (SinCotaDeclarada cede ante Finita).
pub fn procesual_constante(t_max: u128, t: u128, e_max: u128, e: u128) -> CotaCapacidad {
    let por_tiempo = if t == 0 {
        CotaCapacidad::SinCotaDeclarada
    } else {
        CotaCapacidad::Finita(t_max / t)
    };
    let por_energia = if e == 0 {
        CotaCapacidad::SinCotaDeclarada
    } else {
        CotaCapacidad::Finita(e_max / e)
    };
    por_tiempo.min_cota(por_energia)
}

/// R-01: suma exacta. None si desborda.
pub fn acumulativa(magnitudes: &[u128]) -> Option<u128> {
    magnitudes.iter().try_fold(0u128, |a, &b| a.checked_add(b))
}

/// R-01: producto exacto. None si desborda.
pub fn acumulativa_constante(c_d: u128, c_p: u128) -> Option<u128> {
    c_d.checked_mul(c_p)
}

/// R-02: demanda_por_etapa = 0 ⇒ SinCotaDeclarada.
pub fn cota_garantizada(capacidad: u128, demanda_por_etapa: u128) -> CotaCapacidad {
    if demanda_por_etapa == 0 {
        CotaCapacidad::SinCotaDeclarada
    } else {
        CotaCapacidad::Finita(capacidad / demanda_por_etapa)
    }
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.6 — T-CCAC-08 y T-CCAC-09 (R-05)
// ───────────────────────────────────────────────────────────────────────────

/// T-CCAC-08: memoria de buffers gráficos equivalentes.
/// Factores cero devuelven Some(0) sin evaluar productos parciales.
pub fn memoria_buffers(w: u128, h: u128, bpp: u128, n: u128) -> Option<u128> {
    if w == 0 || h == 0 || bpp == 0 || n == 0 {
        return Some(0);
    }
    w.checked_mul(h)?.checked_mul(bpp)?.checked_mul(n)
}

/// R-05: longitud exacta en bits de `n * (2^b - 1)`.
///
/// Derivación: `n = 2^h + r`, `0 ≤ r < 2^h`.
///   `n·(2^b - 1) = 2^(h+b) + r·2^b - n`
/// Por tanto `ℓ = b + h + 1_{r·2^b ≥ n}` y `r·2^b ≥ n ⟺ r ≥ ⌈n/2^b⌉`.
///
/// Sin materialización. Sin restricción artificial `b ≤ 127`.
/// Coste: O(1).
pub fn bits_resultado(n: u128, b: u128) -> Option<u128> {
    if n == 0 || b == 0 {
        return Some(0);
    }
    let h = 127 - n.leading_zeros();
    let r = n - (1u128 << h);
    let umbral: u128 = if b >= 128 {
        1
    } else {
        let q = n >> b;
        let resto = n & ((1u128 << b) - 1);
        q + u128::from(resto != 0)
    };
    b.checked_add(u128::from(h))?.checked_add(u128::from(r >= umbral))
}

/// Cota garantizada `b + ⌈log₂ n⌉`. Válida pero NO siempre ajustada.
/// Ejemplo: n=3, b=1 → cota=3, real=2.
pub fn cota_bits_resultado(n: u128, bits_por_termino: u128) -> Option<u128> {
    if n == 0 || bits_por_termino == 0 {
        return Some(0);
    }
    let log_n = 128 - (n - 1).leading_zeros() as u128;
    bits_por_termino.checked_add(log_n)
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.7 — T-CCAC-10: EXTENSIÓN
// ───────────────────────────────────────────────────────────────────────────

pub fn extension(c1: u128, c2: u128) -> Result<Racional, &'static str> {
    if c1 == 0 {
        return Err("C1 debe ser > 0");
    }
    Racional::nuevo(c2, c1)
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.8 — T-CCAC-09: PROVEEDOR INSTRUMENTAL
// ───────────────────────────────────────────────────────────────────────────

pub fn admite_magnitud(magnitud: u128, bits_disponibles: u32) -> bool {
    if bits_disponibles >= 128 {
        return true;
    }
    magnitud < (1u128 << bits_disponibles)
}

pub fn base_bytes(unidades: u128, bytes_por_unidad: u128) -> Option<u128> {
    unidades.checked_mul(bytes_por_unidad)
}

pub fn base_cabe(demanda: &CantidadesU128, capacidad: &CantidadesU128) -> bool {
    retencion_cabe(demanda, capacidad)
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.9 — T-CCAC-11 y T-CCAC-12 (R-06, R-07, R-08)
// ───────────────────────────────────────────────────────────────────────────

/// R-06: búsqueda binaria exacta sin desbordamiento.
/// Coste ⌈log₂(N+1)⌉. El predicado debe ser estable y monótono.
pub fn busqueda_binaria_magnitud<F>(n_max: u128, mut cabe: F) -> u128
where
    F: FnMut(u128) -> bool,
{
    let mut lo = 0u128;
    let mut hi = n_max;
    while lo < hi {
        let distancia = hi - lo;
        let mid = lo + distancia / 2 + distancia % 2;
        if cabe(mid) {
            lo = mid;
        } else {
            hi = mid - 1;
        }
    }
    lo
}

/// R-07: optimización con magnitud fija. Interpreta `Variante.demanda`
/// como demanda POR UNIDAD y escala cada variante a la magnitud efectiva
/// antes de entregarla al optimizador original (que contabiliza demanda
/// total). Sin este escalado, dos responsabilidades con d=2, mag=5
/// pasarían la verificación individual (2·5=10) pero el backtracking
/// contabilizaría 2+2=4 ≤ 10, aceptando un plan que requiere 20.
pub fn optimizar_magnitud_fija(
    objetos: &[ObjetoFisico],
    tareas: &[Responsabilidad],
    magnitud: u128,
    presupuesto: u64,
) -> Result<Resultado, &'static str> {
    let mut restante = presupuesto;
    optimizar_magnitud_objetivo(objetos, tareas, magnitud, &mut restante, |p| p.coste, true)
}

fn optimizar_magnitud_objetivo<F: FnMut(&Plan) -> u128>(objetos: &[ObjetoFisico], tareas: &[Responsabilidad],
    magnitud: u128, restante: &mut u64, objetivo: F, poda_coste: bool) -> Result<Resultado, &'static str> {
    if magnitud == 0 { return Err("magnitud debe ser > 0"); }
    let mut tareas_filtradas: Vec<Responsabilidad> = Vec::with_capacity(tareas.len());
    for t in tareas {
        let mut variantes = Vec::new();
        for v in &t.variantes {
            let o = match objetos.iter().find(|o| o.identidad == v.objeto) {
                Some(o) => o,
                None => continue,
            };
            if !v.requiere.is_subset(&o.capacidades) {
                continue;
            }
            let mut scaled: Cantidades = BTreeMap::new();
            let mut ok = true;
            for (k, &d) in &v.demanda {
                let prod = match (d as u128).checked_mul(magnitud) {
                    Some(p) if p <= u64::MAX as u128 => p as u64,
                    _ => { ok = false; break; }
                };
                scaled.insert(k.clone(), prod);
            }
            if !ok {
                continue;
            }
            if !scaled
                .iter()
                .all(|(k, &d)| o.disponible.get(k).is_some_and(|&c| d <= c))
            {
                continue;
            }
            variantes.push(Variante {
                identidad: v.identidad.clone(),
                objeto: v.objeto.clone(),
                requiere: v.requiere.clone(),
                demanda: scaled,
                coste: v.coste,
            });
        }
        if variantes.is_empty() {
            return Ok(Resultado::SinPlan);
        }
        tareas_filtradas.push(Responsabilidad {
            identidad: t.identidad.clone(),
            variantes,
        });
    }
    explorar(objetos, &tareas_filtradas, restante, objetivo, poda_coste)
}

/// R-08: resultado de optimización con magnitudes variables.
#[derive(Clone, Debug, PartialEq, Eq)]
pub enum OptimizacionConstanteResultado {
    Optimo { magnitud: u128, plan: Plan, objetivo: u128 },
    SinPlan,
    PresupuestoAgotado(Option<(u128, Plan, u128)>),
}

/// R-08: optimización sobre magnitudes variables. Requiere función
/// objetivo EXPLÍCITA. Si CUALQUIER llamada interna devuelve
/// PresupuestoAgotado, el resultado global es PresupuestoAgotado, nunca
/// Optimo. Cumple T-PRES y SEGURIDAD.OPTIMALIDAD_DEMOSTRADA.
pub fn optimizar_constante<F>(
    objetos: &[ObjetoFisico],
    tareas: &[Responsabilidad],
    rango: RangeInclusive<u128>,
    mut objetivo: F,
    presupuesto: u64,
) -> Result<OptimizacionConstanteResultado, &'static str>
where
    F: FnMut(u128, &Plan) -> u128,
{
    if rango.is_empty() {
        return Err("rango vacío");
    }
    let mut mejor: Option<(u128, Plan, u128)> = None;
    let mut presupuesto_agotado = false;
    let mut restante = presupuesto;

    for m in rango {
        if m == 0 {
            continue;
        }
        if restante == 0 {
            presupuesto_agotado = true;
            break;
        }
        restante -= 1;

        match optimizar_magnitud_objetivo(objetos, tareas, m, &mut restante, |p| objetivo(m,p), false) {
            Ok(Resultado::Optimo(p)) => {
                let score = objetivo(m, &p);
                if mejor.as_ref().map_or(true, |(_, _, best)| score < *best) {
                    mejor = Some((m, p, score));
                }
            }
            Ok(Resultado::SinPlan) => continue,
            Ok(Resultado::PresupuestoAgotado(Some(p))) => {
                presupuesto_agotado = true;
                let score = objetivo(m, &p);
                if mejor.as_ref().map_or(true, |(_, _, best)| score < *best) {
                    mejor = Some((m, p, score));
                }
            }
            Ok(Resultado::PresupuestoAgotado(None)) => {
                presupuesto_agotado = true;
            }
            Err(e) => return Err(e),
        }
    }

    if presupuesto_agotado {
        Ok(OptimizacionConstanteResultado::PresupuestoAgotado(mejor))
    } else {
        match mejor {
            Some((m, p, s)) => Ok(OptimizacionConstanteResultado::Optimo {
                magnitud: m,
                plan: p,
                objetivo: s,
            }),
            None => Ok(OptimizacionConstanteResultado::SinPlan),
        }
    }
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.10 — T-CCAC-15: AUTOADMINISTRACIÓN (R-01)
// ───────────────────────────────────────────────────────────────────────────

/// R-01: suma exacta con control de desbordamiento.
pub fn demanda_total_administrativa(
    admin: &CantidadesU128,
    proveedores: &CantidadesU128,
) -> Result<CantidadesU128, &'static str> {
    let mut total = admin.clone();
    for (k, &v) in proveedores {
        let previo = total.get(k).copied().unwrap_or(0);
        total.insert(
            k.clone(),
            previo.checked_add(v).ok_or("overflow en suma administrativa")?,
        );
    }
    Ok(total)
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.11 — T-CCAC-14: REUTILIZACIÓN (R-10)
// ───────────────────────────────────────────────────────────────────────────

/// R-10: ΔU = U_antes - U_despues exigiendo observación completa:
///   - todo recurso en `despues` debe figurar en `antes`,
///   - todo recurso en `antes` debe figurar en `despues`,
///   - `despues[k] ≤ antes[k]`.
/// Devuelve None si la observación no es coherente con una liberación.
/// La interpretación física (atribuible a esta responsabilidad) requiere
/// evidencia adicional, no suministrada por esta función.
pub fn liberacion_observada(
    u_antes: &CantidadesU128,
    u_despues: &CantidadesU128,
) -> Option<CantidadesU128> {
    for k in u_despues.keys() {
        if !u_antes.contains_key(k) {
            return None;
        }
    }
    let mut recuperada = BTreeMap::new();
    for (k, &a) in u_antes {
        let b = *u_despues.get(k)?;
        if a < b {
            return None;
        }
        recuperada.insert(k.clone(), a - b);
    }
    Some(recuperada)
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.12 — T-CCAC-13: CONSERVACIÓN Y CONGELACIÓN
// ───────────────────────────────────────────────────────────────────────────

/// Ψ(Φ(Q_k)) ≡ Q_k en sentido administrativo: identidad, contrato,
/// total, frontera y coste preservados. La equivalencia matemática
/// la decide el proveedor (ContratoContinuidad).
pub fn recuperacion_equivalente(
    original: &EstadoContinuo,
    recuperado: &EstadoContinuo,
) -> bool {
    original.identidad == recuperado.identidad
        && original.frontera == recuperado.frontera
        && original.total == recuperado.total
        && original.contrato == recuperado.contrato
        && original.coste == recuperado.coste
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.13 — TEOREMA FUNDAMENTAL T-CCAC (R-11)
// ───────────────────────────────────────────────────────────────────────────

/// R-11: preserva ResultadoContinuo íntegro. El estado consolidado nunca
/// se pierde en un Err textual. Verifica s_0 + Σ n_k = N equivalente a
/// `frontera_final == total` (garantizado por administrar_continuo).
pub fn tccac_completar<C, R>(
    contrato: &mut C,
    recursos: &mut R,
    estado_inicial: EstadoContinuo,
) -> ResultadoContinuo
where
    C: ContratoContinuidad,
    R: RecursosContinuos,
{
    let total = estado_inicial.total;
    let resultado = administrar_continuo(contrato, recursos, estado_inicial);
    match &resultado {
        ResultadoContinuo::Completado(e) if e.frontera != total => {
            ResultadoContinuo::Interrumpido {
                estado: e.clone(),
                causa: format!(
                    "T-CCAC violado: C_CCAC={} != N={}",
                    e.frontera, total
                ),
            }
        }
        _ => resultado,
    }
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.14 — T-CCAC-02/12: COMPOSICIÓN POR NATURALEZA (R-12)
// ───────────────────────────────────────────────────────────────────────────

/// Compone demandas de varias responsabilidades respetando la composición
/// declarada por cada recurso. Falla si aparece un recurso no declarado
/// o si la composición por suma desborda.
pub fn componer_demandas(
    demandas: &[&CantidadesU128],
    recursos: &BTreeMap<String, Recurso>,
) -> Result<CantidadesU128, &'static str> {
    let mut total = BTreeMap::new();
    for d in demandas {
        for (k, &v) in *d {
            let rec = recursos.get(k).ok_or("recurso no declarado")?;
            let previo = total.get(k).copied().unwrap_or(0);
            let nuevo = match rec.composicion {
                Composicion::MaximoSimultaneo | Composicion::Materializacion => {
                    previo.max(v)
                }
                Composicion::Suma
                | Composicion::AcumulacionContractual
                | Composicion::Tasa => previo
                    .checked_add(v)
                    .ok_or("overflow en composición")?,
            };
            total.insert(k.clone(), nuevo);
        }
    }
    Ok(total)
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.15 — SEGURIDAD T-CCAC (16 condiciones)
// ───────────────────────────────────────────────────────────────────────────

pub const SEGURIDAD_CCAC: [&str; 16] = [
    "INDEPENDENCIA_MATEMATICA",
    "INDEPENDENCIA_REPRESENTACIONAL",
    "IDENTIDAD_CONSERVADA",
    "ARITMETICA_EXACTA",
    "UNIDADES_COHERENTES",
    "RECURSOS_CONCEDIDOS_EXTERNAMENTE",
    "CUANTIFICACION_CONSERVATIVA",
    "COBERTURA_EXACTA",
    "CONSOLIDACION_VALIDADA",
    "RECUPERACION_VERIFICABLE",
    "LIBERACION_CON_EVIDENCIA",
    "CONTINUIDAD_CONSERVATIVA",
    "OPTIMALIDAD_DEMOSTRADA",
    "SIN_LIMITES_ARTIFICIALES_DEL_DOMINIO",
    "SUSPENSION_SIN_FALSIFICACION",
    "AUTORIDAD_MATEMATICA_FALSE",
];

/// Verifica integridad DOCUMENTAL (16 condiciones únicas no vacías).
/// NO verifica cumplimiento efectivo — eso requiere auditoría.
pub fn seguridad_ccac_completa() -> bool {
    SEGURIDAD_CCAC.len() == 16
        && SEGURIDAD_CCAC.iter().all(|s| !s.is_empty())
        && SEGURIDAD_CCAC.iter().collect::<BTreeSet<_>>().len() == 16
}

// ───────────────────────────────────────────────────────────────────────────
// PART 8.16 — PRUEBAS (15 fundamentos + 12 refinamientos)
// ───────────────────────────────────────────────────────────────────────────

#[cfg(test)]
mod pruebas_ccac {
    use super::*;

    // ────── R-04 / T-CCAC-04: partición y cobertura ──────
    #[test]
    fn t_ccac_04_particion() {
        let d = Dominio::nuevo(0, 20).unwrap();
        let segs: Vec<_> = segmentos(&d, 7).collect();
        assert_eq!(segs.len(), 3);
        assert_eq!(segs[0], Segmento { inicio: 0, fin: 7 });
        assert_eq!(segs[1], Segmento { inicio: 7, fin: 14 });
        assert_eq!(segs[2], Segmento { inicio: 14, fin: 20 });
        assert!(cubre(&segs, &d));
        assert!(cubre_iter(segmentos(&d, 7), &d));
        assert_eq!(acumulativa(&[7, 7, 6]).unwrap(), 20);
    }

    #[test]
    fn t_ccac_04_vacio() {
        let d = Dominio::nuevo(5, 5).unwrap();
        let segs: Vec<_> = segmentos(&d, 10).collect();
        assert!(segs.is_empty());
        assert!(cubre(&[], &d));
        assert!(cubre_iter(segmentos(&d, 10), &d));
    }

    // ────── R-03: rechazo de particiones inválidas ──────
    #[test]
    fn r_03_particion_invalida() {
        let d = Dominio::nuevo(0, 20).unwrap();
        // [0,15), [15,5), [5,20) — magnitud negativa en el medio.
        let invalidos = vec![
            Segmento { inicio: 0, fin: 15 },
            Segmento { inicio: 15, fin: 5 },
            Segmento { inicio: 5, fin: 20 },
        ];
        assert!(!cubre(&invalidos, &d));
        assert!(!cubre_iter(invalidos.into_iter(), &d));
        // [0,10), [10,20) — válido.
        let validos = vec![
            Segmento { inicio: 0, fin: 10 },
            Segmento { inicio: 10, fin: 20 },
        ];
        assert!(cubre(&validos, &d));
    }

    // ────── T-CCAC-05: plegado asociativo ──────
    struct Suma(u128);
    impl Plegable for Suma {
        fn identidad_plegado() -> Self { Suma(0) }
        fn plegar(self, otro: Self) -> Self { Suma(self.0 + otro.0) }
    }

    #[test]
    fn t_ccac_05_plegado() {
        let d = Dominio::nuevo(0, 20).unwrap();
        let suma = ccac_plegar::<Suma, _, _>(segmentos(&d, 3), |s| Suma(s.magnitud()));
        assert_eq!(suma.0, 20);
    }

    // ────── T-CCAC-06: capacidad dinámica ──────
    #[test]
    fn t_ccac_06_dinamica() {
        let mut cap = CantidadesU128::new();
        cap.insert("mem".into(), 8_000);
        let mut dem = BTreeMap::new();
        dem.insert("mem".into(), DemandaLineal { fijo: 1_000, por_unidad: 1 });
        assert_eq!(cap_dinamica(&cap, &dem, 100_000), 7_000);
        assert_eq!(cap_dinamica(&cap, &dem, 3_000), 3_000);
        let mut cap_peq = CantidadesU128::new();
        cap_peq.insert("mem".into(), 500);
        assert_eq!(cap_dinamica(&cap_peq, &dem, 100), 0);
    }

    // ────── R-02: cap_estatica devuelve CotaCapacidad ──────
    #[test]
    fn t_ccac_06_estatica() {
        assert_eq!(cap_estatica(8_000, 1), CotaCapacidad::Finita(8_000));
        assert_eq!(cap_estatica(8_000, 0), CotaCapacidad::SinCotaDeclarada);
    }

    // ────── R-02: procesual y cota_garantizada ──────
    #[test]
    fn t_ccac_07_procesual() {
        assert_eq!(
            procesual_constante(1_000, 10, 500, 5),
            CotaCapacidad::Finita(100)
        );
        assert_eq!(
            procesual_constante(1_000, 10, 500, 0),
            CotaCapacidad::Finita(100)
        );
        assert_eq!(
            procesual_constante(1_000, 0, 500, 0),
            CotaCapacidad::SinCotaDeclarada
        );
    }

    // ────── R-01: acumulativa exacta ──────
    #[test]
    fn t_ccac_07_acumulativa() {
        assert_eq!(acumulativa(&[7, 7, 6]).unwrap(), 20);
        assert_eq!(acumulativa_constante(7, 3).unwrap(), 21);
        assert_eq!(cota_garantizada(100, 7), CotaCapacidad::Finita(14));
        assert_eq!(cota_garantizada(100, 0), CotaCapacidad::SinCotaDeclarada);
    }

    // ────── R-01: desbordamiento devuelve None ──────
    #[test]
    fn r_01_sin_saturacion() {
        assert!(acumulativa(&[u128::MAX, 1]).is_none());
        assert!(acumulativa_constante(u128::MAX, 2).is_none());
        let dt = DemandaTemporal {
            auxiliares: u128::MAX,
            retenido: 1,
            ..Default::default()
        };
        assert!(dt.total().is_none());
    }

    // ────── T-CCAC-08: buffers gráficos ──────
    #[test]
    fn t_ccac_08_buffers() {
        assert_eq!(memoria_buffers(1920, 1080, 4, 2).unwrap(), 1920 * 1080 * 4 * 2);
        assert!(memoria_buffers(u128::MAX, 2, 1, 1).is_none());
        assert_eq!(memoria_buffers(0, 100, 4, 2), Some(0));
    }

    // ────── R-05: bits exactos sin restricción artificial ──────
    #[test]
    fn t_ccac_09_bits() {
        assert_eq!(bits_resultado(1, 8), Some(8));
        assert_eq!(bits_resultado(2, 8), Some(9));
        assert_eq!(bits_resultado(0, 8), Some(0));
        assert_eq!(bits_resultado(3, 1), Some(2));
        assert_eq!(bits_resultado(3, 8), Some(10));
        // Sin restricción artificial de 127:
        assert_eq!(bits_resultado(1, 1_000_000), Some(1_000_000));
        assert_eq!(bits_resultado(3, 20_000_000), Some(20_000_002));
    }

    // ────── R-05: cota NO siempre ajustada ──────
    #[test]
    fn r_05_cota_no_ajustada() {
        // n=3, b=1: cota = 1 + ceil(log2(3)) = 3; real = 2.
        assert!(cota_bits_resultado(3, 1) > bits_resultado(3, 1));
        // n=2, b=8: cota = 8+1 = 9; real = 9. Ajustada.
        assert_eq!(cota_bits_resultado(2, 8), bits_resultado(2, 8));
    }

    // ────── T-CCAC-10: extensión ──────
    #[test]
    fn t_ccac_10_extension() {
        let r = extension(2, 4).unwrap();
        assert_eq!(r.numerador(), 2);
        assert_eq!(r.denominador(), 1);
        let r2 = extension(3, 6).unwrap();
        assert_eq!(r2.numerador(), 2);
        assert_eq!(r2.denominador(), 1);
        assert!(extension(0, 5).is_err());
    }

    // ────── R-10: Racional con cancelación cruzada ──────
    #[test]
    fn r_10_racional_cruzado() {
        let a = Racional::nuevo(6, 35).unwrap();
        let b = Racional::nuevo(49, 3).unwrap();
        let p = a.multiplicar(b).unwrap();
        // 6/35 · 49/3 = (6·49)/(35·3) = 294/105 = 14/5.
        assert_eq!(p.numerador(), 14);
        assert_eq!(p.denominador(), 5);
    }

    // ────── T-CCAC-09: universalización ──────
    #[test]
    fn t_ccac_09_admite() {
        assert!(admite_magnitud(255, 8));
        assert!(!admite_magnitud(256, 8));
        assert!(admite_magnitud(u128::MAX, 128));
    }

    #[test]
    fn t_ccac_09_bytes() {
        assert_eq!(base_bytes(1024, 4), Some(4096));
        assert!(base_bytes(u128::MAX, 2).is_none());
    }

    #[test]
    fn t_ccac_06_base_cabe() {
        let mut dem = CantidadesU128::new();
        dem.insert("mem".into(), 100);
        let mut cap = CantidadesU128::new();
        cap.insert("mem".into(), 100);
        assert!(base_cabe(&dem, &cap));
        cap.insert("mem".into(), 99);
        assert!(!base_cabe(&dem, &cap));
    }

    // ────── R-06: búsqueda binaria sin desbordamiento ──────
    #[test]
    fn t_ccac_12_binaria() {
        assert_eq!(busqueda_binaria_magnitud(1_000_000, |n| n <= 12345), 12345);
        assert_eq!(busqueda_binaria_magnitud(10_000, |n| n < 500), 499);
        assert_eq!(busqueda_binaria_magnitud(10_000, |_| false), 0);
        assert_eq!(busqueda_binaria_magnitud(100, |_| true), 100);
        // Sin desbordamiento en u128::MAX:
        assert_eq!(busqueda_binaria_magnitud(u128::MAX, |n| n <= 12345), 12345);
    }

    // ────── R-07: contabilidad simultánea ──────
    #[test]
    fn r_07_contabilidad_simultanea() {
        // 1 objeto cap=10. 2 tareas, cada una variante con d=2, mag=5.
        // Demanda efectiva por tarea = 10. Dos tareas = 20 > 10 → SinPlan.
        // Sin el fix (demanda sin escalar = 2), el backtracking vería
        // 2+2=4 ≤ 10 y declararía Optimo — plan matemáticamente imposible.
        let os = vec![ObjetoFisico {
            identidad: "a".into(),
            denominacion: "actual".into(),
            capacidades: BTreeSet::from(["op".into()]),
            disponible: BTreeMap::from([("cuota".into(), 10u64)]),
        }];
        let v = Variante {
            identidad: "v".into(),
            objeto: "a".into(),
            requiere: BTreeSet::from(["op".into()]),
            demanda: BTreeMap::from([("cuota".into(), 2u64)]),
            coste: 5,
        };
        let ts = vec![
            Responsabilidad { identidad: "A".into(), variantes: vec![v.clone()] },
            Responsabilidad { identidad: "B".into(), variantes: vec![v] },
        ];
        let r = optimizar_magnitud_fija(&os, &ts, 5, 100).unwrap();
        assert_eq!(r, Resultado::SinPlan);
    }

    // ────── T-CCAC-11: magnitud fija con fit individual ──────
    #[test]
    fn t_ccac_11_magnitud_fija() {
        let os = vec![ObjetoFisico {
            identidad: "a".into(),
            denominacion: "actual".into(),
            capacidades: BTreeSet::from(["op".into()]),
            disponible: BTreeMap::from([("cuota".into(), 10u64)]),
        }];
        let ts = vec![Responsabilidad {
            identidad: "T".into(),
            variantes: vec![Variante {
                identidad: "v".into(),
                objeto: "a".into(),
                requiere: BTreeSet::from(["op".into()]),
                demanda: BTreeMap::from([("cuota".into(), 2u64)]),
                coste: 5,
            }],
        }];
        // mag=5: 5*2=10 <= 10 → cabe.
        assert!(matches!(
            optimizar_magnitud_fija(&os, &ts, 5, 100).unwrap(),
            Resultado::Optimo(_)
        ));
        // mag=6: 6*2=12 > 10 → SinPlan.
        assert_eq!(
            optimizar_magnitud_fija(&os, &ts, 6, 100).unwrap(),
            Resultado::SinPlan
        );
    }

    // ────── R-08: nunca Optimo tras corte ──────
    #[test]
    fn r_08_sin_falsa_optimalidad() {
        let os = vec![ObjetoFisico {
            identidad: "a".into(),
            denominacion: "actual".into(),
            capacidades: BTreeSet::from(["op".into()]),
            disponible: BTreeMap::from([("cuota".into(), 100u64)]),
        }];
        let v = |id: &str, c: u64| Variante {
            identidad: id.into(),
            objeto: "a".into(),
            requiere: BTreeSet::from(["op".into()]),
            demanda: BTreeMap::from([("cuota".into(), 1u64)]),
            coste: c,
        };
        let ts = vec![
            Responsabilidad {
                identidad: "A".into(),
                variantes: vec![v("a1", 1), v("a2", 10)],
            },
            Responsabilidad {
                identidad: "B".into(),
                variantes: vec![v("b1", 1), v("b2", 10)],
            },
        ];
        // presupuesto=4 sobre rango 1..=2: la búsqueda interna se corta
        // y produce PresupuestoAgotado(Some). El resultado global debe
        // ser PresupuestoAgotado, nunca Optimo.
        let r = optimizar_constante(&os, &ts, 1..=2, |_m, p| p.coste, 4).unwrap();
        assert!(matches!(
            r,
            OptimizacionConstanteResultado::PresupuestoAgotado(_)
        ));
        // presupuesto=0: corte inmediato.
        let r2 = optimizar_constante(&os, &ts, 1..=10, |_m, p| p.coste, 0).unwrap();
        assert!(matches!(
            r2,
            OptimizacionConstanteResultado::PresupuestoAgotado(None)
        ));
    }

    // ────── T-CCAC-15 / R-01: autoadministración ──────
    #[test]
    fn t_ccac_15_autoadmin() {
        let admin: CantidadesU128 = BTreeMap::from([("mem".into(), 100), ("cpu".into(), 1)]);
        let prov: CantidadesU128 = BTreeMap::from([("mem".into(), 500), ("cpu".into(), 2)]);
        let total = demanda_total_administrativa(&admin, &prov).unwrap();
        assert_eq!(total.get("mem"), Some(&600));
        assert_eq!(total.get("cpu"), Some(&3));
    }

    // ────── R-10: liberación sin inventar observaciones ──────
    #[test]
    fn t_ccac_14_liberacion() {
        let a: CantidadesU128 = BTreeMap::from([("mem".into(), 1000)]);
        let b: CantidadesU128 = BTreeMap::from([("mem".into(), 600)]);
        assert_eq!(
            liberacion_observada(&a, &b).unwrap().get("mem"),
            Some(&400)
        );
        // No es liberación: U_despues > U_antes.
        assert!(liberacion_observada(&b, &a).is_none());
        // R-10: observación incompleta (falta "mem") → None, no inventa.
        let vacio = CantidadesU128::new();
        assert!(liberacion_observada(&a, &vacio).is_none());
        // Adquisición de recurso desconocido → None.
        let nuevo: CantidadesU128 = BTreeMap::from([("extra".into(), 5)]);
        assert!(liberacion_observada(&a, &nuevo).is_none());
    }

    // ────── T-CCAC-13: recuperación equivalente ──────
    #[test]
    fn t_ccac_13_recuperacion() {
        let a = EstadoContinuo {
            identidad: "R".into(),
            contrato: "C".into(),
            total: 100,
            frontera: 30,
            referencia: "r1".into(),
            coste: 10,
        };
        let b = EstadoContinuo {
            identidad: "R".into(),
            contrato: "C".into(),
            total: 100,
            frontera: 30,
            referencia: "r2".into(),
            coste: 10,
        };
        assert!(recuperacion_equivalente(&a, &b));
        // R-13: coste distinto → no equivalente.
        let c = EstadoContinuo { coste: 11, ..b.clone() };
        assert!(!recuperacion_equivalente(&a, &c));
        // Frontera distinta → no equivalente.
        let d = EstadoContinuo { frontera: 31, ..b.clone() };
        assert!(!recuperacion_equivalente(&a, &d));
    }

    // ────── R-12: composición por naturaleza ──────
    #[test]
    fn r_12_composicion() {
        let mut recursos = BTreeMap::new();
        recursos.insert(
            "mem".into(),
            Recurso::con_naturaleza("mem", "bytes", Naturaleza::Reutilizable),
        );
        recursos.insert(
            "energia".into(),
            Recurso::con_naturaleza("energia", "julios", Naturaleza::Consumible),
        );
        let d1: CantidadesU128 = BTreeMap::from([
            ("mem".into(), 100),
            ("energia".into(), 10),
        ]);
        let d2: CantidadesU128 = BTreeMap::from([
            ("mem".into(), 200),
            ("energia".into(), 20),
        ]);
        let total = componer_demandas(&[&d1, &d2], &recursos).unwrap();
        // Sin exclusividad demostrada: suma conservadora = 300.
        assert_eq!(total.get("mem"), Some(&300));
        // energia: 10 + 20 = 30 (Consumible)
        assert_eq!(total.get("energia"), Some(&30));
    }

    // ────── SEGURIDAD: 16 condiciones documentales ──────
    #[test]
    fn t_ccac_seguridad() {
        assert!(seguridad_ccac_completa());
    }

    // ────── R-11: T-CCAC completa preservando estado ──────
    struct MockContrato { total: u128, guardado: Option<EstadoContinuo> }

    impl ContratoContinuidad for MockContrato {
        type Parcial = u128;

        fn validar_estado(&self, e: &EstadoContinuo) -> Result<(), String> {
            if e.frontera > e.total {
                return Err("frontera > total".into());
            }
            Ok(())
        }

        fn recuperar(&self, referencia: &str) -> Result<EstadoContinuo, String> {
            self.guardado.as_ref().filter(|e| e.referencia == referencia).cloned().ok_or_else(|| "referencia desconocida".into())
        }

        fn segmentos<'a>(
            &'a self,
            estado: &'a EstadoContinuo,
            _objs: &'a [ObjetoFisico],
        ) -> Box<dyn Iterator<Item = Result<SegmentoContinuo, String>> + 'a> {
            let pendiente = estado.total - estado.frontera;
            if pendiente == 0 {
                return Box::new(std::iter::empty());
            }
            let v = Variante {
                identidad: "unico".into(),
                objeto: "cpu".into(),
                requiere: BTreeSet::new(),
                demanda: BTreeMap::new(),
                coste: 1,
            };
            Box::new(std::iter::once(Ok(SegmentoContinuo {
                variante: v,
                magnitud: pendiente,
            })))
        }

        fn ejecutar(
            &mut self,
            _estado: &EstadoContinuo,
            seg: &SegmentoContinuo,
        ) -> Result<u128, String> {
            Ok(seg.magnitud)
        }

        fn consolidar_y_congelar(
            &mut self,
            _anterior: &EstadoContinuo,
            seg: &SegmentoContinuo,
            parcial: u128,
            _siguiente: &EstadoContinuo,
        ) -> Result<String, String> {
            if parcial != seg.magnitud {
                return Err("parcial != magnitud".into());
            }
            let referencia = format!("suma={}", parcial);
            self.guardado = Some(EstadoContinuo { referencia: referencia.clone(), .._siguiente.clone() });
            Ok(referencia)
        }

        fn liberar_temporales(&mut self) -> Result<(), String> { Ok(()) }
    }

    struct MockRecursos;

    impl RecursosContinuos for MockRecursos {
        type Permiso = ();

        fn observar(&mut self) -> Result<Vec<ObjetoFisico>, String> {
            Ok(vec![ObjetoFisico {
                identidad: "cpu".into(),
                denominacion: "mock".into(),
                capacidades: BTreeSet::new(),
                disponible: BTreeMap::new(),
            }])
        }

        fn admitir(&mut self, _v: &Variante) -> Result<Option<()>, String> {
            Ok(Some(()))
        }

        fn liberar(&mut self, _p: ()) -> Result<(), ((), String)> { Ok(()) }
        fn retener(&mut self, _p: ()) {}
    }

    #[test]
    fn r_11_tccac_completar() {
        let mut c = MockContrato { total: 100, guardado: None };
        let mut r = MockRecursos;
        let e0 = EstadoContinuo {
            identidad: "R".into(),
            contrato: "C".into(),
            total: 100,
            frontera: 0,
            referencia: String::new(),
            coste: 0,
        };
        match tccac_completar(&mut c, &mut r, e0) {
            ResultadoContinuo::Completado(e) => assert_eq!(e.frontera, 100),
            _ => panic!("se esperaba Completado"),
        }
    }
}

#[cfg(test)]
mod pruebas_refinacion_quirurgica {
    use super::*;
    #[test]
    fn profundidad_sin_constante() {
        let o = ObjetoFisico { identidad: "o".into(), denominacion: "".into(), capacidades: BTreeSet::new(), disponible: BTreeMap::new() };
        let tareas: Vec<_> = (0..129).map(|i| Responsabilidad { identidad: i.to_string(), variantes: vec![Variante { identidad: "v".into(), objeto: "o".into(), requiere: BTreeSet::new(), demanda: BTreeMap::new(), coste: 1 }] }).collect();
        assert!(matches!(optimizar(&[o], &tareas, 130).unwrap(), Resultado::Optimo(p) if p.coste == 129));
    }
    #[test]
    fn objetivo_no_monotono_en_coste() {
        let o = ObjetoFisico { identidad: "o".into(), denominacion: "".into(), capacidades: BTreeSet::new(), disponible: BTreeMap::new() };
        let v = |id: &str, coste| Variante { identidad: id.into(), objeto: "o".into(), requiere: BTreeSet::new(), demanda: BTreeMap::new(), coste };
        let t = Responsabilidad { identidad: "t".into(), variantes: vec![v("a",5),v("b",6)] };
        assert!(matches!(optimizar_constante(&[o], &[t], 1..=1, |_,p| 6-p.coste, 4).unwrap(), OptimizacionConstanteResultado::Optimo { objetivo: 0, .. }));
    }
    #[test]
    fn bits_extremos() {
        assert_eq!(bits_resultado(3,20_000_000_000), Some(20_000_000_002));
        assert_eq!(bits_resultado(3,u128::MAX), None);
    }
}

// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// ▓ ABI UNIVERSAL — ÚNICA PUERTA DE ENTRADA A CORE
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
//
// core_call es la única función que el adaptador universal (core/AARC_adapter.hpp)
// invoca. Recibe el nombre de la operación y su demanda (objeto JSON plano: cada
// valor es una cadena decimal o un booleano), ejecuta la función de CORE que
// corresponde y devuelve un objeto JSON con "estado".
//
//   acoplamiento  Integridad del acoplamiento módulo ↔ CORE. NO autoriza operaciones
//                 matemáticas: CORE administra cómo se ejecuta el cálculo (memoria,
//                 recursos, segmentación, continuidad); el motor matemático decide su resultado.
//                 Respuesta: {"estado":"ACOPLADO"}
//   cap_dinamica  La malla física depende de la demanda y de la memoria.
//                 La dimensión y G lógica se transportan en decimal.
//   segmento      T-CCAC-04. El cursor exacto permanece en el consumidor.
//                 Capacidad cero suspende el tramo, sin dictamen matemático.
use std::ffi::{CStr, CString};
use std::os::raw::c_char;

fn campos_planos(texto: &str) -> Option<BTreeMap<String, String>> {
    let b: Vec<char> = texto.chars().collect();
    let mut i = 0usize;
    let saltar = |i: &mut usize| while *i < b.len() && b[*i].is_whitespace() { *i += 1; };
    saltar(&mut i);
    if b.get(i) != Some(&'{') { return None; }
    i += 1;
    let mut campos = BTreeMap::new();
    loop {
        saltar(&mut i);
        match b.get(i) {
            Some('}') => {
                i += 1;
                saltar(&mut i);
                return (i==b.len()).then_some(campos);
            }
            Some(',') if !campos.is_empty() => {
                i += 1;
                saltar(&mut i);
                if b.get(i)!=Some(&'"') {return None;}
            }
            Some('"') if campos.is_empty() => {}
            _ => return None,
        }
        let leer_cadena = |i: &mut usize| -> Option<String> {
            *i += 1;
            let mut s = String::new();
            while *i < b.len() && b[*i] != '"' {
                if b[*i] == '\\' { *i += 1; }
                s.push(*b.get(*i)?);
                *i += 1;
            }
            if *i >= b.len() { return None; }
            *i += 1;
            Some(s)
        };
        let clave = leer_cadena(&mut i)?;
        saltar(&mut i);
        if b.get(i) != Some(&':') { return None; }
        i += 1;
        saltar(&mut i);
        let valor = if b.get(i) == Some(&'"') {
            leer_cadena(&mut i)?
        } else {
            let inicio = i;
            while i < b.len() && !matches!(b[i], ',' | '}') && !b[i].is_whitespace() { i += 1; }
            b[inicio..i].iter().collect()
        };
        if campos.insert(clave, valor).is_some() {return None;}
    }
}

fn campo_u128(c: &BTreeMap<String, String>, clave: &str) -> Result<u128, String> {
    c.get(clave)
        .ok_or_else(|| format!("falta {clave}"))?
        .parse::<u128>()
        .map_err(|_| format!("{clave} no es un entero exacto"))
}

fn campo_opcional_u128(c: &BTreeMap<String, String>, clave: &str) -> Result<Option<u128>, String> {
    match c.get(clave).map(|s| s.as_str()) {
        None | Some("") => Ok(None),
        Some(s) => s.parse::<u128>().map(Some).map_err(|_| format!("{clave} no es un entero exacto")),
    }
}

fn texto_json(s: &str) -> String {
    let mut o = String::from("\"");
    for ch in s.chars() {
        match ch { '"' => o.push_str("\\\""), '\\' => o.push_str("\\\\"), '\n' => o.push_str("\\n"), c => o.push(c) }
    }
    o.push('"');
    o
}

fn denegada(motivo: &str) -> String {
    format!("{{\"estado\":\"DENEGADA\",\"motivo\":{}}}", texto_json(motivo))
}

// Integridad del acoplamiento: CORE responde y está enlazado. No autoriza ni veta
// ninguna operación matemática; solo administra cómo se ejecuta el cálculo.
fn op_acoplamiento(_c: &BTreeMap<String, String>) -> Result<String, String> {
    Ok("{\"estado\":\"ACOPLADO\"}".to_string())
}

// Decimal identifiers never enter the physical resource counters.
fn magnitud_decimal<'a>(s: &'a str) -> Result<&'a str,String> {
    if !s.bytes().all(|b| b.is_ascii_digit()) {return Err("magnitud inválida".into());}
    let n=s.trim_start_matches('0');
    if n.is_empty() {return Err("magnitud nula".into());}
    Ok(n)
}

// T-CCAC-04. One physical batch. The caller owns its arbitrary-precision cursor.
fn op_segmento(c:&BTreeMap<String,String>)->Result<String,String>{
    let pending=campo_u128(c,"pendiente")?;
    let limit=campo_opcional_u128(c,"capacidad")?.unwrap_or(pending);
    let mut available=limit.min(pending);
    // Calibrate on a single indivisible operation. A host interval schedules
    // batches only, it never ends a proof or prescribes a time budget.
    if let Some(samples)=campo_opcional_u128(c,"observados")? {
        let elapsed=campo_u128(c,"duracion_ns")?;
        let interval=campo_u128(c,"intervalo_ns")?;
        let rate=if samples==0 {1} else if elapsed==0 || interval==0 {
            samples.saturating_mul(2)
        } else {
            (interval.saturating_mul(samples)/elapsed).max(1)
        };
        available=available.min(rate);
    }
    if let Some(bytes)=campo_opcional_u128(c,"memoria")? {
        let fixed=campo_u128(c,"fijo")?;
        let unit=campo_u128(c,"unidad")?;
        let caps=[("memoria".into(),bytes)].into_iter().collect();
        let demand=[("memoria".into(),DemandaLineal{fijo:fixed,por_unidad:unit})].into_iter().collect();
        available=cap_dinamica(&caps,&demand,available);
    }
    let count=if available==0 {0} else {
        segmentos(&Dominio::nuevo(0,pending)?,available).next().ok_or("segmento vacío")?.magnitud()
    };
    let state=if count==0 {"SUSPENDIDA"} else {"SEGMENTO"};
    Ok(format!(r#"{{"estado":"{state}","cantidad":"{count}"}}"#))
}

fn op_cap_dinamica(c:&BTreeMap<String,String>)->Result<String,String>{
    let mb=campo_u128(c,"memoria_mb")?;
    let memory=if mb==0 {campo_u128(c,"memoria_total")?/8}
        else {mb.checked_mul(1<<20).ok_or("memoria fuera de representación")?};
    let canvas=memoria_buffers(campo_u128(c,"ancho")?,campo_u128(c,"alto")?,
        campo_u128(c,"bytes_pixel")?,1).ok_or("búfer fuera de representación")?;
    let unit=campo_u128(c,"bytes_celda")?;
    if unit==0 {return Err("demanda por región nula".into());}
    let fixed=canvas.checked_add(campo_u128(c,"bytes_fijo")?).ok_or("demanda fuera de representación")?;
    let caps=[("memoria".into(),memory)].into_iter().collect();
    let demand=[("memoria".into(),DemandaLineal{fijo:fixed,por_unidad:unit})].into_iter().collect();
    let max_cells=cap_dinamica(&caps,&demand,u128::MAX);
    let physical=busqueda_binaria_magnitud(u32::MAX as u128,|g| g.pow(3)<=max_cells);
    if physical==0 {return Ok(r#"{"estado":"SUSPENDIDA","motivo":"memoria insuficiente para una región"}"#.into());}
    let optional=|key:&str| c.get(key).filter(|s|!s.is_empty()).map(|s|magnitud_decimal(s)).transpose();
    let dim=optional("dimension")?.ok_or("falta dimensión")?;
    let auto=physical.min(dim.parse().unwrap_or(u128::MAX)).to_string();
    let logical=optional("solicitado")?.unwrap_or(&auto);
    let draw=physical.min(dim.parse().unwrap_or(u128::MAX))
        .min(logical.parse().unwrap_or(u128::MAX))
        .min(optional("dibujo")?.and_then(|d|d.parse().ok()).unwrap_or(u128::MAX));
    let grouped=logical!=draw.to_string();
    Ok(format!(r#"{{"estado":"CONCEDIDA","logical":"{logical}","draw":"{draw}","grouped":{grouped},"memoria":"{memory}"}}"#))
}

pub fn core_despachar(nombre: &str, args: &str) -> String {
    let campos = match campos_planos(args) { Some(c) => c, None => return denegada("demanda mal formada") };
    let r = match nombre {
        "acoplamiento" => op_acoplamiento(&campos),
        "segmento" => op_segmento(&campos),
        "cap_dinamica" => op_cap_dinamica(&campos),
        _ => Err("operación desconocida".to_string()),
    };
    r.unwrap_or_else(|motivo| denegada(&motivo))
}

#[no_mangle]
pub extern "C" fn core_call(name: *const c_char, args: *const c_char) -> *mut c_char {
    if name.is_null() || args.is_null() { return std::ptr::null_mut(); }
    let (n, a) = unsafe { (CStr::from_ptr(name).to_string_lossy(), CStr::from_ptr(args).to_string_lossy()) };
    match CString::new(core_despachar(&n, &a)) { Ok(s) => s.into_raw(), Err(_) => std::ptr::null_mut() }
}

#[no_mangle]
pub extern "C" fn core_free(p: *mut c_char) {
    if !p.is_null() {
        unsafe { let _ = CString::from_raw(p); }
    }
}
