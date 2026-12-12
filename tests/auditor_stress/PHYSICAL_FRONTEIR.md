SPARTACO — Experiment Implementation

Registro experimental 02 · Frontera física, conservación del cálculo y continuidad adaptativa

Autor de la arquitectura matemática: Ilver Villasmil · SPARTACO
Fecha: 11 de diciembre de 2026
Estado: estrés de raíz entera completado hasta 15.000 millones de bits; continuidad adaptativa pendiente de integración y validación.
Ubicación: tests/PHYSICAL_FRONTIER.md
Antecedente: Registro experimental 01.

> Una interrupción física no constituye un veredicto matemático. La capacidad disponible determina la ejecución, no la verdad de la relación calculada.

01. Propósito y método

La primera etapa estableció una base exacta FDP–TANA, su instrumentación C++23/GMP y la refinación conservativa de relaciones. La segunda conserva esa base y aumenta deliberadamente la magnitud hasta observar una interrupción. No busca certificar primos gigantes ni simular ataques criptográficos: caracteriza la capacidad de cálculo y la demanda física de operaciones concretas antes de incorporar la administración adaptativa.

Se conservan las pruebas originales en tests/auditor/. El nuevo instrumento tests/auditor_stress/ acepta la longitud binaria mediante Integer, evitando la conversión anterior a int con std::stoi. Los tamaños ensayados son puntos experimentales, no máximos matemáticos. La precisión arbitraria significa anchura variable, no capacidad física infinita.

02. Entorno realmente utilizado

|Recurso                                    |Evidencia del trabajo Update run.sh #7                          |
|-------------------------------------------|----------------------------------------------------------------|
|Ejecutor                                   |GitHub Actions, SPARTACO Universal Test Runner                  |
|Procesador identificado                    |AMD EPYC 9V74 80-Core Processor                                 |
|CPU lógicas visibles                       |4 (0–3)                                                         |
|Topología virtual                          |1 socket, 2 núcleos, 2 hilos por núcleo                         |
|RAM total                                  |16.759.431.168 bytes (15,61 GiB)                                |
|RAM disponible inicial, registro interno   |15.757.946.880 bytes (14,68 GiB)                                |
|RAM disponible, observación previa del YAML|15.762.157.568 bytes                                            |
|Swap total / usado inicialmente            |3.221.221.376 / 0 bytes                                         |
|Compilador                                 |GCC 15.2.0, C++23                                               |
|Sistema                                    |Linux 7.0.0-1020-azure, x86_64, virtualización Microsoft / AMD-V|
|Duración del trabajo / paso experimental   |22 min 46 s / 22 min 35 s                                       |



03. Archivos, conexión y trazabilidad

|Archivo                                 |Responsabilidad                                                                                              |
|----------------------------------------|-------------------------------------------------------------------------------------------------------------|
|`modules/auditor/mathematics.hpp`       |Relaciones exactas FDP–TANA y refinaciones REF-01–05; sin cambios en este ensayo.                            |
|`modules/auditor/arithmetic.hpp`        |Contratos de enteros de precisión arbitraria y operaciones exactas.                                          |
|`modules/auditor/arithmetic.cpp`        |`power`, `isqrt`, `power_mod`, operaciones GMP. `isqrt` invoca `mpz_sqrt`.                                   |
|`tests/auditor_stress/ext.cpp`          |Construcción de operandos, comprobaciones, cronómetro y estado matemático.                                   |
|`tests/auditor_stress/run.sh`           |Compilación, escalamiento, hashes, GNU time y registro.                                                      |
|`.github/workflows/auditor-extremes.yml`|Descubrimiento universal recursivo de `tests/**/run.sh`, según configuración acordada; no decide matemáticas.|

Hashes del registro:

2df6b1a17172c5558b8a073fc5097d7197714fd63233f657eafa40a7fb37141e  modules/auditor/arithmetic.hpp
e561bf80847af648a2788bad5a30efa15b6d87bb520455b774759e0adf4e7f27  modules/auditor/arithmetic.cpp
f02d88835363aeecdb62d49a646fadd3781e0ef9b001b09ab627ea4e6b5ae401  modules/auditor/mathematics.hpp
4371d58456158c6c6d043b30bcd666a80f00177bef114e9ce3a1dfef1f7e2a0b  tests/auditor_stress/ext.cpp
b722335b9d12218c036a21d4d07dfb29b62dcfa4db40fdc14977cc9b1af58e55  tests/auditor_stress/run.sh

