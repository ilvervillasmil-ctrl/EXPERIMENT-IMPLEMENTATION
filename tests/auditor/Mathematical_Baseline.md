SPARTACO — Experiment Implementation

Registro experimental 01 · Base matemática, fidelidad instrumental y refinación conservativa

Autor de la matemática de origen: Ilver Villasmil · SPARTACO
Fecha de corte: 11 de diciembre de 2026
Estado: base matemática experimental validada en los casos registrados; ejecución integral y administración física pendientes.
Ubicación propuesta: tests/MATHEMATICAL_BASELINE.md

> La capacidad física no redefine el dominio matemático. La ejecución debe conservar la relación, sus premisas y la evidencia de su resultado.

Este registro complementa el README fundacional, que declara un programa de investigación, no resultados ya medidos. Separa identidad matemática, implementación exacta, medición y trabajo futuro. No modifica el código ni atribuye novedad a identidades clásicas.

01. Objetivo y alcance

Determinar si una traducción exacta de FDP y TANA puede operar sobre magnitudes arbitrariamente grandes sin un techo numérico manual, identificar sus fallos y reducir el cálculo innecesario antes de optimizar recursos. La pregunta no es únicamente si la ecuación funciona, sino si toda la información que materializa es necesaria para la conclusión.

La precisión arbitraria significa que no se fija una anchura matemática de 32, 64 o 256 bits; no significa memoria infinita ni ejecución garantizada para todo entero finito. Los ensayos son de relaciones aisladas, no de un certificador integral de primalidad.

02. Fuentes y trazabilidad

Se inspeccionaron EXPERIMENT-IMPLEMENTATION-main 2.zip, EXPERIMENT-IMPLEMENTATION-refinado.zip, EXPERIMENT_refinado/refinement.diff, refinement_test.cpp, refinacion_matematica_pruebas.zip y el README incluido. Las mediciones principales proceden de los dos registros GitHub Actions suministrados por el autor; se transcriben sin interpolación en CSV. No se dispone de los logs originales descargados de GitHub ni de sus identificadores de ejecución. Los registros repetidos por cat no cuentan como nuevas pruebas.

Fuentes de OMEGA_SC-main 29.zip: modules/auditor/FDP.md, modules/om337/docs/TANA.md, modules/auditor/auditor_descarte.py. FDP y auditor coinciden con los hashes de procedencia declarados en el encabezado matemático. TANA disponible no coincide: declarado 504438bb629db39197bb351936109c01b7fb01702ee2ea7ae5e644aa9688c526, disponible c0c0c7f64c9fad244b4e52a194e4f14b6997e38b90c817d4ea151228fd532e75. Debe recuperarse la revisión exacta antes de afirmar fidelidad documental completa. El tratado disponible además advierte que se elaboró desde un resumen por ausencia de un original; conserva etiquetas PROVEN, EXTERNAL, VERIFIED, CONJECTURE y REFUTED. No se elevan estas últimas a teoremas.

03. Por qué FDP y TANA se acoplan

FDP (Deterministic Preliminary Filter — B1) proporciona evidencia elemental de divisibilidad. Su documento utiliza la secuencia (3,2,7,5) y el ejemplo $N=28+273+8=309=3\cdot103$: los factores presentes en los sumandos no determinan por sí solos los divisores de la suma. Un divisor propio encontrado certifica composición; no encontrarlo en esa lista no certifica primalidad.

En mathematics.hpp, FDP-01 proper_divisor expresa $1<d<N\land N\bmod d=0$; FDP-02 exact_quotient expresa $k=N/d$ bajo divisibilidad; FDP-03 scalar_product conserva $Nm=d(km)$; FDP-04 shift_residue conserva $(B+a)\bmod d=((B\bmod d)+(a\bmod d))\bmod d$. No existe aquí una ejecución integral del filtro secuencial B1.

TANA (Nodal–Algebraic Coupling Theorem) organiza restricciones sobre los posibles divisores primos de un candidato impar $N>1$:

$$\Omega_N={\ell\in\mathbb P:\ell^2\le N},\quad D_N={\ell\in\Omega_N:\ell\mid N}.$$

