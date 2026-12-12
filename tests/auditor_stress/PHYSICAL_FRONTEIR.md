## SPARTACO — Experiment Implementation

Registro experimental 02 · Frontera física, conservación del cálculo y continuidad adaptativa

Autor de la arquitectura matemática: Ilver Villasmil · SPARTACO
Fecha: 11 de diciembre de 2026
Estado: estrés de raíz entera completado hasta 15\.000 millones de bits; continuidad adaptativa pendiente de integración y validación\.
Ubicación: tests/PHYSICAL\_FRONTIER\.md
Antecedente: Registro experimental 01\.

> Una interrupción física no constituye un veredicto matemático. La capacidad disponible determina la ejecución, no la verdad de la relación calculada.

### 1. Propósito y método

La primera etapa estableció una base exacta FDP–TANA, su instrumentación C\+\+23/GMP y la refinación conservativa de relaciones\. La segunda conserva esa base y aumenta deliberadamente la magnitud hasta observar una interrupción\. No busca certificar primos gigantes ni simular ataques criptográficos: caracteriza la capacidad de cálculo y la demanda física de operaciones concretas antes de incorporar la administración adaptativa\.

Se conservan las pruebas originales en tests/auditor/\. El nuevo instrumento tests/auditor\_stress/ acepta la longitud binaria mediante Integer, evitando la conversión anterior a int con std::stoi\. Los tamaños ensayados son puntos experimentales, no máximos matemáticos\. La precisión arbitraria significa anchura variable, no capacidad física infinita\.

### 2. Entorno realmente utilizado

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

### 3. Archivos, conexión y trazabilidad

|Archivo                                 |Responsabilidad                                                                                              |
|----------------------------------------|-------------------------------------------------------------------------------------------------------------|
|`modules/auditor/mathematics.hpp`       |Relaciones exactas FDP–TANA y refinaciones REF-01–05; sin cambios en este ensayo.                            |
|`modules/auditor/arithmetic.hpp`        |Contratos de enteros de precisión arbitraria y operaciones exactas.                                          |
|`modules/auditor/arithmetic.cpp`        |`power`, `isqrt`, `power_mod`, operaciones GMP. `isqrt` invoca `mpz_sqrt`.                                   |
|`tests/auditor_stress/ext.cpp`          |Construcción de operandos, comprobaciones, cronómetro y estado matemático.                                   |
|`tests/auditor_stress/run.sh`           |Compilación, escalamiento, hashes, GNU time y registro.                                                      |
|`.github/workflows/auditor-extremes.yml`|Descubrimiento universal recursivo de `tests/**/run.sh`, según configuración acordada; no decide matemáticas.|

Hashes del registro:

2df6b1a17172c5558b8a073fc5097d7197714fd63233f657eafa40a7fb37141e  modules/auditor/arithmetic\.hpp
e561bf80847af648a2788bad5a30efa15b6d87bb520455b774759e0adf4e7f27  modules/auditor/arithmetic\.cpp
f02d88835363aeecdb62d49a646fadd3781e0ef9b001b09ab627ea4e6b5ae401  modules/auditor/mathematics\.hpp
4371d58456158c6c6d043b30bcd666a80f00177bef114e9ce3a1dfef1f7e2a0b  tests/auditor\_stress/ext\.cpp
b722335b9d12218c036a21d4d07dfb29b62dcfa4db40fdc14977cc9b1af58e55  tests/auditor\_stress/run\.sh

Se inspeccionaron SPARTACO\_STRESS\_TEST\.zip, EXPERIMENT\-IMPLEMENTATION\-refinado\.zip, EXPERIMENT\_refinado/mathematics\.hpp y el registro 01\. Los hashes locales de ext\.cpp y del encabezado refinado coinciden con el log\. El run\.sh del ZIP precede a la corrección de invocación sin argumentos; el hash publicado corresponde a la revisión ejecutada, no se dispone de esa revisión completa localmente\. Las mediciones proceden del log aportado por el autor y la captura IMG\_9955\.png, no de una nueva ejecución ni de una descarga autenticada de GitHub\. La discrepancia de procedencia TANA del registro 01 sigue pendiente\.