Se inspeccionaron SPARTACO_STRESS_TEST.zip, EXPERIMENT-IMPLEMENTATION-refinado.zip, EXPERIMENT_refinado/mathematics.hpp y el registro 01. Los hashes locales de ext.cpp y del encabezado refinado coinciden con el log. El run.sh del ZIP precede a la corrección de invocación sin argumentos; el hash publicado corresponde a la revisión ejecutada, no se dispone de esa revisión completa localmente. Las mediciones proceden del log aportado por el autor y la captura IMG_9955.png, no de una nueva ejecución ni de una descarga autenticada de GitHub. La discrepancia de procedencia TANA del registro 01 sigue pendiente.

04. Operación efectivamente realizada

Para cada longitud b, se materializa N = 2^b − 1 mediante potencia entera exacta. Se verifica bit_length(n)==b, se calcula r = floor(sqrt(N)) y se comprueba:

$$r^2\le N<(r+1)^2.$$

El código es:

const Integer n=power(Integer(2),b)-1;
bool ok=bit_length(n)==b;
const auto r=isqrt(n);
ok=ok && r*r<=n && (r+1)*(r+1)>n;

El cronómetro empieza antes de construir N: mide construcción, raíz y comprobación, no solamente mpz_sqrt. ok=1 y código 0 indican que las postcondiciones se cumplieron. La raíz es relevante para TANA porque delimita la cobertura de posibles divisores primos, pero aquí no se enumeran ni excluyen esos divisores. No se ejecuta el cierre integral FDP–TANA ni se certifica primalidad.

05. Resultados reales

|Bits          |Tiempo interno (s)|Tiempo externo (s)|Usuario (s)|Sistema (s)|RSS (KiB) |Resultado                |
|-------------:|-----------------:|-----------------:|----------:|----------:|---------:|-------------------------|
|1.000.000.000 |20,0829           |20,09             |18,66      |1,42       |860.708   |ok=1, 0                  |
|2.000.000.000 |42,9364           |42,95             |39,59      |3,34       |1.750.808 |ok=1, 0                  |
|5.000.000.000 |114,365           |114,40            |105,85     |8,50       |4.426.008 |ok=1, 0                  |
|10.000.000.000|247,556           |247,63            |229,27     |18,24      |8.769.344 |ok=1, 0                  |
|15.000.000.000|384,345           |384,46            |356,09     |27,77      |13.416.160|ok=1, 0                  |
|20.000.000.000|—                 |—                 |—          |—          |—         |Interrumpido; trabajo 143|

Datos CSV. Los valores ausentes no se sustituyen por cero ni por estimaciones.

Tiempo real de raíz

Memoria real de raíz

El caso de 15.000 millones de bits tarda 6 min 24,345 s y alcanza 13.738.147.840 bytes de RSS (12,795 GiB). Multiplica por 15 la longitud máxima del ensayo anterior de raíz. El entero N tiene 4.515.449.935 dígitos decimales; su almacenamiento binario mínimo es 1.875.000.000 bytes. No se convirtió N a texto decimal: la longitud se deriva de floor(b log10(2))+1 para esta familia. La magnitud de 20.000 millones tendría 6.020.599.914 dígitos, pero no produjo resultado final.

<img width="1320" height="2422" alt="image" src="https://github.com/user-attachments/assets/8d2976d5-0a1b-4443-b0d6-1548e6cd17f5" />

06. Frontera observada y diagnóstico

La captura completa muestra código 143 (no 14). Convencionalmente 143 = 128 + 15, compatible con SIGTERM. No identifica por sí solo el emisor ni la causa; también podría ser un código explícito. No aparece END ni STATUS del caso de 20.000 millones. No se registra un resultado falso ni una contradicción matemática.