Una restricción válida $Q_i$ conserva $D_N\subseteq Q_i$. La intersección $M_i=M_{i-1}\cap Q_i$, con $M_0=\Omega_N$, mantiene $D_N\subseteq M_i$ y $M_i\subseteq M_{i-1}$. Si $M_i=\varnothing$, no existe divisor primo hasta la raíz y $N$ es primo. Una intersección vacía sin evidencia de cobertura no autoriza ese veredicto.

FDP aporta divisibilidad exacta; TANA aporta el marco de contracción y cierre. Pinza excluye intervalos; las relaciones de orden de Pocklington restringen progresiones; Lucas restringe clases según sus premisas. El acoplamiento útil combina restricciones diferentes, no repite dos cotas equivalentes. UIS aporta la identidad $N=2p+d$; las ramas $d=\pm1$ requieren un generador certificado y las condiciones específicas del tratado. No se confunde Fermat como condición aislada con una certificación completa.

flowchart TD
 FDP["FDP · divisibilidad exacta"] --> E["Evidencia de descarte"]
 UIS["UIS · estructura N=2p+d"] --> T["TANA · restricciones válidas"]
 E --> T
 P["Pinza · exclusión"] --> T
 L["Orden y Lucas · congruencias"] --> T
 T --> M["Intersección conservativa"]
 M --> C["Cierre si cobertura y premisas verificadas"]

El diagrama describe el fundamento de acoplamiento, no un ejecutor ya integrado.

04. Archivos y responsabilidades reales

|Archivo                                 |Responsabilidad                                                                                                                 |
|----------------------------------------|--------------------------------------------------------------------------------------------------------------------------------|
|`modules/auditor/mathematics.hpp`       |Plantillas de relaciones exactas, comentarios bilingües, FDP-01–04, UIS, F-01–32, MR, Lucas, Pinza y REF-01–05.                 |
|`modules/auditor/arithmetic.hpp`        |Contratos de Integer, Rational, radicales, conjuntos y operaciones exactas.                                                     |
|`modules/auditor/arithmetic.cpp`        |Implementación GMP, potencia entera, `power_mod`, gcd, raíz, inverso, descomposición 2-ádica.                                   |
|`modules/auditor/__init__.py`           |Archivo de paquete; no ejecutor integral.                                                                                       |
|`tests/auditor/arithmetic_test.cpp`     |19 aserciones y 10.000 comparaciones radicales.                                                                                 |
|`tests/auditor/revision_test.cpp`       |Comparaciones modulares, Lucas, descomposición, caracteres y Pinza.                                                             |
|`tests/auditor/check.cpp`               |20.580 comparaciones modulares y falsación contractual.                                                                         |
|`tests/auditor/ext.cpp`                 |Construye $2^b-1$, mide raíz, exponente modular y Fermat. Tiene modo `dense` no ejecutado por el script.                        |
|`tests/auditor/link.cpp`                |Intenta enlazar orden y negación racional.                                                                                      |
|`tests/auditor/mem.cpp`                 |Potencia entera bajo concesión física experimental.                                                                             |
|`tests/auditor/run.sh`                  |Compila C++23, registra entorno, hashes, tiempos, RSS y estados.                                                                |
|`.github/workflows/auditor-extremes.yml`|Orquestación CI. El ZIP conserva dispatch manual; la versión automática usada fue comunicada en conversación, no archivada aquí.|