### 4. Operación efectivamente realizada

Para cada longitud b, se materializa N = 2^b − 1 mediante potencia entera exacta\. Se verifica bit\_length&#40;n&#41;==b, se calcula r = floor&#40;sqrt&#40;N&#41;&#41; y se comprueba:

$$r^2\\le N<&#40;r\+1&#41;^2\.$$

El código es:

const Integer n=power&#40;Integer&#40;2&#41;,b&#41;\-1;
bool ok=bit\_length&#40;n&#41;==b;
const auto r=isqrt&#40;n&#41;;
ok=ok && r*r<=n && &#40;r\+1&#41;*&#40;r\+1&#41;\>n;

El cronómetro empieza antes de construir N: mide construcción, raíz y comprobación, no solamente mpz\_sqrt\. ok=1 y código 0 indican que las postcondiciones se cumplieron\. La raíz es relevante para TANA porque delimita la cobertura de posibles divisores primos, pero aquí no se enumeran ni excluyen esos divisores\. No se ejecuta el cierre integral FDP–TANA ni se certifica primalidad\.

### 5. Resultados reales

|Bits          |Tiempo interno (s)|Tiempo externo (s)|Usuario (s)|Sistema (s)|RSS (KiB) |Resultado                |
|-------------:|-----------------:|-----------------:|----------:|----------:|---------:|-------------------------|
|1.000.000.000 |20,0829           |20,09             |18,66      |1,42       |860.708   |ok=1, 0                  |
|2.000.000.000 |42,9364           |42,95             |39,59      |3,34       |1.750.808 |ok=1, 0                  |
|5.000.000.000 |114,365           |114,40            |105,85     |8,50       |4.426.008 |ok=1, 0                  |
|10.000.000.000|247,556           |247,63            |229,27     |18,24      |8.769.344 |ok=1, 0                  |
|15.000.000.000|384,345           |384,46            |356,09     |27,77      |13.416.160|ok=1, 0                  |
|20.000.000.000|—                 |—                 |—          |—          |—         |Interrumpido; trabajo 143|

Datos CSV\. Los valores ausentes no se sustituyen por cero ni por estimaciones\.

Tiempo real de raíz

Memoria real de raíz

El caso de 15\.000 millones de bits tarda 6 min 24,345 s y alcanza 13\.738\.147\.840 bytes de RSS &#40;12,795 GiB&#41;\. Multiplica por 15 la longitud máxima del ensayo anterior de raíz\. El entero N tiene 4\.515\.449\.935 dígitos decimales; su almacenamiento binario mínimo es 1\.875\.000\.000 bytes\. No se convirtió N a texto decimal: la longitud se deriva de floor&#40;b log10&#40;2&#41;&#41;\+1 para esta familia\. La magnitud de 20\.000 millones tendría 6\.020\.599\.914 dígitos, pero no produjo resultado final\.

<img width="1320" height="2422" alt="image" src="https://github.com/user-attachments/assets/8d2976d5-0a1b-4443-b0d6-1548e6cd17f5" />

### 6. Frontera observada y diagnóstico

La captura completa muestra código 143 &#40;no 14&#41;\. Convencionalmente 143 = 128 \+ 15, compatible con SIGTERM\. No identifica por sí solo el emisor ni la causa; también podría ser un código explícito\. No aparece END ni STATUS del caso de 20\.000 millones\. No se registra un resultado falso ni una contradicción matemática\.

La demanda RSS medida respecto al payload mínimo es 7,05; 7,17; 7,25; 7,18; 7,33 veces respectivamente\. Una extrapolación proporcional desde el último punto da 18,32 GB para 20\.000 millones, superior a los 16,76 GB de RAM total\. Es una hipótesis de presión física, no una medición ni una cota garantizada\. RSS no equivale a memoria total del grupo ni incluye todo el swap\. La frontera observada es éxito a 15\.000 millones e interrupción a 20\.000 millones en esta ejecución; no establece un máximo exacto ni monotonicidad de éxito\.