La demanda RSS medida respecto al payload mínimo es 7,05; 7,17; 7,25; 7,18; 7,33 veces respectivamente. Una extrapolación proporcional desde el último punto da 18,32 GB para 20.000 millones, superior a los 16,76 GB de RAM total. Es una hipótesis de presión física, no una medición ni una cota garantizada. RSS no equivale a memoria total del grupo ni incluye todo el swap. La frontera observada es éxito a 15.000 millones e interrupción a 20.000 millones en esta ejecución; no establece un máximo exacto ni monotonicidad de éxito.

El siguiente diagnóstico debe registrar límites y eventos de cgroup visibles, memoria pico, swap, señales y estado del supervisor fuera del proceso sometido a estrés. No se dispone de evidencia final de OOM. Hugeexp, Fermat y dense no llegaron a ejecutarse en este trabajo; deben aislarse en subcarpetas con run.sh independientes, manteniendo el YAML universal y el ejecutor común con otro nombre.

07. Qué hemos resuelto y qué no

La base exacta materializa y opera sobre enteros de magnitud extrema sin techo manual de bits en el test. La separación de matemática, instrumentos y ejecución ha permitido cambiar el tamaño del experimento sin cambiar las relaciones. El registro 01 conserva las 60.217 comprobaciones y la refinación Fermat de 393,862 s a 0,716006 ms en 250.000 bits de la familia Mersenne; no se atribuye esa aceleración a paralelismo ni se extrapola a toda entrada.

Persisten el enlace racional, las premisas de identidad negativa y la ruptura física controlada de GMP del registro 01. Tampoco existe aún un checkpoint persistente del cálculo de raíz en este ejecutor. No se ha demostrado que la operación de 20.000 millones sea realizable con la misma RAM mediante la futura arquitectura; ese es el siguiente objetivo experimental.

08. Fundamentos existentes y responsabilidades futuras

|Fundamento|Responsabilidad en la siguiente etapa                            |Estado                                                                                          |
|----------|-----------------------------------------------------------------|------------------------------------------------------------------------------------------------|
|TCRC      |Medir capacidad asignable y admitir demandas con cotas válidas   |Fuente existente `core/TCRC.md`, `core/tcrc.hpp`, `core/tcrc.cpp`; no integrado aquí            |
|T-CCAC    |Cuantificar capacidad dinámica, estática, procesual y acumulativa|Prototipo `T_CCAC_revision/ttac_ccac.js`; no integrado en C++23                                 |
|T-ICF     |Particionar el dominio sin perder cobertura                      |Formulación del programa de investigación; integración pendiente                                |
|T-CAS     |Consolidar resultados parciales y conservar estado suficiente    |Formulación del programa de investigación; integración pendiente                                |
|AARC      |Seleccionar variantes factibles de ejecución                     |`core/administrador_responsabilidades.rs`, candidato independiente según encabezado; no ejecutor|

TCRC establece, bajo sus premisas de cooperación, capacidad estable y cotas válidas, sum(c_i) ≤ C y sum(m_i)+R ≤ M. No reserva físicamente RAM por sí mismo. T-CCAC permite distinguir memoria activa W, retenida S, auxiliar A y consolidación J: una etapa es admisible si A+S+W+J ≤ M. Las mediciones RSS anteriores orientan el diseño, pero no son cotas universales. El prototipo T-CCAC exige composición válida y declara persistencia atómica pendiente; no se le atribuye una capacidad de reanudación que aún no implementa.

09. Segmentación inteligente: conservar, congelar, liberar, continuar

La propuesta del autor consiste en no repetir el trabajo consolidado. Para un dominio de 20.000 millones de unidades con 15.000 millones ya consolidadas, la cobertura pendiente es de 5.000 millones. En un dominio divisible en intervalos, I=[0,20.000.000.000), I1=[0,15.000.000.000), I2=[15.000.000.000,20.000.000.000), se conserva I=I1 ⊔ I2. Si F admite composición exacta, F(I)=F(I1) ⊕ F(I2). La condición de composición es imprescindible.

Distinción crítica: la raíz de un entero de 15.000 millones de bits no es automáticamente el 75 % del cálculo de la raíz de otro entero de 20.000 millones. El ensayo actual construye operandos distintos. Para reutilizar resultados se necesita una recurrencia o un estado suficiente que conecte ambos problemas. Tampoco basta suspender un proceso con SIGSTOP: eso no libera sus páginas de memoria. Congelar aquí significa consolidar estado lógico, persistirlo, verificarlo, liberar memoria activa y reanudar desde ese estado.

