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
/// El presupuesto limita nodos visitados, no tiempo. Profundidad acotada a 128.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
pub fn optimizar(objetos: &[ObjetoFisico], tareas: &[Responsabilidad], presupuesto: u64)
    -> Result<Resultado, &'static str> {
    if tareas.len() > 128 { return Err("profundidad excedida"); }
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
    let mut s = Busqueda { recursos, tareas, uso: BTreeMap::new(), ruta: Vec::new(), mejor: None, restantes: presupuesto, cortado: false };
    s.buscar(0,0);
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
    mejor: Option<Plan>, restantes: u64, cortado: bool,
}

// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// PART 5 — MOTOR INTERNO DE BUSQUEDA Y ESPECIALIZACION FUNCIONAL
// T-IRF / T-AFA / T-MAC / T-EX / T-COT / T-OPT / T-PRES.
// Explora las asignaciones mediante busqueda recursiva con poda.
// Evalua la compatibilidad funcional, controla las demandas acumuladas
// y descarta las alternativas incompatibles o de coste no competitivo.
// Conserva el mejor plan encontrado y restaura el estado de cada rama,
// sin imponer una distribucion fisica ni una especializacion predefinida.
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
impl Busqueda<'_> {
    fn buscar(&mut self, i: usize, coste: u128) {
        if self.restantes == 0 { self.cortado = true; return; }
        self.restantes -= 1;
        if self.mejor.as_ref().is_some_and(|p| coste >= p.coste) { return; }
        if i == self.tareas.len() { self.mejor = Some(Plan { asignaciones: self.ruta.clone(), coste }); return; }
        let tarea = &self.tareas[i];
        let mut variantes = tarea.variantes.clone();
        let id = tarea.identidad.clone();
        variantes.sort_by(|a,b| (a.coste,&a.identidad).cmp(&(b.coste,&b.identidad)));
        for v in variantes {
            if self.cortado { break; }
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
            for (k,_,n) in &cambios { self.uso.insert(k.clone(),*n); }
            self.ruta.push((id.clone(),v.objeto.clone(),v.identidad));
            self.buscar(i+1,coste+u128::from(v.coste));
            self.ruta.pop();
            for (k,a,_) in cambios { if a == 0 { self.uso.remove(&k); } else { self.uso.insert(k,a); } }
        }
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