El siguiente diagnóstico debe registrar límites y eventos de cgroup visibles, memoria pico, swap, señales y estado del supervisor fuera del proceso sometido a estrés\. No se dispone de evidencia final de OOM\. Hugeexp, Fermat y dense no llegaron a ejecutarse en este trabajo; deben aislarse en subcarpetas con run\.sh independientes, manteniendo el YAML universal y el ejecutor común con otro nombre\.

### 7. Qué hemos resuelto y qué no

La base exacta materializa y opera sobre enteros de magnitud extrema sin techo manual de bits en el test\. La separación de matemática, instrumentos y ejecución ha permitido cambiar el tamaño del experimento sin cambiar las relaciones\. El registro 01 conserva las 60\.217 comprobaciones y la refinación Fermat de 393,862 s a 0,716006 ms en 250\.000 bits de la familia Mersenne; no se atribuye esa aceleración a paralelismo ni se extrapola a toda entrada\.

Persisten el enlace racional, las premisas de identidad negativa y la ruptura física controlada de GMP del registro 01\. Tampoco existe aún un checkpoint persistente del cálculo de raíz en este ejecutor\. No se ha demostrado que la operación de 20\.000 millones sea realizable con la misma RAM mediante la futura arquitectura; ese es el siguiente objetivo experimental\.

### 8. Fundamentos existentes y responsabilidades futuras

|Fundamento|Responsabilidad en la siguiente etapa                            |Estado                                                                                          |
|----------|-----------------------------------------------------------------|------------------------------------------------------------------------------------------------|
|TCRC      |Medir capacidad asignable y admitir demandas con cotas válidas   |Fuente existente `core/TCRC.md`, `core/tcrc.hpp`, `core/tcrc.cpp`; no integrado aquí            |
|T-CCAC    |Cuantificar capacidad dinámica, estática, procesual y acumulativa|Prototipo `T_CCAC_revision/ttac_ccac.js`; no integrado en C++23                                 |
|T-ICF     |Particionar el dominio sin perder cobertura                      |Formulación del programa de investigación; integración pendiente                                |
|T-CAS     |Consolidar resultados parciales y conservar estado suficiente    |Formulación del programa de investigación; integración pendiente                                |
|AARC      |Seleccionar variantes factibles de ejecución                     |`core/administrador_responsabilidades.rs`, candidato independiente según encabezado; no ejecutor|

TCRC establece, bajo sus premisas de cooperación, capacidad estable y cotas válidas, sum&#40;c\_i&#41; ≤ C y sum&#40;m\_i&#41;\+R ≤ M\. No reserva físicamente RAM por sí mismo\. T\-CCAC permite distinguir memoria activa W, retenida S, auxiliar A y consolidación J: una etapa es admisible si A\+S\+W\+J ≤ M\. Las mediciones RSS anteriores orientan el diseño, pero no son cotas universales\. El prototipo T\-CCAC exige composición válida y declara persistencia atómica pendiente; no se le atribuye una capacidad de reanudación que aún no implementa\.

### 9. Segmentación inteligente: conservar, congelar, liberar, continuar

La propuesta del autor consiste en no repetir el trabajo consolidado\. Para un dominio de 20\.000 millones de unidades con 15\.000 millones ya consolidadas, la cobertura pendiente es de 5\.000 millones\. En un dominio divisible en intervalos, I=&#91;0,20\.000\.000\.000&#41;, I1=&#91;0,15\.000\.000\.000&#41;, I2=&#91;15\.000\.000\.000,20\.000\.000\.000&#41;, se conserva I=I1 ⊔ I2\. Si F admite composición exacta, F&#40;I&#41;=F&#40;I1&#41; ⊕ F&#40;I2&#41;\. La condición de composición es imprescindible\.

Distinción crítica: la raíz de un entero de 15\.000 millones de bits no es automáticamente el 75 % del cálculo de la raíz de otro entero de 20\.000 millones\. El ensayo actual construye operandos distintos\. Para reutilizar resultados se necesita una recurrencia o un estado suficiente que conecte ambos problemas\. Tampoco basta suspender un proceso con SIGSTOP: eso no libera sus páginas de memoria\. Congelar aquí significa consolidar estado lógico, persistirlo, verificarlo, liberar memoria activa y reanudar desde ese estado\.