Ejemplo exacto de continuidad de raíz (propuesta para validar)

Procesar el radicando por pares de bits, desde el más significativo. Sea P el prefijo procesado, r su raíz entera y d=P−r², con 0≤d≤2r. Al incorporar un par a∈{0,1,2,3}, P’=4P+a. Definir D=4d+a y elegir ε=1 si D≥4r+1; en caso contrario ε=0. Entonces:

$$r’=2r+\varepsilon,\qquad d’=D-\varepsilon(4r+1).$$

Por expansión, P’=r’²+d’. Si ε=0, D≤4r y d’≤2r’; si ε=1, 0≤d’≤8r+3−(4r+1)=4r+2=2r’. Se conserva exactamente el invariante de raíz. El estado (posición,r,d,identidad del operando) permite continuar sin repetir pares ya consolidados. Para N=2^b−1 y longitudes pares, los prefijos de unos coinciden; reutilizar un estado de 15.000 millones de bits es matemáticamente posible con esta recurrencia, pero el ensayo anterior no guardó ese estado. El algoritmo por pares puede resultar demasiado lento y su estado también crece; estudiar bloques y algoritmos externos eficientes es obligatorio. No se propone sustituir GMP sin comparación.

Otra variante a medir es mpz_sqrtrem, que devuelve raíz y residuo. La equivalencia N=r²+d, 0≤d≤2r evita reconstrucciones redundantes si se confía en el contrato del instrumento; una auditoría independiente debe conservar la comprobación de la identidad, contabilizando su coste. No se ha medido esta variante.

10. Contrato de congelamiento y reanudación

flowchart TD
 A[Solicitud matemática e identidad] --> B[TCRC: capacidad física]
 B --> C[T-CCAC: demanda y tamaño de etapa]
 C --> D[T-ICF: segmento admisible]
 D --> E[Cálculo exacto]
 E --> F[T-CAS: verificar y consolidar estado]
 F --> G[Persistencia atómica y verificación]
 G --> H[Liberar memoria activa]
 H --> I{Cobertura completa?}
 I -->|No| B
 I -->|Sí| J[Resultado exacto]
 AARC[AARC: variantes factibles] --> C

El checkpoint debe contener identidad del problema, versión de relación y algoritmo, frontera exacta, estado suficiente, evidencia de cobertura, formato y hash de integridad. Persistir atómicamente antes de liberar; validar al recuperar. Un hash detecta alteraciones accidentales, no autentica por sí solo una fuente hostil. Si la etapa se interrumpe antes de consolidar, recuperar el último checkpoint válido; solo la etapa no consolidada puede requerir repetición. No prometer cero repetición ante cualquier caída. El almacenamiento persistente también es finito y debe contabilizarse. Si el resultado o estado no cabe, considerar representación externa exacta o suspensión explícita, nunca fabricar un veredicto.

11. Programa de implementación y aceptación

1. Completar las modalidades independientes del estrés y diagnosticar SIGTERM sin modificar la matemática.
2. Proponer modules/auditor/resources.hpp y resources.cpp: capacidad observada, demanda, admisión, liberación y evidencia; conservar contratos de TCRC y separar cotas de estimaciones.
3. Implementar la continuidad de cálculo en una capa separada: estados, segmentos, consolidación, persistencia y recuperación. No introducir máximos arbitrarios de bits ni convertir falta de recursos en composición o primalidad.
4. Medir variantes exactas de raíz, memoria reutilizable y temporales; posteriormente integrar selección AARC. No confundir optimización matemática con física.
5. Comparar sobre el mismo entorno, entradas y postcondiciones: implementación original frente a optimizada. Registrar tiempo, RSS, memoria del grupo, almacenamiento, trabajo repetido y trabajo conservado.
6. Ensayar interrupciones controladas antes y después de consolidar, corrupción de checkpoint y cambios de capacidad. Verificar equivalencia con ejecución continua. Intentar 20.000 millones y superiores sin declarar éxito antes de obtenerlo.

Los nombres de nuevos archivos son propuestas, no archivos ya creados. El objetivo no es eliminar la finitud física, sino desacoplar la magnitud matemática de la memoria simultánea cuando la estructura del cálculo lo permita. La optimización debe preservar la fórmula, las premisas, la cobertura y la evidencia.