flowchart LR
 M[mathematics.hpp] -->|ADL y tipos exactos| H[arithmetic.hpp]
 H --> A[arithmetic.cpp]
 A --> G[GMP]
 X[tests/auditor/*.cpp] --> M
 X --> H
 Y[GitHub Actions] --> S[run.sh]
 S --> X
 S --> R[results/report.log]

05. Intervenciones realizadas y justificación

1. Corrección sintáctica inicial: cierre de sum() antes de la productoria y cierres de mr_decomposition() y positive_identity(). Se separó el defecto de compilación de la validez matemática.
2. Conservación modular: $a^e\bmod N=\operatorname{power_mod}(a,e,N)$ y $\gcd(a^e-1,N)=\gcd((a^e\bmod N)-1,N)$, para $e\ge0,N>0$. La potencia literal de base 2 con exponente $N-1$ necesita exactamente $N$ bits; el residuo necesita como máximo la longitud de $N$. El instrumento mpz_powm ya existía. Se conserva power() para potencias enteras necesarias.
3. Refinación de relaciones: el diff anterior/refinado conserva la evaluación original de Fermat y MR con sufijo _original, agrega variantes y modifica el cierre de Pinza. No modifica los dos archivos aritméticos.

REF-01 · Fermat estructural (líneas 197–222 de la revisión refinada)

Si $N=2^b-1$, $b\ge2$, entonces $2^b\equiv1\pmod N$ y para $0<r<b$ se cumple $1<2^r<N$. Por tanto el orden de 2 es exactamente $b$. Escribiendo $N-1=kb+r$:

$$2^{N-1}\equiv1\pmod N\iff r=0\iff b\mid(2^b-2)\iff 2^b\equiv2\pmod b.$$

fermat_condition comprueba base 2 y $N>2$, descompone $N+1=2^b\cdot odd$ y exige odd==1. fermat_mersenne(b) evalúa la expresión reducida; fuera de esa familia se llama fermat_condition_original. La ruta simbólica requiere conocer la representación; la ruta entera medida incluye construir N y comprobarla. Para 250.000 bits el módulo reducido tiene 18 bits: reducción de longitud 13.888,89 veces. No es un test general de primalidad ni una aceleración universal de Fermat.

REF-02 · MR acumulativo (622–663)

Con $N-1=2^sd$, $d$ impar positivo, $X_0=a^d\bmod N$, $X_{r+1}=X_r^2\bmod N$. Por inducción $X_r=a^{2^rd}\bmod N$. Se conserva el testigo sin recalcular cada potencia. La nueva función verifica la descomposición exacta y excluye bases congruentes con 0, 1 o −1. Un retorno falso no certifica primalidad; también puede indicar premisa inválida. La futura API deberá distinguir estos estados.

REF-03 · Lucas modular (603–615)

Se conservan las identidades enteras $U_{2k}=U_kV_k$, $V_{2k}=V_k^2-2Q^k$, $U_{k+1}=(PU_k+V_k)/2$, $V_{k+1}=(DU_k+PV_k)/2$. Las variantes _mod reducen operandos y usan $2^{-1}\bmod N$ cuando $N>1$ impar y las mitades originales son exactas. No se ha medido una secuencia completa de Lucas ni integrado su certificador.

REF-04 · Caracteres (584–592)

Para primo impar certificado, $S(p)=\sum_{P=0}^{p-1}(\frac{P^2-4}{p})=-1$. Contar soluciones de $(P-y)(P+y)=4$ da $p-1$ pares y también $p+S(p)$; de ahí la identidad. character_sum_certified_prime devuelve −1 sin verificar el certificado: la premisa debe ser garantizada por el llamador. Nunca usar para certificar un candidato desconocido.

REF-05 · Pinza (669–695)

clamp_proper_exclusion usa $C=\min(B,N-1)$, comprueba 2 si corresponde y luego impares hasta C. Todo divisor par implica $2\mid N$. Conserva la exclusión de divisores propios y evita el falso rechazo de un primo cuando $B\ge N$. clamp_exclusion original permanece. El cierre requiere además $(B+1)^2>N$. La eliminación de todos los divisores compuestos exigiría cobertura completa de primos; no se implementó esa variante.

06. Protocolo reproducible y condiciones físicas

Desde la raíz, bash tests/auditor/run.sh; dependencias Linux: g++, libgmp-dev, GNU time. Compilación -std=c++23 -O2 -Wall -Wextra -Werror, enlace -lgmpxx -lgmp. Los casos de magnitud son objetivos de ensayo, no techos del auditor. ext.cpp usa std::stoi para b: es una frontera del arnés de pruebas, no del dominio matemático. El script no impone timeout local; GitHub tiene límites propios. No se midió energía ni versión exacta de GMP.

|Recurso             |Antes                    |Después      |
|--------------------|-------------------------|-------------|
|Compilador          |GCC 15.2.0               |GCC 15.2.0   |
|CPU                 |Intel Xeon Platinum 8370C|AMD EPYC 7763|
|CPU lógicas visibles|4                        |4            |
|RAM total bytes     |16758390784              |16759431168  |
|RAM disponible bytes|15609024512              |15783153664  |
|Swap bytes          |3221221376               |3221221376   |
|Arquitectura        |x86-64                   |x86-64       |

Son máquinas virtuales diferentes. No se conoce la concesión efectiva completa ni la frecuencia efectiva durante cada operación. Los cocientes temporales son observados, no una comparación estrictamente controlada en el mismo hardware. Las operaciones de control ayudan a interpretar el efecto. El cronómetro interno incluye construcción de N y evaluación; RSS es pico del proceso, no memoria exclusiva del algoritmo.

07. Resultados reales: Fermat

|Bits   |Antes (s) |Después (s)|Factor observado|RSS antes/después (KiB)|
|------:|---------:|----------:|---------------:|----------------------:|
|256    |5.4047e-05|5.1596e-05 |1.05            |4212/4304              |
|4,096  |0.0182872 |4.5254e-05 |404.10          |4280/4368              |
|50,000 |8.09985   |0.000119773|67,626.68       |4408/4380              |
|100,000|42.3369   |0.000226452|186,957.50      |4540/4484              |
|250,000|393.862   |0.000716006|550,081.98      |4760/4500              |

Tiempos Fermat

RSS Fermat

Todos los casos devolvieron ok=0: condición de Fermat falsa, no fallo de ejecución. El caso de 250.000 bits pasó de 393,862 s a 0,000716006 s. La reducción estructural está demostrada algebraicamente; la aceleración es medida. Los tiempos submilisegundo requieren repeticiones para estimar dispersión.

08. Controles de magnitud y memoria

|Operación        |Bits         |Antes (s) |Después (s)|RSS antes/después (KiB)|
|-----------------|------------:|---------:|----------:|----------------------:|
|Raíz             |1,000,000    |0.0126638 |0.0111507  |4896/4820              |
|Raíz             |10,000,000   |0.126749  |0.130311   |14088/14088            |
|Raíz             |100,000,000  |1.79724   |1.78175    |95880/95884            |
|Raíz             |1,000,000,000|23.9062   |23.4711    |860448/860744          |
|Exponente modular|1,000,000    |0.00923497|0.00961992 |4732/4784              |
|Exponente modular|10,000,000   |0.104313  |0.10866    |10364/10488            |
|Exponente modular|100,000,000  |1.26596   |1.2792     |78508/78448            |
|Exponente modular|1,000,000,000|15.0363   |15.1302    |647148/647112          |

Controles de tiempo

Controles de memoria

Raíz: $N=2^b-1$, $r=\lfloor\sqrt N\rfloor$, comprobación exacta $r^2\le N<(r+1)^2$. Exponente: $e=2^b-1$, $2^e\bmod7=2^{e\bmod3}\bmod7$. Todos devolvieron ok=1. En mil millones de bits la raíz refinada tardó 23,4711 s y alcanzó 840,57 MiB; el exponente modular 15,1302 s y 631,95 MiB. El módulo de este último es 7, no un entero de mil millones de bits.

Qué significa mil millones de bits

Para $N=2^{10^9}-1$ la longitud decimal es $\lfloor10^9\log_{10}2\rfloor+1=301.029.996$ dígitos. La magnitud binaria ocupa 125.000.000 octetos (119,21 MiB), sin contar metadatos, copias y temporales. No se imprimió la expansión decimal ni se certificó la primalidad de N. La raíz tiene 500 millones de bits. La prueba de Fermat de 250.000 bits corresponde a 75.258 dígitos decimales. La longitud de los operandos no predice por sí sola el coste de una relación.

09. Duración integral y evidencia de equivalencia

Duración del workflow

511 s frente a 68 s: ahorro observado de 443 s (86,69 %), incluyendo compilación y pruebas. Las operaciones de control grandes variaron aproximadamente entre −1,82 % y +1,05 %. No se atribuye toda diferencia al código por tratarse de CPU distintas.

Cada ejecución registra 19 aserciones, 10.000 comparaciones radicales, 26.691 modulares, 200 descomposiciones, 2.520 Lucas, 10 sumas de caracteres, 197 Pinza y 20.580 comparaciones modulares adicionales: 60.217 comprobaciones contabilizadas, más aserciones de frontera no cuantificadas. No necesariamente son casos únicos. No sumar el log duplicado.

El archivo experimental separado refinement_test.cpp no forma parte del run.sh de GitHub. Su cobertura y resultados deben registrarse separadamente. El registro local results.log informa 5.719 comparaciones Fermat/MR y 82.418 Lucas; el benchmark aislado de MR registra 0,332591/0,04695 ms (s=128), 12,7077/0,215975 ms (s=512), 159,359/0,685972 ms (s=1024). Estos datos son de otro entorno y no se mezclan con los gráficos GitHub. La sumatoria de caracteres para p=1.000.003 tardó 0,373505 s en el ensayo local; no hay tiempo medido de su variante constante.

10. Falsación: qué se solucionó y qué permanece

|Caso                              |Antes|Después|Interpretación                                                   |
|----------------------------------|-----|-------|-----------------------------------------------------------------|
|MR N=7,a=2,s=1,d=1                |1    |0      |Se valida la descomposición; 6 no es 2.                          |
|Identidad negativa N=71,u=-1,F=-72|1    |1      |Igualdad algebraica cierta, contrato positivo pendiente.         |
|RATIONAL_LINK                     |FAIL |FAIL   |Faltan definiciones de orden y negación unaria en arithmetic.cpp.|
|GMP bajo 64 MiB de espacio virtual|134  |134    |Aborto reproducido, no resultado matemático.                     |

La prueba mem.cpp intenta materializar $2^{10^9}$, que necesita 1.000.000.001 bits. ulimit -v 65536 limita espacio virtual, no RAM física exclusivamente. Ambos registros contienen GNU MP: Cannot allocate memory (size=8658960) y señal 6; RSS 55204/55280 KiB. El estado de shell 134 prevalece sobre el campo exit=0 de GNU time en ese caso. El fallo no es recuperado por el motor; el script lo aísla y continúa. succeeded de CI no significa ausencia de defectos: run.sh tolera los fallos extremos y el enlace racional. Debe añadirse un modo estricto que distinga fallos esperados, resultados falsos correctos y regresiones inesperadas.

11. Independencia matemática y fronteras instrumentales

No se agregó un límite manual de bits a las relaciones refinadas. GMP y C++ tienen límites de representación, asignación, contadores y espacio de direcciones. El máximo probado de una operación no es un máximo global. La cota estructural condicional de un mpz con campos int de 32 bits y limbs útiles de 64 bits es $(2^{31}-1)64=137438953408$ bits; no es garantía de asignación ni se ha comprobado el ABI de GMP en GitHub. Debe cuantificarse en la etapa instrumental, no imponerse como axioma matemático.

La matemática determina el dominio y la conclusión; la implementación selecciona una representación exacta; la ejecución consume recursos. Para una operación F y entrada x, el coste depende de la relación, la representación y el entorno, no únicamente de bits(x). La reducción estructural de Fermat es anterior a cualquier política de hardware; GMP realiza las operaciones exactas que quedan.

12. Siguiente etapa: optimización de una base ya operativa

Propuesta de secuencia, sin afirmar implementación existente:

1. Cerrar los defectos contractuales y racionales, verificar procedencia TANA y conservar una revisión de referencia inmutable. Diferenciar estado inválido, falso, verdadero, pendiente y fallo físico.
2. Medir demanda instrumental por operación: magnitud de entrada/salida, temporales, memoria activa y retenida, tiempos y contadores. No confundir bytes de magnitud con pico de ejecución. Registrar GMP, compilador, CPU y concesión efectiva.
3. Acoplar recursos mediante TCRC y T-CCAC: admisión previa según demanda y capacidad concedida, sin constantes arbitrarias. Si $D_{max}\le C$ la admisión es válida bajo el modelo; si $D_{min}>C$ la ruta directa no cabe; en incertidumbre refinar o suspender. No garantizar asignaciones solo por observar memoria libre.
4. Ejecución conservativa mediante T-ICF y T-CAS: segmentación únicamente con composición exacta demostrada; conservar frontera, identidad, dependencias y estado comprometido. T-CCAC contabiliza memoria activa, retenida, compromiso y auxiliares. Aislar abortos y preservar solicitud; Controlled Open Failure no es seguridad fail-open.
5. Optimización contextual mediante AARC y relaciones equivalentes, sin duplicar motores existentes. Investigar órdenes certificados, cadenas Lucas completas, Pocklington y Pinza restringida; aplicar T-REIM/T-RACI cuando corresponda a su dominio. Medir en la misma máquina ambas revisiones, alternar orden, repetir y registrar dispersión; incluir casos estructurales y no estructurales, verdaderos y falsos, entradas inválidas y certificados completos.
6. Representación posterior: T-TAC consume resultados exactos; no decide primalidad ni sustituye la aritmética por píxeles.

flowchart TD
 A["Base matemática · FDP/TANA/REF"] --> B["Instrumentos exactos · GMP"]
 B --> C["Demanda y admisión · TCRC/T-CCAC"]
 C --> D["Ejecución y continuidad · T-ICF/T-CAS"]
 E["Optimización contextual · AARC"] --> D
 D --> F["Resultado exacto + evidencia"]
 F --> G["Representación · T-TAC"]

Los archivos de recursos, ejecución y optimización aún no están presentes en este repositorio experimental. El README enumera E01–E14: E01/E09 tienen evidencia parcial de equivalencia y coste; E02 evidencia parcial (racionales pendientes); E05/E13 evidencian frontera física pero no recuperación; E12 evidencia entre builds y máquinas, no certificación de portabilidad universal. E03/E04/E06–E08/E10/E11/E14 quedan pendientes en esta campaña.

13. Criterio de refinación conservativa

Propuesta de trabajo T-RMC: bajo premisas verificadas H, $H(x)\Rightarrow F(x)=G(x)$. Conservar F, demostrar equivalencia, declarar dominio de G y mantener cobertura fuera de H. Reducir magnitud, reiteración o cardinalidad sin perder información necesaria. La equivalencia no implica coste idéntico ni demuestra por sí sola que G sea óptima. La selección de ruta y la administración física son responsabilidades posteriores; REF-01 ya incorpora una selección estructural exacta dentro de la relación experimental, decisión que deberá mantenerse explícita al separar capas.

14. Integridad y cierre

Hashes SHA-256 cotejados directamente con los ZIP y los registros GitHub:

|Archivo                            |Anterior                                                          |Refinado                                                          |
|-----------------------------------|------------------------------------------------------------------|------------------------------------------------------------------|
|`modules/auditor/arithmetic.hpp`   |`2df6b1a17172c5558b8a073fc5097d7197714fd63233f657eafa40a7fb37141e`|Idéntico                                                          |
|`modules/auditor/arithmetic.cpp`   |`e561bf80847af648a2788bad5a30efa15b6d87bb520455b774759e0adf4e7f27`|Idéntico                                                          |
|`modules/auditor/mathematics.hpp`  |`19b7fe385421607943714269d04b02bc9c3570801d696a8a03c9d76650466d15`|`f02d88835363aeecdb62d49a646fadd3781e0ef9b001b09ab627ea4e6b5ae401`|
|`tests/auditor/arithmetic_test.cpp`|`d106a48bd0eee9438aedf00b9af55dc213b30b5cc85b491403bdb58646cd0464`|Idéntico                                                          |
|`tests/auditor/revision_test.cpp`  |`6965a9627e0c0059e901916bbfec66659767bc64155a44a6940f10f275e4f865`|Idéntico                                                          |
|`tests/auditor/check.cpp`          |`eebf339e75872016f11231eec4d1c3174337d98a3361103edb6a9e83e8186ced`|Idéntico                                                          |
|`tests/auditor/ext.cpp`            |`38741ca23c3730833851edb4bf994ddfcd86764c1d8b4ff6102f7bae7acfc537`|Idéntico                                                          |
|`tests/auditor/link.cpp`           |`9b02e076a1e9852b7ca614c24e90a66e13d11e201d040a1681bf648558c6e0b5`|Idéntico                                                          |
|`tests/auditor/mem.cpp`            |`601e4449ea79d6fb8f27906be43ff87d182c2df16fc7db421ae809a9cc710884`|Idéntico                                                          |

Conclusión: se ha establecido una base de relaciones exactas, reproducida experimentalmente en dos ejecuciones GitHub, con operaciones de hasta mil millones de bits y una reducción estructural de Fermat de varios órdenes de magnitud. El siguiente objetivo es optimizar y conservar la ejecución sin alterar la autoridad matemática. No se afirma certificación integral de primos de esa magnitud ni capacidad física ilimitada. Este registro no ejecutó nuevas pruebas: analiza fuentes y mediciones existentes.