Ejemplo exacto de continuidad de raíz &#40;propuesta para validar&#41;

Procesar el radicando por pares de bits, desde el más significativo\. Sea P el prefijo procesado, r su raíz entera y d=P−r², con 0≤d≤2r\. Al incorporar un par a∈\{0,1,2,3\}, P’=4P\+a\. Definir D=4d\+a y elegir ε=1 si D≥4r\+1; en caso contrario ε=0\. Entonces:

$$r’=2r\+\\varepsilon,\\qquad d’=D\-\\varepsilon&#40;4r\+1&#41;\.$$

Por expansión, P’=r’²\+d’\. Si ε=0, D≤4r y d’≤2r’; si ε=1, 0≤d’≤8r\+3−&#40;4r\+1&#41;=4r\+2=2r’\. Se conserva exactamente el invariante de raíz\. El estado &#40;posición,r,d,identidad del operando&#41; permite continuar sin repetir pares ya consolidados\. Para N=2^b−1 y longitudes pares, los prefijos de unos coinciden; reutilizar un estado de 15\.000 millones de bits es matemáticamente posible con esta recurrencia, pero el ensayo anterior no guardó ese estado\. El algoritmo por pares puede resultar demasiado lento y su estado también crece; estudiar bloques y algoritmos externos eficientes es obligatorio\. No se propone sustituir GMP sin comparación\.

Otra variante a medir es mpz\_sqrtrem, que devuelve raíz y residuo\. La equivalencia N=r²\+d, 0≤d≤2r evita reconstrucciones redundantes si se confía en el contrato del instrumento; una auditoría independiente debe conservar la comprobación de la identidad, contabilizando su coste\. No se ha medido esta variante\.

### 10. Contrato de congelamiento y reanudación

flowchart TD
A&#91;Solicitud matemática e identidad&#93; –\> B&#91;TCRC: capacidad física&#93;
B –\> C&#91;T\-CCAC: demanda y tamaño de etapa&#93;
C –\> D&#91;T\-ICF: segmento admisible&#93;
D –\> E&#91;Cálculo exacto&#93;
E –\> F&#91;T\-CAS: verificar y consolidar estado&#93;
F –\> G&#91;Persistencia atómica y verificación&#93;
G –\> H&#91;Liberar memoria activa&#93;
H –\> I\{Cobertura completa?\}
I –\>\|No\| B
I –\>\|Sí\| J&#91;Resultado exacto&#93;
AARC&#91;AARC: variantes factibles&#93; –\> C

El checkpoint debe contener identidad del problema, versión de relación y algoritmo, frontera exacta, estado suficiente, evidencia de cobertura, formato y hash de integridad\. Persistir atómicamente antes de liberar; validar al recuperar\. Un hash detecta alteraciones accidentales, no autentica por sí solo una fuente hostil\. Si la etapa se interrumpe antes de consolidar, recuperar el último checkpoint válido; solo la etapa no consolidada puede requerir repetición\. No prometer cero repetición ante cualquier caída\. El almacenamiento persistente también es finito y debe contabilizarse\. Si el resultado o estado no cabe, considerar representación externa exacta o suspensión explícita, nunca fabricar un veredicto\.

### 11. Programa de implementación y aceptación

### 12. Completar las modalidades independientes del estrés y diagnosticar SIGTERM sin modificar la matemática\.

### 13. Proponer modules/auditor/resources\.hpp y resources\.cpp:

 capacidad observada, demanda, admisión, liberación y evidencia; conservar contratos de TCRC y separar cotas de estimaciones\.
16. Implementar la continuidad de cálculo en una capa separada: estados, segmentos, consolidación, persistencia y recuperación\. No introducir máximos arbitrarios de bits ni convertir falta de recursos en composición o primalidad\.
17. Medir variantes exactas de raíz, memoria reutilizable y temporales; posteriormente integrar selección AARC\. No confundir optimización matemática con física\.
18. Comparar sobre el mismo entorno, entradas y postcondiciones: implementación original frente a optimizada\. Registrar tiempo, RSS, memoria del grupo, almacenamiento, trabajo repetido y trabajo conservado\.
19. Ensayar interrupciones controladas antes y después de consolidar, corrupción de checkpoint y cambios de capacidad\. Verificar equivalencia con ejecución continua\. Intentar 20\.000 millones y superiores sin declarar éxito antes de obtenerlo\.