12. Conclusión

SPARTACO ha verificado una raíz entera sobre un operando de 15.000.000.000 bits en un entorno virtual de cuatro CPU lógicas y aproximadamente 16,76 GB de RAM. La interrupción a 20.000 millones identifica un problema operativo que debe investigarse, no un límite del dominio matemático. La arquitectura siguiente tiene ahora una línea base cuantificada para estudiar conservación, reutilización, congelamiento y continuidad adaptativa. Este documento no modifica código ni añade resultados experimentales inexistentes.


## Experimental revision: real auditor, restored historical sweep

The original sweep is retained in both runners. Larger cases after a failed case are not executed within that modality; other modalities are attempted if the runner survives. Previous specialized materialization is not a GMP benchmark. Historical original runner (SHA-256 b722335b9d12218c036a21d4d07dfb29b62dcfa4db40fdc14977cc9b1af58e55):

```bash
#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."

# ╔══════════════════════════════════════════════════════╗
# ║ 01. UNIVERSAL EXPERIMENTAL EXECUTION                 ║
# ║     EJECUCIÓN EXPERIMENTAL UNIVERSAL                 ║
# ╚══════════════════════════════════════════════════════╝

if (($# == 0)); then
    status=0

    for modality in root hugeexp fermat dense; do
        echo "BEGIN EXPERIMENT: $modality"

        if bash "$0" "$modality"; then
            echo "COMPLETED: $modality"
        else
            rc=$?
            echo "INTERRUPTED: $modality status=$rc"
            status=1
        fi
    done

    exit "$status"
fi

mode="$1"
shift

case "$mode" in root|hugeexp|fermat|dense) ;; *) exit 2;; esac
if (($#==0)); then
  if [[ $mode == dense ]]; then set -- 4096 50000 100000 250000 500000 1000000
  else set -- 1000000000 2000000000 5000000000 10000000000 15000000000 20000000000 50000000000 100000000000; fi
fi
mkdir -p results/stress
exec > >(tee "results/stress/$mode.log") 2>&1
ulimit -c 0
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT
A=modules/auditor; T=tests/auditor_stress
${CXX:-g++} --version
uname -a; lscpu; free -b
for f in memory.max memory.current memory.events memory.swap.max cpu.max; do
  if [[ -r /sys/fs/cgroup/$f ]]; then echo "$f=$(cat /sys/fs/cgroup/$f)"; fi
done
sha256sum "$A"/{arithmetic.hpp,arithmetic.cpp,mathematics.hpp} "$T"/ext.cpp "$T"/run.sh
${CXX:-g++} -std=c++23 -O2 -Wall -Wextra -Werror -I"$A" "$T/ext.cpp" "$A/arithmetic.cpp" -lgmpxx -lgmp -o "$B/ext"
for bits in "$@"; do
  echo "CASE mode=$mode bits=$bits"
  rc=0
  /usr/bin/time -f 'elapsed=%e user=%U sys=%S RSS_KiB=%M exit=%x' "$B/ext" "$bits" "$mode" || rc=$?
  echo "STATUS mode=$mode bits=$bits code=$rc"
  if [[ -r /sys/fs/cgroup/memory.events ]]; then cat /sys/fs/cgroup/memory.events; fi
  if ((rc!=0)); then echo "FRONTIER_OBSERVED mode=$mode bits=$bits code=$rc; larger cases not executed"; exit "$rc"; fi
done
echo "ALL_REQUESTED_CASES_COMPLETED mode=$mode"

```

### Additive managed revision v3
Original direct cases and history retained. Managed root uses four independently admitted stages (construct, sqrt, lower, upper); other modes use construct and compute. Native local GMP limb checkpoints retain actual n and r, with 64-bit length, not portable across limb ABI. Demand is minimum payload, not a certified RSS bound; admission is cooperative. Resume via SPARTACO_RESUME_DIR on same ABI and trusted storage; no cryptographic payload integrity. No intra-GMP segmentation. C++23 smoke tests passed for all four modes; Rust compiler unavailable locally, extreme run pending. Previous historical timings are not comparable without accounting for checkpoint I/O.
