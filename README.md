# Experiment Implementation

### Exact Mathematics · Computational Independence · Coupled Architecture

![Status](https://img.shields.io/badge/status-experimental-8B5CF6) ![Mathematics](https://img.shields.io/badge/arithmetic-exact-087F8C) ![C++](https://img.shields.io/badge/C%2B%2B-23-2563EB) ![Architecture](https://img.shields.io/badge/architecture-coupled-DB2777)

**Foundational research document — v0\.1\.0**
**Author:** Ilver Villasmil — SPARTACO
**Status:** Experimental research and architectural specification · December 2026

> Mathematics defines the relation. Implementation preserves it. Computation evaluates it. Hardware determines the available resources. Representation makes the result visible.

## 01\. Abstract

Experiment Implementation investigates an architecture in which mathematical definitions remain independent of the computational instruments, physical resources, execution strategies and graphical systems used to evaluate and represent them\. Its central objective is to preserve exact mathematical semantics while permitting independent evolution of each computational responsibility\.

The experimental program focuses on integer and rational arithmetic, exact geometric addressing, resource\-aware execution, structural reduction, cumulative conservation, and faithful graphical projection\. It draws on the SPARTACO research program, particularly T\-TAC, T\-PART, T\-RACI, T\-REIM, T\-CAS and T\-CCAC\. These are research components to be integrated and evaluated, not claims of completed integration in this repository\.

## 02\. Why this repository exists

A mathematical expression can be correct while its implementation overflows, rounds, exhausts memory or exceeds the resolution of a display\. These are different phenomena and must be assigned to different responsibilities\.

For example, the expression $K=B^3$ does not become invalid when a machine cannot materialize its result\. Likewise, an integer does not cease to belong to a geometric domain because its individual position cannot be distinguished on a screen\.

The research question is therefore:

**How can a computational system preserve exact mathematical relations while independently adapting their execution and representation to finite physical resources?**

This repository is an experimental environment for investigating that question\. It is not a replacement for SPARTACO’s existing mathematical engines or certification authority\.

## 03\. Foundational principles

|Principle                    |Architectural consequence                                                                     |
|-----------------------------|----------------------------------------------------------------------------------------------|
|Mathematical independence    |Physical capacity does not redefine a mathematical domain.                                    |
|Fidelity                     |The implementation preserves the original relation and its domain conditions.                 |
|Exactness                    |Integer and rational results are retained without rounding.                                   |
|Instrumental independence    |Arithmetic libraries may evolve without changing the mathematical definition.                 |
|Physical adaptation          |Resource grants govern execution, not mathematical validity.                                  |
|Conservation                 |Completed contributions remain available for continuation.                                    |
|Non-reiteration              |Reuse valid results when their identity, dependencies and coverage match.                     |
|Representational independence|Graphics consume mathematical results rather than reconstructing them from approximate pixels.|
|Coupling by responsibility   |Components cooperate through explicit contracts without assuming one another’s authority.     |

## 04\. Architecture of coupled responsibilities

```mermaid
flowchart TD
    M["01 · MATHEMATICS<br/>Definitions · relations · domain"] --> I["02 · EXACT IMPLEMENTATION<br/>Faithful translation"]
    T["ARITHMETIC INSTRUMENTS<br/>GMP · exact types"] --> I
    I --> C["03 · COMPUTATION<br/>Evaluation of the relation"]
    H["PHYSICAL RESOURCES<br/>RAM · storage · CPU · energy"] --> A["Resource admission · AARC"]
    A --> C
    O["OPTIMIZATION<br/>T-REIM · T-RACI"] --> C
    C <--> S["CONSERVATION<br/>T-CAS · T-CCAC"]
    C --> R["04 · EXACT RESULT<br/>Identity · values · coverage"]
    R --> V["05 · REPRESENTATION<br/>T-TAC · pixels · refinement"]
    P["Display · GPU · viewport"] --> V
    classDef math fill:#dbeafe,stroke:#2563eb,color:#172554
    classDef tools fill:#ede9fe,stroke:#7c3aed,color:#2e1065
    classDef physical fill:#ffedd5,stroke:#ea580c,color:#431407
    classDef calc fill:#ccfbf1,stroke:#0d9488,color:#134e4a
    classDef visual fill:#fce7f3,stroke:#db2777,color:#500724
    class M,I math
    class T,O tools
    class H,A,P physical
    class C,S,R calc
    class V visual
```

The primary sequence is **mathematics → implementation → computation → result → representation**\. Instruments, resources and optimization complement that sequence\. They do not redefine it\.

### Responsibility contract

|Component                 |Owns                                         |Must not own                         |
|--------------------------|---------------------------------------------|-------------------------------------|
|Mathematical specification|Relations, hypotheses, domains               |RAM limits or display policy         |
|Exact implementation      |Semantic translation                         |Arbitrary magnitude restrictions     |
|Arithmetic instruments    |Exact operations and storage types           |Mathematical definitions             |
|Resource manager          |Physical grants and admission                |Primality or mathematical validity   |
|Execution and optimization|Evaluation, scheduling, equivalent algorithms|Changes to mathematical meaning      |
|Conservation              |Checkpoints and exact accumulated state      |Unverified completion claims         |
|Representation            |Projection, resolution, interaction          |Independent arithmetic classification|

## 05\. Mathematical fidelity

Let $F:D\\to R$ be a mathematical function and $I\_F$ its reference implementation\. For valid inputs and completed exact evaluations, the fidelity contract is

$$I\_F&#40;x&#41;=F&#40;x&#41;,\\qquad x\\in D\.$$

For an optimized implementation $I\_F^\{&#40;j&#41;\}$, the required invariant is

$$I\_F^\{&#40;j&#41;\}&#40;x&#41;=I\_F&#40;x&#41;=F&#40;x&#41;\.$$

This is a specification obligation\. Equivalence must be justified mathematically and checked experimentally; the notation alone does not establish correctness of a program\.

### 05\.1\. Literal translation

The cube address is

$$n=L\+x\+By\+B^2z\.$$

A reference C\+\+23 expression is:

```cpp
template<class Z>
Z address(const Z& L, const Z& B,
          const Z& x, const Z& y, const Z& z) {
    return L + x + B*y + B*B*z;
}
```

The type `Z` must satisfy the exact integer contract\. A generic template alone does not guarantee exactness\.

### 05\.2\. Necessary adaptation

C\+\+ uses `^` for XOR, not exponentiation\. Thus $K=B^3$ is translated as:

```cpp
template<class Z>
Z cardinality(const Z& B) {
    return B * B * B;
}
```

An instrument\-specific equivalent may use GMP’s `mpz_pow_ui`\. The reference relation remains unchanged\.

### 05\.3\. Arithmetic instruments

```cpp
#include <gmpxx.h>
using Z = mpz_class;
using Q = mpq_class;
```

These types supply arbitrary\-precision integer and rational arithmetic subject to available resources and library/platform constraints\. They are instruments, not the mathematical domain itself\.

For $r=1/3$, `Q(1, 3)` preserves the rational value\. A binary floating\-point approximation is not the exact rational result\. Irrational expressions require other exact representations, such as symbolic or algebraic objects, when exact evaluation is required\.

## 06\. Exact geometry and co\-coupling

For $B\\in\\mathbb N\_\{\>0\}$, $L\\in\\mathbb Z$ and $0\\le x,y,z<B$, define

$$n=L\+x\+By\+B^2z,\\qquad K=B^3\.$$

The cube addresses the interval $&#91;L,L\+B^3&#41;$ bijectively\. Its toroidal address is

$$u=x,\\qquad v=y\+Bz,\\qquad n=L\+u\+Bv\.$$

The inverse is

$$x=u,\\quad y=v\\bmod B,\\quad z=\\lfloor v/B\\rfloor\.$$

The normalized coordinates are exact rational tuples:

$$\\left&#40;\\frac\{x\}\{B\},\\frac\{y\}\{B\},\\frac\{z\}\{B\}\\right&#41;,\\qquad
\\left&#40;\\frac\{u\}\{B\},\\frac\{v\}\{B^2\}\\right&#41;\.$$

The latter expresses toroidal angles in turns\. Trigonometric embedding and perspective may require approximate graphical evaluation, without changing the underlying exact address\.

```mermaid
flowchart LR
    N["Integer identity n"] --> C["Cube<br/>x, y, z"]
    N --> T["Torus<br/>u, v"]
    C <-->|"Exact bijection"| T
    C --> G["Physical projection"]
    T --> G
    classDef exact fill:#dbeafe,stroke:#2563eb,color:#172554
    classDef graphic fill:#fce7f3,stroke:#db2777,color:#500724
    class N,C,T exact
    class G graphic
```

### 06\.1\. A large domain is not a large materialization

For $B=50,000,000,000$,

$$B^3=125,000,000,000,000,000,000,000,000,000,000\.$$

The cardinality requires 107 bits, or 14 bytes of binary magnitude\. This excludes object overhead and computation workspace\. Storing this cardinality is fundamentally different from storing or classifying every member of the domain\.

## 07\. Physical capacity and controlled open failure

Let $H$ denote a resource grant, including active memory, persistent storage and any authorized time or energy budget\. Execution is modeled as

$$E&#40;I\_F,x,H&#41;\.$$

If execution completes exactly, its result must equal $F&#40;x&#41;$\. Otherwise the system returns an explicit execution state, not a fabricated mathematical value\.

The proposed **Controlled Open Failure** policy preserves a valid mathematical request when physical execution cannot proceed\. This term is specific to this research and is not security fail\-open behavior\.

```mermaid
stateDiagram-v2
    [*] --> Accepted
    Accepted --> Running: resources admitted
    Accepted --> Suspended: insufficient resources
    Running --> Completed: exact result committed
    Running --> Suspended: checkpoint committed
    Suspended --> Running: resources granted
    Running --> Failed: unrecoverable execution error
    Accepted --> Failed: execution setup error
    Completed --> [*]
```

Invalid mathematical inputs are rejected separately\. A checkpoint is promised only when its storage and integrity can actually be secured\. Resource exhaustion must not silently turn an unknown result into zero, composite, false or nonexistent\.

No fixed numeric maximum is imposed by the mathematical specification beyond its genuine domain conditions\. Every physical machine still has finite resources, including the resources needed to store the input itself\. Arbitrarily large finite integers are distinct from infinity as a symbolic mathematical object\.

### 07\.1\. Resource model for cubing

For a positive integer $B$ with bit length $b$,

$$2^\{b\-1\}\\le B<2^b\\implies \\operatorname\{bits\}&#40;B^3&#41;\\le3b\.$$

The magnitude of the output therefore requires at most $\\lceil3b/8\\rceil$ bytes\. This is not a bound on total execution memory\. Admission must also account for operands, temporary products, allocator overhead and algorithm workspace\.

## 08\. Conservation and segmentation

For a finite interval $&#91;A,U&#41;$, choose boundaries $A=s\_0<s\_1<\\cdots<s\_m=U$ according to admitted resources\. Then

$$&#91;A,U&#41;=\\bigsqcup\_\{k=0\}^\{m\-1\}&#91;s\_k,s\_\{k\+1\}&#41;\.$$

For an operation with an exact associative composition $\\oplus$ and identity $e$,

$$R\_0=e,\\qquad R\_\{k\+1\}=R\_k\\oplus F&#40;&#91;s\_k,s\_\{k\+1\}&#41;&#41;\.$$

If $F$ respects that decomposition, $R\_m=F&#40;&#91;A,U&#41;&#41;$\. Segmentation is not automatically valid for every operation: its composition law must be established\.

For large integer addition in base $\\beta$, exact block execution uses

$$t\_i=a\_i\+b\_i\+c\_i,\\quad r\_i=t\_i\\bmod\\beta,\\quad c\_\{i\+1\}=\\lfloor t\_i/\\beta\\rfloor\.$$

The carry and committed blocks preserve continuity\. For multiplication, a block convolution and exact carry propagation can be investigated; external storage and workspace must be admitted independently\.

### 08\.1\. T\-CCAC resource accounting

$$M\_\{active\}\+M\_\{retained\}\+M\_\{commit\}\+M\_\{auxiliary\}\\le M\_\{granted\}\.$$

The experimental planner must measure or justify each term, avoid double\-counting shared buffers, and preserve the request if admission fails\. Persistent storage has its own budget\.

## 09\. Structural arithmetic instead of unnecessary enumeration

The following relationships are drawn from the existing SPARTACO research discussion\. Integration and performance remain experimental\.

For prime $q$, let $W\_q=\\prod\_\{p<q,\\ p\\text\{ prime\}\}p$\. The exclusive composite family is

$$D\_q=\{qk:k\\ge q,\\ \\gcd&#40;k,W\_q&#41;=1\}\.$$

For $I=&#91;L,U&#41;$, define $a=\\max&#40;q,\\lceil L/q\\rceil&#41;$ and $b=\\lfloor&#40;U\-1&#41;/q\\rfloor$\. If $a\>b$, occupation is zero\. Otherwise

$$O\_q&#40;I&#41;=\\sum\_\{d\\mid W\_q\}\\mu&#40;d&#41;\\left&#40;\\left\\lfloor\\frac b d\\right\\rfloor\-\\left\\lfloor\\frac\{a\-1\}d\\right\\rfloor\\right&#41;\.$$

T\-PART supplies disjoint families; T\-RACI supplies occupation and incremental conservation; T\-REIM supplies structural reductions\. In particular, with $C\_d=\\lfloor b/d\\rfloor\-\\lfloor&#40;a\-1&#41;/d\\rfloor$,

$$C\_d=0\\implies C\_\{dm\}=0\\quad&#40;m\\ge1&#41;\.$$

The first member of $D\_q$ is $q^2$\. For a semi\-open interval, families with $q^2\\ge U$ contribute nothing\. This relation allows activation without evaluating a square root; complete coverage of relevant primes is still required for an exact prime count\.

$$\\pi&#40;I&#41;=\\max&#40;0,U\-\\max&#40;L,2&#41;&#41;\-\\sum\_\{q\\text\{ prime\},\\ q^2<U\}O\_q&#40;I&#41;\.$$

For a rectangular cube region, occupation is the sum over its exact arithmetic row intervals, not over a falsely assumed contiguous interval\. Structural counting and enumeration will be compared rather than assuming either is universally faster\.

## 10\. Rational conservation and physical representation

A region of cardinality $K\>0$ with exact occupation $P$ retains the pair $&#40;P,K&#41;$, representing $\\rho=P/K$\. No decimal expansion is required\.

For positive denominators,

$$\\frac ab\>\\frac cd\\iff ad\>bc\.$$

For disjoint regions, aggregate density is

$$\\rho=\\frac\{\\sum\_i P\_i\}\{\\sum\_i K\_i\}\.$$

Unreduced fractions are acceptable when their meaning is preserved\. A color intensity may be projected as $\\lfloor255P/K\\rfloor$ for $0\\le P\\le K$\. This bounded integer is a visual output, not a substitute for the exact count\.

### 10\.1\. Resolution\-independent partition

For $1\\le G\\le B$, define $a\_i=\\lfloor iB/G\\rfloor$ for $0\\le i\\le G$\. Each region has exact cardinality

$$K\_\{ijk\}=&#40;a\_\{i\+1\}\-a\_i&#41;&#40;a\_\{j\+1\}\-a\_j&#41;&#40;a\_\{k\+1\}\-a\_k&#41;\.$$

By telescoping,

$$\\sum\_\{i,j,k=0\}^\{G\-1\}K\_\{ijk\}=B^3\.$$

The region partition preserves the complete domain even when individual elements cannot be displayed\. A mixed region must not be presented as an individually certified prime\.

```mermaid
flowchart LR
    E["Exact counts<br/>P, K"] --> Q["Rational relation<br/>P/K"] --> V["Visual projection<br/>pixels and colors"]
    V -. "Selection requests exact identity" .-> E
    classDef exact fill:#ccfbf1,stroke:#0d9488,color:#134e4a
    classDef visual fill:#fce7f3,stroke:#db2777,color:#500724
    class E,Q exact
    class V visual
```

## 11\. Language and portability strategy

|Technology                     |Proposed responsibility                                                 |
|-------------------------------|------------------------------------------------------------------------|
|C++23                          |Reference formulas, exact native computation and optimized equivalents  |
|GMP or equivalent exact backend|Integer and rational instruments                                        |
|Rust                           |Existing native mathematical and resource capabilities where applicable |
|WebAssembly                    |Candidate browser deployment of native arithmetic                       |
|JavaScript                     |Interaction, transport, scheduling of visual work and result consumption|
|WebGL / GLSL                   |Physical projection and rendering                                       |
|Python                         |Existing integration and independent auditing where appropriate         |

A common mathematical source is intended to serve mobile, desktop and larger systems through platform\-specific builds and resource adapters\. Portability, backend availability and distributed execution must be tested; they are not guaranteed by choosing C\+\+ alone\.

## 12\. Proposed repository organization

```text
Experiment-Implementation/
├── README.md
├── theory/          # Mathematical specifications and proofs
├── mathematics/     # Reference relations
├── instruments/     # Exact arithmetic backend contracts
├── resources/       # Physical resource adapters
├── execution/       # Admission, evaluation and continuity
├── optimization/    # Equivalent execution strategies
├── representation/  # Graphical consumers
├── experiments/     # Reproducible experimental protocols
└── evidence/        # Measurements, logs and counterexamples
```

This is a proposed logical organization, not a claim that these directories or modules already exist\. Existing SPARTACO capabilities should be reused through documented interfaces rather than duplicated\.

## 13\. Experimental protocol

All experiments must record source revision, input, platform, compiler, arithmetic backend, resource grant, output, execution state, elapsed time, peak memory and reproducible commands where applicable\. Energy claims require actual measurements or clearly labeled models\.

|ID |Experiment                             |Acceptance criterion                                                |
|---|---------------------------------------|--------------------------------------------------------------------|
|E01|Literal formula vs optimized equivalent|Exact agreement on reference cases                                  |
|E02|Integer and rational fidelity          |No loss of integer units or rational identity                       |
|E03|Cube–torus addressing                  |Exact inverse and round-trip identity                               |
|E04|Regional partition                     |Sum of cardinalities equals $B^3$                                   |
|E05|Resource exhaustion                    |Explicit state; no fabricated result                                |
|E06|Segmented addition and multiplication  |Exact agreement with independent reference                          |
|E07|Checkpoint and resume                  |No omitted or duplicated committed contributions                    |
|E08|T-PART occupation                      |Agreement with independent small-domain enumeration                 |
|E09|Structural reduction                   |Exact equality and measured cost comparison                         |
|E10|Rational graphical projection          |Exact source counts survive rendering and selection                 |
|E11|Non-reiteration                        |Instrumented reuse of valid completed results                       |
|E12|Platform portability                   |Equivalent exact outputs across tested builds                       |
|E13|Physical capacity                      |Measured memory and workspace vs admitted resources                 |
|E14|Failure injection                      |Invalid checkpoints rejected; valid requests preserved when possible|

**Current evidence status:** these are planned experiments\. No benchmark, platform certification or implementation result is asserted by this foundational README\.

## 14\. Research governance

Changes to mathematical definitions, arithmetic instruments, execution policies and graphical projection must be documented separately\. An optimization must identify its preserved invariant, assumptions and evidence\. Physical constraints must identify their origin and scope\. Comments should describe technical responsibilities and reproducible findings rather than substitute opinion for mathematical reasoning\.

Artificial magnitude ceilings must not be introduced into mathematical definitions to accommodate a particular machine\. Genuine domain conditions, library limits, resource grants and security requirements must remain explicit and correctly scoped\.

The research welcomes independent verification, counterexamples and reproducible falsification\. A failed experiment is evidence for refinement, not a reason to alter the meaning of its mathematical inputs\.

## 15\. Objective and conclusion

Experiment Implementation aims to establish a coupled computational architecture in which the mathematical relation is stable, the instruments are replaceable, the execution is resource\-aware, the results are conserved, and the representation is faithful\.

The intended outcome is not unlimited physical computation\. It is a system without arbitrary mathematical ceilings, capable of distinguishing exact definition, completed evaluation, partial progress, physical suspension and visual projection\.

> The result is a claim. The certificate is the evidence. Verify the mathematics.

**Ilver Villasmil — SPARTACO**
*Experimental research · Foundational specification · 2026*