Los nombres de nuevos archivos son propuestas, no archivos ya creados\. El objetivo no es eliminar la finitud física, sino desacoplar la magnitud matemática de la memoria simultánea cuando la estructura del cálculo lo permita\. La optimización debe preservar la fórmula, las premisas, la cobertura y la evidencia\.

12. Conclusión

SPARTACO ha verificado una raíz entera sobre un operando de 15\.000\.000\.000 bits en un entorno virtual de cuatro CPU lógicas y aproximadamente 16,76 GB de RAM\. La interrupción a 20\.000 millones identifica un problema operativo que debe investigarse, no un límite del dominio matemático\. La arquitectura siguiente tiene ahora una línea base cuantificada para estudiar conservación, reutilización, congelamiento y continuidad adaptativa\. Este documento no modifica código ni añade resultados experimentales inexistentes\.

## Experimental revision: real auditor, restored historical sweep

The original sweep is retained in both runners\. Larger cases after a failed case are not executed within that modality; other modalities are attempted if the runner survives\. Previous specialized materialization is not a GMP benchmark\. Historical original runner &#40;SHA\-256 b722335b9d12218c036a21d4d07dfb29b62dcfa4db40fdc14977cc9b1af58e55&#41;:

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

Original direct cases and history retained\. Managed root uses four independently admitted stages &#40;construct, sqrt, lower, upper&#41;; other modes use construct and compute\. Native local GMP limb checkpoints retain actual n and r, with 64\-bit length, not portable across limb ABI\. Demand is minimum payload, not a certified RSS bound; admission is cooperative\. Resume via SPARTACO\_RESUME\_DIR on same ABI and trusted storage; no cryptographic payload integrity\. No intra\-GMP segmentation\. C\+\+23 smoke tests passed for all four modes; Rust compiler unavailable locally, extreme run pending\. Previous historical timings are not comparable without accounting for checkpoint I/O\.

## 2026\-12\-12 — direct frontier

20,000,000,000 bits: ok=1, exit=0, elapsed=616\.19 s, peak RSS=15621348 KiB\. 50,000,000,000 bits: interrupted after construct\_begin, exit=143; cause and peak unknown\. The direct baseline is preserved\. Managed v4 connects the same C\+\+ instrument to original AARC, with atomic stage boundaries and estimated demand; it does not yet subdivide GMP calls\.

## Registro experimental 03 — Auditor extremo independiente, revisión v5

**Fecha:** 12 de diciembre de 2026\. **Autor de la arquitectura:** Ilver Villasmil\.

**Repositorio:** `ilvervillasmil-ctrl/EXPERIMENT-IMPLEMENTATION`\. Laboratorio experimental independiente que incorpora componentes de investigación SPARTACO\.

**Fuente:** registro de GitHub Actions aportado por el autor, `SPARTACO Universal Test Runner`, `Add files via upload #19`, trabajo `tests/auditor_stress`\. Resultado: succeeded\. Duración total: 5 h 37 min 45 s &#40;20\.265 s&#41;; paso experimental: 5 h 37 min 37 s\. Rust estable 1\.100\.1 &#40;20ddd0171, 2026\-11\-25&#41;; 55 advertencias de código no utilizado, sin errores de compilación\. No se ha descargado ni autenticado externamente el registro\.

### 03\.1\. Integración y trazabilidad

El test independiente ejecuta el instrumento real y utiliza el administrador original\. La unidad de admisión registrada es `atomic_operation`: cuatro fases para root y dos para las otras modalidades\. La prueba inicial root de 131 bits completó las cuatro fases y el recibo administrativo; también se registró una suspensión inicial de control\.

```text
6e4cb134dfc902703c80e4691bfcc2aede268aa5bf6d537cc694c00534768246  core/administrador_responsabilidades.rs
516197b495781a6bbabefcb7068ace9546ec0c9c116a239b3b8dd2949408bea0  tests/auditor_stress/run.sh
e561bf80847af648a2788bad5a30efa15b6d87bb520455b774759e0adf4e7f27  modules/auditor/arithmetic.cpp
2df6b1a17172c5558b8a073fc5097d7197714fd63233f657eafa40a7fb37141e  modules/auditor/arithmetic.hpp
f02d88835363aeecdb62d49a646fadd3781e0ef9b001b09ab627ea4e6b5ae401  modules/auditor/mathematics.hpp
dda6f832fcb61a0fc76c3a767ee1f7d22143d27f5d9fc19863f5eab8480b19bb  tests/auditor_stress/experiment.rs
df2ea1f1b528471abc672cf1ac6917631704eb5969fff748b9f74533d12b8afc  tests/auditor_stress/observation.rs
4c287794dbc73201817a64279cc81956b48430365cf0dff4b6ab0238b86d7536  tests/auditor_stress/ext.cpp
```

### 03\.2\. Root: tiempos por fase &#40;segundos&#41;

|Bits       |Construct|Sqrt  |Lower|Upper|Suma  |RSS máximo (KiB)|
|----------:|--------:|-----:|----:|----:|-----:|---------------:|
|1000000000 |8.44     |5.90  |2.49 |2.58 |19.41 |650968          |
|2000000000 |17.76    |13.06 |5.14 |5.28 |41.24 |1300500         |
|5000000000 |46.12    |36.05 |13.81|14.35|110.33|3197756         |
|10000000000|100.71   |76.05 |29.07|30.14|235.97|6328268         |
|15000000000|156.48   |119.19|45.51|47.32|368.50|9755144         |

RSS por fase &#40;KiB&#41;:

|Bits       |Construct|Sqrt   |Lower  |Upper  |
|----------:|--------:|------:|------:|------:|
|1000000000 |650968   |523808 |554832 |615820 |
|2000000000 |1300500  |1043088|1091020|1213076|
|5000000000 |3197756  |2645004|2663544|2968540|
|10000000000|6328268  |5278348|5236452|5846996|
|15000000000|9755144  |7789612|8085412|9001020|

### 03\.3\. Hugeexp y Fermat

Tiempos de fases en segundos; RSS máximo por fase en KiB\. Todos los casos de la tabla terminaron con código 0\. Fermat registró `fermat_condition=0 expected=0`\.

|Modalidad|Bits       |Construct|Compute|Suma  |RSS construct|RSS compute|
|---------|----------:|--------:|------:|-----:|------------:|----------:|
|hugeexp  |1000000000 |8.45     |4.82   |13.27 |651084       |248228     |
|hugeexp  |2000000000 |17.76    |9.65   |27.41 |1300524      |492320     |
|hugeexp  |5000000000 |46.00    |24.07  |70.07 |3197908      |1224752    |
|hugeexp  |10000000000|100.38   |48.19  |148.57|6328176      |2445368    |
|hugeexp  |15000000000|156.44   |72.27  |228.71|9754856      |3665976    |
|fermat   |1000000000 |8.46     |0.15   |8.61  |651136       |248216     |
|fermat   |2000000000 |17.79    |0.29   |18.08 |1300596      |492140     |
|fermat   |5000000000 |45.99    |0.73   |46.72 |3197820      |1224536    |
|fermat   |10000000000|100.39   |1.44   |101.83|6328196      |2445368    |
|fermat   |15000000000|156.71   |2.17   |158.88|9754940      |3665896    |

### 03\.4\. Dense: frontera procesual

|Bits   |Construct (s)|Compute (s)|RSS construct (KiB)|RSS compute (KiB)|
|------:|------------:|----------:|------------------:|----------------:|
|4096   |0.00         |0.03       |3940               |4460             |
|50000  |0.00         |16.27      |4248               |7500             |
|100000 |0.00         |84.32      |4276               |10728            |
|250000 |0.00         |759.25     |4236               |20528            |
|500000 |0.00         |3418.51    |4448               |36580            |
|1000000|0.00         |14291.91   |4620               |69468            |

Dense suma 18570\.29 s de cálculo &#40;91\.64% del trabajo completo&#41;\. El último caso tarda 3 h 58 min 11,91 s\. No se observa subdivisión interna de compute\.

### 03\.5\. Comparación con control directo

Control directo previo del 12 de diciembre, segunda ejecución &#40;12:40:32 UTC&#41;, según registro histórico de conversación\. Los tiempos administrados son sumas de GNU time de las fases, no tiempos integrales del caso\.

|Bits       |Directo (s)|Administrado (s)|Reducción observada (%)|
|----------:|----------:|---------------:|----------------------:|
|1000000000 |21.90      |19.41           |11.37                  |
|2000000000 |46.62      |41.24           |11.54                  |
|5000000000 |122.10     |110.33          |9.64                   |
|10000000000|260.16     |235.97          |9.30                   |
|15000000000|406.27     |368.50          |9.30                   |

Media aritmética de reducciones: 10\.23%\. No es una aceleración causal certificada: faltan control de entorno y medición integral de la sobrecarga administrativa\. El control directo previo completó 20\.000 millones en 619,95 s, RSS 15\.533\.872 KiB; 50\.000 millones terminó con código 143 durante construct, causa no determinada\.

### 03\.6\. Admisión, consolidación y suspensión

21 casos extremos completados &#40;5 root, 5 hugeexp, 5 fermat, 6 dense&#41;, más la prueba inicial\. Tres suspensiones extremas a 20\.000 millones, código 75; 50\.000 y 100\.000 millones diferidos en esas modalidades\. El workflow termina correctamente\.

```text
TCCAC frontier=0 remaining=4 admissible=4 unit=atomic_operation
ADMITTED
COMMITTED frontier=4
RECOVERED frontier=4
TEMPORARIES_DROPPED
PERMIT_RELEASED
COMPLETED_REAL
```

En los casos suspendidos: `admissible=0`, `SUSPENDED frontier=0`\. No se observa admisión parcial positiva ni recuperación tras una caída real\. Los recibos acreditan consolidación y recuperación en el recorrido ejecutado, no tolerancia universal a fallos\.

### 03\.7\. Demanda física y límites del adaptador

- El modelo de construcción declara 0,8 bytes por bit más 16\.777\.216 bytes\. A 20\.000 millones exige 16\.016\.777\.216 bytes; la suspensión es administrativa, no una nueva frontera matemática ni prueba de insuficiencia física inevitable\.
- A 15\.000 millones root, construct alcanza 9\.755\.144 KiB de pico y termina con VmRSS de 61\.820 KiB\. La liberación entre fases es observable; el pico de construcción sigue prácticamente igual al directo\.
- Dense a un millón declara 17\.577\.216 bytes y alcanza 69\.468 KiB &#40;71\.135\.232 bytes&#41;, 4,05 veces lo admitido\. La demanda no es una cota garantizada\.
- El cgroup del agente pasa de aproximadamente 0,858 GB a 6,442 GB antes de suspender root y alcanza 9,937 GB antes del último Fermat completado\. Los límites visibles indican max=max\. No se distingue memoria anónima de caché ni se acredita fuga; registrar memory\.stat, MemAvailable, espacio libre y retención de checkpoints\.
- El modelo admite grupos de operaciones completas; no segmenta internamente GMP\. La mejora pendiente es exponer unidades ejecutables menores sin alterar las relaciones matemáticas, calibrar demanda por modalidad y contabilizar tiempo y almacenamiento\.

### 03\.8\. Dictamen y siguiente ensayo

La revisión v5 valida la compilación e integración independiente, ejecución real de las cuatro modalidades y suspensión controlada con continuidad del barrido\. No supera la frontera directa anterior de 20\.000 millones\. La duración total está dominada por dense; evitar repetir el barrido completo durante la depuración, utilizando casos focalizados y conservando las magnitudes históricas para la validación final\. No modificar el administrador original, otros tests ni los motores matemáticos para corregir el adaptador experimental\. Este registro añade evidencia histórica; no introduce cambios de código ni resultados de nuevas ejecuciones\.
