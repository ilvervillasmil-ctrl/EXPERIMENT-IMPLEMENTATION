// # ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓                              
// # ▓╔════════════════════════════════════════════════════════════════════╗▓
// # ▓║                                                                    ║▓
// # ▓║                 OM 3 3 7   /   S P A R T A C O                     ║▓
// # ▓║          INDEPENDENT MATHEMATICAL EVIDENCE AUDITOR                 ║▓
// # ▓║               MATHEMATICAL AUDIT BY ELIMINATION                    ║▓
// # ▓║                  AUDITOR_DESCARTE  ·  v0.9.3                       ║▓
// # ▓║                                                                    ║▓
// # ▓╚════════════════════════════════════════════════════════════════════╝▓
// # ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// #
// # PROJECT:             OMEGA 337 / SPARTACO SECURITY
// # COMPONENT:           INDEPENDENT EVIDENCE VERIFIER
// # MODULE:              auditor_descarte.py
// # MODULE ID:           AUDITOR_DESCARTE
// # ARCHITECTURE:        MODULAR MATHEMATICAL VERIFICATION
// #
// # AUTHOR / IP OWNER:   Ilver Villasmil
// # COPYRIGHT:           (c) 2026 Ilver Villasmil
// #
// # MODULE VERSION:      0.9.3
// # CONTRACT VERSION:    1.0
// # CONTRACT SCHEMA:     VPSI-CONTRACT-1.0
// # DEVELOPMENT STATUS:  CONTINUOUS EVOLUTION
// # VISIBILITY:          PUBLIC CANDIDATE
// # ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// # ==============================================================================
// #  II. MATHEMATICAL FOUNDATION / FUNDAMENTO MATEMÁTICO
// # ==============================================================================
// #
// # For every integer N > 1:
// #
// #     PRIME(N) <=> NOT COMPOSITE(N)
// #
// # Esta equivalencia lógica no sustituye una demostración matemática.
// # La primalidad requiere evidencia suficiente para excluir rigurosamente
// # todos los casos de composición aplicables.
// #
// # The integer N is the single source of truth: every verdict is an exact
// # computation on N. Bits, digits and SHA-256(N) are derived from N alone.
// #
// # ==============================================================================
// #  III. EVIDENCE CHANNELS / VÍAS DE EVIDENCIA
// # ==============================================================================
// #
// #     [01] FACTOR    Exact nontrivial divisor: 1 < f < N, N mod f = 0
// #     [02] MODULO    Supplied moduli: 1 < m < N, N ≡ 0 (mod m)
// #     [03] PINZA     Private OM337 engine: NOT enabled in this public
// #                    distribution, never decides (see NOTE ON PINZA)
// #     [04] TD        UIS identity N = 2p + d: a mismatch is a contradiction;
// #                    a match is context only, never a primality proof
// #     [05] RESTO     Supplied divisors: 1 < r < N, N mod r = 0
// #     [06] TANA      Exact deterministic certificate chain: pinza leaf
// #                    (TEO-5), Pocklington (TEO-9), Multi-Pocklington
// #                    (TEO-12), Lucas (TEO-16 / TEO-18), ancestors (TEO-21)
// #
// # Verdict priority in combinar():
// #     TD contradiction  >  FACTOR / MODULO / RESTO (composite)
// #     >  TANA (prime)  >  insufficient evidence
// #
// # Public manual tools (same theorem functions, no private logic):
// #     FDP B1 filter, exact trial division, Miller–Rabin (deterministic
// #     for N < 2^64; for N ≥ 2^64 only compositeness witnesses), and manual
// #     Pocklington / Multi-Pocklington / Lucas steps.
// #
// # The auditor distinguishes verifiable mathematical relations from
// # declarations, labels, and unsupported claims.
// #
// # ==============================================================================
// #  IV. AUDIT STATES / ESTADOS DE AUDITORÍA
// # ==============================================================================
// #
// # Channel verdict (auditar / combinar):
// #
// #     COMPUESTO_VERIFICADO
// #         A nontrivial divisor of N has been verified.
// #
// #     PRIMO_POR_DESCARTE
// #         A complete TANA chain was verified exactly for this N: every
// #         prime factor ≤ √N is excluded.
// #
// #     EVIDENCIA_INSUFICIENTE
// #         Available evidence does not establish the required conclusion.
// #
// #     CONTRADICCION_DETECTADA
// #         A declared mathematical relationship (N = 2p + d) is inconsistent.
// #
// # Certificate verdict (verificar_certificado_tana):
// #     PRIMO_CERTIFICADO  /  CERTIFICADO_INVALIDO
// #
// # Metadata state (reported separately, never a proof):
// #     COHERENTES  /  INCOHERENTES  /  SIN_METADATOS
// #
// # Manual verification:
// #     PRIMO_DETERMINISTA, COMPUESTO_VERIFICADO, NO_PRIMO,
// #     EVIDENCIA_INSUFICIENTE, PASO_VALIDO_PREMISA_EXTERNA, PASO_RECHAZADO
// #
// # ==============================================================================
// #  V. ARCHITECTURAL BOUNDARY / LÍMITE ARQUITECTÓNICO
// # ==============================================================================
// #
// # THIS MODULE:
// #     - Receives mathematical evidence, external or internal certificates,
// #       and hand-typed integers.
// #     - Parses every integer exactly (no floats, no digit limit).
// #     - Recalculates supported arithmetic relationships exactly.
// #     - Detects inconsistencies between declared relations and N.
// #     - Confirms compositeness through verified nontrivial divisors or
// #       Miller–Rabin witnesses.
// #     - Establishes primality only through exact theorems: a TANA chain,
// #       complete trial division, Miller–Rabin with Sinclair's bases for
// #       N < 2^64, or a manual theorem step whose premises are proven.
// #     - Keeps the mathematical verdict separate from metadata, and
// #       SHA-256(N) separate from SHA-256(JSON).
// #     - Returns structured bilingual (ES / EN) audit results.
// #
// # THIS MODULE DOES NOT:
// #     - Reproduce the private discovery algorithm.
// #     - Include or import PINZA or any private OM337 engine logic.
// #     - Modify the OMEGA 337 engine.
// #     - Build, approve, or replace OM337 certificates.
// #     - Expose private optimization techniques.
// #     - Accept a declared primality state, label, or file name as proof.
// #     - Claim primality from a probabilistic test.
// #
// # ==============================================================================
// #  VI. INTEGRATION / INTEGRACIÓN
// # ==============================================================================
// #
// # PRIVATE ENGINE  /  EXTERNAL CERTIFICATE  /  HAND-TYPED N
// #             |
// #             v
// #     MATHEMATICAL EVIDENCE
// #             |
// #             v
// #      AUDITOR_DESCARTE  (public tools only)
// #             |
// #             v
// #      STRUCTURED AUDIT RESULT  (mathematical verdict + metadata state)
// #
// # Integration context:
// #     OM337  module (mathematical ecosystem)
// #     SPARTACO SECURITY FRAMEWORK modular contractual architecture
// #     VPSI-CONTRACT-1.0
// #
// # ==============================================================================
// #  VII. INTELLECTUAL PROPERTY AND LICENSE / PROPIEDAD INTELECTUAL Y LICENCIA
// # ==============================================================================
// #
// # Copyright (c) 2026 Ilver Villasmil.
// # All rights reserved except as expressly licensed.
// #
// # This component is licensed under the SPARTACO Primality Auditor Community
// # License v1.0 (see the LICENSE file in this repository).
// #
// #     FREE:        Personal, educational, and non-commercial research use.
// #     COMMERCIAL:  Commercial use, including internal use by a company,
// #                  requires a separate written commercial license.
// #     SERVICES:    Additions, maintenance, and customization are provided
// #                  only under a separate written agreement and for a fee.
// #
// # Este componente se licencia bajo la SPARTACO Primality Auditor Community
// # License v1.0 (ver el archivo LICENSE de este repositorio). El uso es libre
// # para fines personales, educativos y de investigación no comercial. El uso
// # comercial, incluido el uso interno de una empresa, requiere una licencia
// # comercial aparte.
// #
// # The private mathematical engines, optimization methods, security
// # orchestration components, and other proprietary implementations of
// # SPARTACO SECURITY, OM337, and UIS-OMEGA are NOT licensed by this license
// # and remain outside its scope.
// #
// # Third-party components keep their own licenses.
// #
// # Commercial licensing: Ilver Villasmil · Ilvervillasmil@gmail.com
// # ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// # ==============================================================================
// # END OF MODULE HEADER
// # ==============================================================================
// # ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
#pragma once
#include "arithmetic.hpp"
#include <charconv>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
#include <variant>
#include <cstdint>
#include <string_view>

// I. Mathematical relations
namespace experiment::auditor::mathematics {
// SHA-256 TANA.md: 504438bb629db39197bb351936109c01b7fb01702ee2ea7ae5e644aa9688c526
// SHA-256 FDP.md: 82e773593133cb4f0d5a967c9fb4cace5ddd9caf6106c3f7f743ff6daba713bc
// SHA-256 auditor_descarte.py: 121f85061672654276d2d8b878dd9c4a5c512db339069c4ee66e9f24a09b9a05

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ FDP-01 — Proper divisor                           ┃
// ┃ Divisor propio                                    ┃
// ┃ Mathematics / Matemática: 1 < d < N ∧ N mod d = 0 ┃
// ┃ Source / Fuente: FDP §6; auditor_descarte.py §FDP ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool proper_divisor(const Z& N, const Z& d) {
    return d > 1 && d < N && N % d == 0;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ FDP-02 — Exact quotient          ┃
// ┃ Cociente exacto                  ┃
// ┃ Mathematics / Matemática: k=N/d  ┃
// ┃ Source / Fuente: FDP §6          ┃
// ┃ Premise / Premisa: d > 0, d | N. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z exact_quotient(const Z& N, const Z& d) {
    return N / d;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ FDP-03 — Scalar product                       ┃
// ┃ Producto escalar                              ┃
// ┃ Mathematics / Matemática: N′=Nm=d(km) if N=dk ┃
// ┃ Source / Fuente: FDP §9 PROP-4                ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z scalar_product(const Z& N, const Z& m) {
    return N*m;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ FDP-04 — Shift residue                                            ┃
// ┃ Residuo de desplazamiento                                         ┃
// ┃ Mathematics / Matemática: (B+a) mod d=((B mod d)+(a mod d)) mod d ┃
// ┃ Source / Fuente: FDP §10 PROP-6                                   ┃
// ┃ d ≥ 2; Euclidean mod / módulo euclídeo.                           ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z shift_residue(const Z& B, const Z& a, const Z& d) {
    return mod(Z(mod(B,d)+mod(a,d)),d);
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ UIS — UIS identity                           ┃
// ┃ Identidad UIS                                ┃
// ┃ Mathematics / Matemática: N=2p+d             ┃
// ┃ Source / Fuente: auditor_descarte.py:361–369 ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z uis_identity(const Z& p, const Z& d) {
    return 2*p+d;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-01 — Exploration set                                         ┃
// ┃ Conjunto de exploración                                        ┃
// ┃ Mathematics / Matemática: Ω_N={ℓ prime: ℓ≤√N}                  ┃
// ┃ Source / Fuente: TANA §1                                       ┃
// ┃ N>1; prime_l is the mathematical premise / premisa matemática. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool exploration_member(const Z& N,const Z& l,bool prime_l) {
    return prime_l && l*l <= N;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-02 — Exploration divisor                 ┃
// ┃ Divisor de exploración                     ┃
// ┃ Mathematics / Matemática: D_N={ℓ∈Ω_N: ℓ|N} ┃
// ┃ Source / Fuente: TANA §1                   ┃
// ┃ ℓ∈Ω_N.                                     ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool exploration_divisor(const Z& N, const Z& l) {
    return N%l==0;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-03 — Primality characterization                            ┃
// ┃ Caracterización de primalidad                                ┃
// ┃ Mathematics / Matemática: N prime ⇔ D_N=∅                    ┃
// ┃ Source / Fuente: TANA §1 TEO-1                               ┃
// ┃ N>1; D is the complete exact set / conjunto exacto completo. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class S>
bool exploration_empty(const S& D) { return empty(D); }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-04 — Initial memory            ┃
// ┃ Memoria inicial                  ┃
// ┃ Mathematics / Matemática: M₀=Ω_N ┃
// ┃ Source / Fuente: TANA §2         ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class S>
S initial_memory(const S& Omega) { return Omega; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-05 — Nodal intersection                             ┃
// ┃ Intersección nodal                                    ┃
// ┃ Mathematics / Matemática: Mᵢ=Mᵢ₋₁∩Qᵢ; D_N⊆Mᵢ; Mᵢ⊆Mᵢ₋₁ ┃
// ┃ Source / Fuente: TANA §2 TEO-2–4                      ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class S>
S nodal_intersection(const S& M,const S& Q) { return intersection(M,Q); }
template<class S>
bool valid_restriction(const S& D,const S& Q) { return subset(D,Q); }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-06 — Clamp member                                                            ┃
// ┃ Pertenencia Pinza                                                              ┃
// ┃ Mathematics / Matemática: B<ℓ≤√N                                               ┃
// ┃ Source / Fuente: TANA §3                                                       ┃
// ┃ ℓ prime; B≥1; exclusion through B established / exclusión hasta B establecida. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool clamp_member(const Z& N, const Z& B, const Z& l) {
    return B<l && l*l<=N;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-07 — Progression bound                                 ┃
// ┃ Cota de progresión                                       ┃
// ┃ Mathematics / Matemática: (F+1)²>N                       ┃
// ┃ Source / Fuente: TANA §4                                 ┃
// ┃ F≥1; every prime divisor ℓ≡1 mod F / todo divisor primo. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool progression_bound(const Z& N, const Z& F) {
    return (F+1)*(F+1)>N;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-08 — Lower index                                 ┃
// ┃ Índice inferior                                    ┃
// ┃ Mathematics / Matemática: t_min=max(1,⌊(B−1)/F⌋+1) ┃
// ┃ Source / Fuente: TANA §4                           ┃
// ┃ B≥0; F≥1.                                          ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z lower_index(const Z& B, const Z& F) {
    return maximum(Z(1),Z(floor_div(Z(B-1),F)+1));
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-09 — Upper index                           ┃
// ┃ Índice superior                              ┃
// ┃ Mathematics / Matemática: t_max=⌊(⌊√N⌋−1)/F⌋ ┃
// ┃ Source / Fuente: TANA §4                     ┃
// ┃ N>1; F≥1.                                    ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z upper_index(const Z& N, const Z& F) {
    return floor_div(Z(isqrt(N)-1),F);
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-10 — Odd progression bound                                 ┃
// ┃ Cota de progresión impar                                     ┃
// ┃ Mathematics / Matemática: (2F+1)²>N                          ┃
// ┃ Source / Fuente: TANA §4 LEM-1                               ┃
// ┃ F≥1; ℓ≡1 mod F for every prime divisor / todo divisor primo. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool odd_progression_bound(const Z& N, const Z& F) {
    return N%2==1 && F%2==1 && (2*F+1)*(2*F+1)>N;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-11 F-14 F-17 F-19 — Fermat condition    ┃
// ┃ Condición de Fermat                       ┃
// ┃ Mathematics / Matemática: a^(N−1)≡1 mod N ┃
// ┃ Source / Fuente: TANA §5                  ┃
// ┃ N>2.                                      ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool fermat_condition_original(const Z& N, const Z& a) {
    return power_mod(a,Z(N-1),N)==1;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ REF-01 — Structural Fermat / Fermat estructural               ┃
// ┃ N=2^b−1, b≥2; a=2.                                            ┃
// ┃ ord_N(2)=b: 0<r<b implies 1<2^r<N.                            ┃
// ┃ 2^(N−1)≡1 mod N iff b divides N−1 iff 2^b≡2 mod b.            ┃
// ┃ EN: symbolic route requires the stated representation.        ┃
// ┃ ES: la ruta simbólica requiere la representación indicada.    ┃
// ┃ EN: integer route checks N+1=2^b exactly; otherwise original. ┃
// ┃ ES: la ruta entera comprueba N+1=2^b; si no, original.        ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool fermat_mersenne(const Z& b) {
    return b >= 2 && mod(Z(power_mod(Z(2),b,b)-2),b)==0;
}
template<class Z>
bool fermat_condition(const Z& N, const Z& a) {
    if (N>2 && a==2) {
        const auto [b,odd] = decompose_twos(Z(N+1));
        if (odd==1) return fermat_mersenne(b);
    }
    return fermat_condition_original(N,a);
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-12 F-18 — Order condition              ┃
// ┃ Condición de orden                       ┃
// ┃ Mathematics / Matemática: gcd(a^u−1,N)=1 ┃
// ┃ Source / Fuente: TANA §5                 ┃
// ┃ u≥1; N>2.                                ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool order_condition(const Z& N, const Z& a, const Z& u) {
    return gcd(Z(power_mod(a,u,N)-1),N)==1;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-13 — Classical bound         ┃
// ┃ Cota clásica                   ┃
// ┃ Mathematics / Matemática: F²>N ┃
// ┃ Source / Fuente: TANA §5       ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool classical_bound(const Z& N, const Z& F) {
    return F*F>N;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-15 F-20 — Ancestor exponent                   ┃
// ┃ Exponente ancestral                             ┃
// ┃ Mathematics / Matemática: u=(N−1)/q             ┃
// ┃ Source / Fuente: TANA §5                        ┃
// ┃ q certified prime / primo certificado; q|(N−1). ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z ancestor_exponent(const Z& N, const Z& q) {
    return (N-1)/q;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-16 — Ladder recurrence                    ┃
// ┃ Recurrencia de escalera                     ┃
// ┃ Mathematics / Matemática: q_i=u_i q_(i−1)+1 ┃
// ┃ Source / Fuente: TANA §5                    ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z ladder_recurrence(const Z& u, const Z& q) {
    return u*q+1;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-21 — Multi ancestral product                                                                                                ┃
// ┃ Producto multiancestral                                                                                                       ┃
// ┃ Mathematics / Matemática: F=∏q_i; (F+1)²>N                                                                                    ┃
// ┃ Source / Fuente: TANA §5 TEO-12                                                                                               ┃
// ┃ At least two distinct certified odd primes dividing N−1 / al menos dos primos impares certificados distintos que dividen N−1. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class S>
auto ancestral_product(const S& q) { return product(q); }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-22 — Lucas next                                           ┃
// ┃ Recurrencia Lucas                                           ┃
// ┃ Mathematics / Matemática: U₀=0; U₁=1; U_(n+2)=P U_(n+1)−U_n ┃
// ┃ Source / Fuente: TANA §6                                    ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z lucas_next(const Z& P, const Z& U, const Z& U1) {
    return P*U1-U;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-23 — Lucas discriminant        ┃
// ┃ Discriminante Lucas              ┃
// ┃ Mathematics / Matemática: D=P²−4 ┃
// ┃ Source / Fuente: TANA §6         ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z lucas_discriminant(const Z& P) {
    return P*P-4;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-24 — Character sum                                                                          ┃
// ┃ Suma de caracteres                                                                            ┃
// ┃ Mathematics / Matemática: Σ_(P mod p) χ(P²−4)=−1                                              ┃
// ┃ Source / Fuente: TANA §6 TEO-13                                                               ┃
// ┃ S denotes the complete exact character sum / suma completa exacta; p odd prime / primo impar. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool character_sum_identity(const Z& S) { return S == -1; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-25 F-27 — Lucas witness                                           ┃
// ┃ Testigo Lucas                                                       ┃
// ┃ Mathematics / Matemática: (D/N)=−1 ∧ gcd(N,2PD)=1 ∧ U_(N+1)≡0 mod N ┃
// ┃ Source / Fuente: TANA §6–7                                          ┃
// ┃ D=P²−4; U=U_(N+1)(P,1).                                             ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool lucas_witness(const Z& N, const Z& P, const Z& D, const Z& U) {
    return jacobi(D,N)==-1 && gcd(N,Z(2*P*D))==1 && mod(U,N)==0;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-26 — Positive branch           ┃
// ┃ Rama positiva                    ┃
// ┃ Mathematics / Matemática: N=2p+1 ┃
// ┃ Source / Fuente: TANA §7 TEO-15  ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z positive_branch(const Z& p) {
    return 2*p+1;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-26b — Positive criterion                               ┃
// ┃ Criterio positivo                                        ┃
// ┃ Mathematics / Matemática: 3∤N ∧ 2^(N−1)≡1 mod N          ┃
// ┃ Source / Fuente: TANA §7 TEO-15                          ┃
// ┃ N=2p+1; p certified odd prime / primo impar certificado. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool positive_criterion(const Z& N) {
    return N%3!=0 && fermat_condition(N,Z(2));
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-27b — Negative branch          ┃
// ┃ Rama negativa                    ┃
// ┃ Mathematics / Matemática: N=2p−1 ┃
// ┃ Source / Fuente: TANA §7 TEO-16  ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z negative_branch(const Z& p) {
    return 2*p-1;
}

template<class Z>
bool generalized_branch_condition(
    const Z& q,
    const Z& k
) {
    return q >= 3 &&
           k >= 1 &&
           power(Z(2), k) <= 2*q;
}
// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-28 — General positive branch      ┃
// ┃ Rama positiva general               ┃
// ┃ Mathematics / Matemática: N=2^k q+1 ┃
// ┃ Source / Fuente: TANA §7 TEO-17     ┃
// ┃ q certified prime ≥3; k≥1; 2^k≤2q.  ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z general_positive_branch(const Z& q, const Z& k) {
    return power(Z(2),k)*q+1;
}


// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-29 — General negative branch      ┃
// ┃ Rama negativa general               ┃
// ┃ Mathematics / Matemática: N=2^k q−1 ┃
// ┃ Source / Fuente: TANA §7 TEO-18     ┃
// ┃ q certified prime ≥3; k≥1; 2^k≤2q.  ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z general_negative_branch(const Z& q, const Z& k) {
    return power(Z(2),k)*q-1;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-29b — Lucas order                        ┃
// ┃ Orden Lucas                                ┃
// ┃ Mathematics / Matemática: gcd(U_(2^k),N)=1 ┃
// ┃ Source / Fuente: TANA §7                   ┃
// ┃ U=U_(2^k)(P,1).                            ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool lucas_order(const Z& N, const Z& U) {
    return gcd(U,N)==1;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-30 — Ancestral identity           ┃
// ┃ Identidad ancestral                 ┃
// ┃ Mathematics / Matemática: N=4q+2e+d ┃
// ┃ Source / Fuente: TANA §8            ┃
// ┃ e∈{−1,+1}.                          ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z ancestral_identity(const Z& q, const Z& e, const Z& d) {
    return 4*q+2*e+d;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-31a — Generator gcd minus                     ┃
// ┃ MCD generador negativo                          ┃
// ┃ Mathematics / Matemática: gcd(p,N−1)=gcd(p,d−1) ┃
// ┃ Source / Fuente: TANA §8                        ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z generator_gcd_minus(const Z& p, const Z& d) {
    return gcd(p,Z(d-1));
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-31b — Generator gcd plus                      ┃
// ┃ MCD generador positivo                          ┃
// ┃ Mathematics / Matemática: gcd(p,N+1)=gcd(p,d+1) ┃
// ┃ Source / Fuente: TANA §8                        ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z generator_gcd_plus(const Z& p, const Z& d) {
    return gcd(p,Z(d+1));
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-32 — Hasse restriction                                                                                                       ┃
// ┃ Restricción Hasse                                                                                                              ┃
// ┃ Mathematics / Matemática: ℓ≥(√r−1)²                                                                                            ┃
// ┃ Source / Fuente: TANA §9 PROP-5                                                                                                ┃
// ┃ Exact algebraic root / raíz algebraica exacta; good reduction and certified point order / buena reducción y orden certificado. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool hasse_restriction(const Z& l,const Z& r) {
    return l >= square(root(r)-1);
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ LU-2 — Negative identity                     ┃
// ┃ Identidad negativa                           ┃
// ┃ Mathematics / Matemática: N+1=uF             ┃
// ┃ Source / Fuente: auditor_descarte.py:801–865 ┃
// ┃ u≥1; F certified prime ≥3.                   ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool negative_identity(const Z& N, const Z& u, const Z& F) {
    return N+1==u*F;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ LU-3 — General discriminant                  ┃
// ┃ Discriminante general                        ┃
// ┃ Mathematics / Matemática: D=P²−4Q            ┃
// ┃ Source / Fuente: auditor_descarte.py:801–865 ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z general_discriminant(const Z& P, const Z& Q) {
    return P*P-4*Q;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ LU-4 — Lucas coprime                         ┃
// ┃ Coprimalidad Lucas                           ┃
// ┃ Mathematics / Matemática: gcd(N,2PQD)=1      ┃
// ┃ Source / Fuente: auditor_descarte.py:801–865 ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool lucas_coprime(const Z& N, const Z& P, const Z& Q, const Z& D) {
    return gcd(N,Z(2*P*Q*D))==1;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ LU-6 — Lucas zero                            ┃
// ┃ Cero Lucas                                   ┃
// ┃ Mathematics / Matemática: U_(N+1)≡0 mod N    ┃
// ┃ Source / Fuente: auditor_descarte.py:801–865 ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool lucas_zero(const Z& N, const Z& U) {
    return mod(U,N)==0;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ LU-7 — Lucas bound                                                                              ┃
// ┃ Cota Lucas                                                                                      ┃
// ┃ Mathematics / Matemática: (F odd ∧ (2F−1)²>N) ∨ (F−1)²>N                                        ┃
// ┃ Source / Fuente: auditor_descarte.py:801–865                                                    ┃
// ┃ F certified prime ≥3; N odd ≥5; other LU premises established / demás premisas LU establecidas. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool lucas_bound(const Z& N, const Z& F) {
    return (F%2==1 && (2*F-1)*(2*F-1)>N) || (F-1)*(F-1)>N;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ LU-R — General Lucas next                       ┃
// ┃ Recurrencia Lucas general                       ┃
// ┃ Mathematics / Matemática: X_(k+2)=PX_(k+1)−QX_k ┃
// ┃ Source / Fuente: auditor_descarte.py:542–562    ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
Z general_lucas_next(const Z& P, const Z& Q, const Z& X, const Z& X1) {
    return P*X1-Q*X;
}

template<class Z>
Z lucas_u_zero() { return Z(0); }

template<class Z>
Z lucas_u_one() { return Z(1); }

template<class Z>
Z lucas_v_zero() { return Z(2); }

template<class Z>
Z lucas_v_one(const Z& P) { return P; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ MR-01 — MR decomposition                     ┃
// ┃ Descomposición MR                            ┃
// ┃ Mathematics / Matemática: N−1=2^s d          ┃
// ┃ Source / Fuente: auditor_descarte.py:569–590 ┃
// ┃ N odd >2; s≥1; d≥1.                          ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool mr_decomposition(const Z& N, const Z& s, const Z& d) {
    return N > 2 &&
           N % 2 == 1 &&
           s >= 1 &&
           d >= 1 &&
           N-1 == power(Z(2),s)*d &&
           d % 2 == 1;
}


// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ MR-02 — MR initial                           ┃
// ┃ Condición inicial MR                         ┃
// ┃ Mathematics / Matemática: a^d≡1 mod N        ┃
// ┃ Source / Fuente: auditor_descarte.py:569–590 ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool mr_initial(const Z& N, const Z& a, const Z& d) {
    return power_mod(a,d,N)==1;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ MR-03 — MR chain                             ┃
// ┃ Condición cadena MR                          ┃
// ┃ Mathematics / Matemática: a^(2^r d)≡−1 mod N ┃
// ┃ Source / Fuente: auditor_descarte.py:569–590 ┃
// ┃ 0≤r<s; N−1=2^s d.                            ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool mr_chain(const Z& N, const Z& a, const Z& r, const Z& d) {
    return power_mod(a,Z(power(Z(2),r)*d),N)==N-1;
}

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ TEO-10 — Certified factor identity / Identidad factorial  ┃
// ┃ N−1=uF; F=∏ r^e. Positive u,F; certified prime factors.   ┃
// ┃ u,F positivos; factores primos certificados. TANA §5.3.   ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool positive_identity(const Z&N,const Z&u,const Z&F){return u > 0 && F > 0 && N-1 == u*F;}
template<class Factors> auto certified_factor_product(const Factors&f){return factor_product(f);}
// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ F-24 — Character sum / Suma de caracteres                 ┃
// ┃ Σ_{0≤P<p} χ(P²−4); p odd prime / primo impar. TANA TEO-13. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> Z character_sum(const Z&p){return sum(Z(0),p,[&](const Z&P){return Z(jacobi(Z(P*P-4),p));});}
// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ REF-04 — Certified character sum / Suma certificada                      ┃
// ┃ Premise / Premisa: p is a certified odd prime / primo impar certificado. ┃
// ┃ S(p)=−1: count y²=P²−4 via (P−y)(P+y)=4.                                 ┃
// ┃ There are p−1 pairs; p+S(p)=p−1.                                         ┃
// ┃ EN: never use this identity to certify an unknown p.                     ┃
// ┃ ES: nunca usar esta identidad para certificar un p desconocido.          ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> Z character_sum_certified_prime(const Z& /*p*/){return Z(-1);}
// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ LU — Lucas identities / Identidades de Lucas              ┃
// ┃ U₂ₖ=UₖVₖ; V₂ₖ=Vₖ²−2Qᵏ; Uₖ₊₁=(PUₖ+Vₖ)/2;              ┃
// ┃ Vₖ₊₁=(DUₖ+PVₖ)/2. Exact halves / mitades exactas.         ┃
// ┃ Source / Fuente: auditor_descarte.py §7B.5.                ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> Z lucas_double_u(const Z&U,const Z&V){return U*V;}
template<class Z> Z lucas_double_v(const Z&V,const Z&Qk){return V*V-2*Qk;}
template<class Z> Z lucas_add_u(const Z&P,const Z&U,const Z&V){return (P*U+V)/2;}
template<class Z> Z lucas_add_v(const Z&D,const Z&P,const Z&U,const Z&V){return (D*U+P*V)/2;}
// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ REF-03 — Modular Lucas / Lucas modular                     ┃
// ┃ N>1 odd / impar; inv2=2^(-1) mod N.                        ┃
// ┃ Exact integer halves / Mitades enteras exactas.            ┃
// ┃ EN: residues preserve sums, products and exact halves.     ┃
// ┃ ES: residuos conservan sumas, productos y mitades exactas. ┃
// ┃ EN: original integer identities remain available.          ┃
// ┃ ES: se conservan las identidades enteras originales.       ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> Z lucas_double_u_mod(const Z&U,const Z&V,const Z&N){return mod(Z(mod(U,N)*mod(V,N)),N);}
template<class Z> Z lucas_double_v_mod(const Z&V,const Z&Qk,const Z&N){const Z v=mod(V,N);return mod(Z(v*v-2*mod(Qk,N)),N);}
template<class Z> Z lucas_add_u_mod(const Z&P,const Z&U,const Z&V,const Z&N){return mod(Z(mod(Z(mod(P,N)*mod(U,N)+mod(V,N)),N)*inverse_mod(Z(2),N)),N);}
template<class Z> Z lucas_add_v_mod(const Z&D,const Z&P,const Z&U,const Z&V,const Z&N){return mod(Z(mod(Z(mod(D,N)*mod(U,N)+mod(P,N)*mod(V,N)),N)*inverse_mod(Z(2),N)),N);}
// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ MR — Witness relation / Relación de testigo               ┃
// ┃ n odd >3; n−1=2^s d; d positive odd; a mod n ∉{0,±1}.     ┃
// ┃ a^d ≠1 and ∀0≤r<s: a^(2^r d) ≠−1 (mod n).               ┃
// ┃ Source / Fuente: auditor_descarte.py §7B.6.                ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool mr_witness_relation_original(
    const Z& N,
    const Z& a,
    const Z& s,
    const Z& d
) {
    const Z A = mod(a,N);

    return A != 0 &&
           A != 1 &&
           A != N-1 &&
           !mr_initial(N,A,d) &&
           all(Z(0),s,[&](const Z& r) {
               return !mr_chain(N,A,r,d);
           });
}
// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ REF-02 — Accumulated MR / MR acumulativo                ┃
// ┃ X_0=a^d mod N; X_(r+1)=X_r² mod N.                      ┃
// ┃ Induction / Inducción: X_r=a^(2^r d) mod N.             ┃
// ┃ EN: exact same witness relation on its stated domain.   ┃
// ┃ ES: misma relación de testigo en su dominio declarado.  ┃
// ┃ EN: validate decomposition before evaluating a witness. ┃
// ┃ ES: validar descomposición antes de evaluar un testigo. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z>
bool mr_witness_relation(const Z& N,const Z& a,const Z& s,const Z& d) {
    if (N<=3 || N%2!=1 || s<1 || d<1 || d%2!=1) return false;
    const auto [actual_s,actual_d]=decompose_twos(Z(N-1));
    if (actual_s!=s || actual_d!=d) return false;
    const Z A=mod(a,N);
    if (A==0 || A==1 || A==N-1) return false;
    Z X=power_mod(A,d,N);
    if (X==1) return false;
    for (Z r=0;r<s;r=r+1) {
        if (X==N-1) return false;
        if (r+1<s) X=mod(Z(X*X),N);
    }
    return true;
}
// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ Pinza — Universal exclusion / Exclusión universal        ┃
// ┃ ∀2≤d≤B: N mod d ≠0; (B+1)²>N.                           ┃
// ┃ Sufficient exhaustive variant / variante exhaustiva.     ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool clamp_exclusion(const Z&N,const Z&B){return all(Z(2),Z(B+1),[&](const Z&d){return N%d!=0;});}
// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ REF-05 — Parity exclusion / Exclusión por paridad           ┃
// ┃ N≥2, B≥1. Exclusion of proper divisors / divisores propios. ┃
// ┃ C=min(B,N−1); test 2, then odd d≤C.                         ┃
// ┃ Every even divisor implies 2 divides N.                     ┃
// ┃ Todo divisor par implica que 2 divide N.                    ┃
// ┃ EN: original universal exclusion retained for comparison.   ┃
// ┃ ES: exclusión universal original conservada para comparar.  ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool clamp_proper_exclusion(const Z&N,const Z&B){
    if(N<2 || B<1) return false;
    const Z C=B<N?B:Z(N-1);
    if(C>=2 && N%2==0) return false;
    for(Z d=3;d<=C;d=d+2) if(N%d==0) return false;
    return true;
}
template<class Z> bool clamp_coverage(const Z&N,const Z&B){return (B+1)*(B+1)>N;}
template<class Z>
bool clamp_closure(
    const Z& N,
    const Z& B
) {
    return N >= 2 &&
           B >= 1 &&
           clamp_coverage(N,B) &&
           clamp_proper_exclusion(N,B);
}

} // namespace experiment::auditor::mathematics

// II. Exact JSON transport
namespace experiment::auditor::wire {
using std::string;
using std::string_view;
struct Number { string value; };
struct Json;
using Object=std::map<string,Json>;
using Array=std::vector<Json>;
struct Json {
    std::variant<std::nullptr_t,bool,Number,string,Array,Object> data=nullptr;
    Json()=default;
    Json(bool x):data(x){}
    Json(Number x):data(std::move(x)){}
    Json(size_t x):data(Number{std::to_string(x)}){}
    Json(const char* s):data(string(s)){}
    Json(string s):data(std::move(s)){}
    Json(Array a):data(std::move(a)){}
    Json(Object o):data(std::move(o)){}
    bool null()const{return data.index()==0;}
    bool yes()const{return data.index()==1 && std::get<bool>(data);}
    bool object()const{return data.index()==5;}
    bool array()const{return data.index()==4;}
    string str()const{return data.index()==3?std::get<string>(data):"";}
    const Array& list()const{
        if(!array())throw std::invalid_argument("lista JSON requerida");
        return std::get<Array>(data);
    }
    const Object& fields()const{
        if(!object())throw std::invalid_argument("objeto JSON requerido");
        return std::get<Object>(data);
    }
    const Json& operator[](const string& k)const{
        static const Json none;
        if(!object())return none;
        auto i=fields().find(k);
        return i==fields().end()?none:i->second;
    }
    string dump()const;
};
inline string quote(const string& s){
    string out="\"";
    constexpr auto hex="0123456789abcdef";
    for(unsigned char c:s){
        switch(c){
        case '"':case '\\':out+='\\';out+=c;break;
        case '\n':out+="\\n";break;
        case '\r':out+="\\r";break;
        case '\t':out+="\\t";break;
        case '\b':out+="\\b";break;
        case '\f':out+="\\f";break;
        default:if(c<32){out+="\\u00";out+=hex[c>>4];out+=hex[c&15];}
                else out+=c;
        }
    }
    return out+'"';
}
inline string Json::dump()const{
    if(null())return "null";
    if(data.index()==1)return yes()?"true":"false";
    if(data.index()==2)return std::get<Number>(data).value;
    if(data.index()==3)return quote(str());
    string s=array()?"[":"{";
    if(array())for(auto& v:list()){if(s.size()>1)s+=',';s+=v.dump();}
    else for(auto& [k,v]:fields()){if(s.size()>1)s+=',';s+=quote(k)+":"+v.dump();}
    return s+(array()?"]":"}");
}
// Preserve numeric tokens until strict GMP conversion. Reject ambiguous duplicate keys.
class Reader {
    string_view s;
    size_t i=0;
    [[noreturn]] void fail()const{throw std::invalid_argument("JSON inválido en byte "+std::to_string(i));}
    char peek()const{return i<s.size()?s[i]:0;}
    bool eat(char c){if(peek()!=c)return false;++i;return true;}
    void space(){while(eat(' ')||eat('\t')||eat('\n')||eat('\r')){}}
    unsigned hex4(){
        if(s.size()-i<4)fail();
        unsigned v=0;
        auto r=std::from_chars(s.data()+i,s.data()+i+4,v,16);
        if(r.ec!=std::errc{}||r.ptr!=s.data()+i+4)fail();
        i+=4;return v;
    }
    string text(){
        if(!eat('"'))fail();
        string t;
        while(!eat('"')){
            unsigned char c=peek();if(c<32)fail();++i;
            if(c>=128){
                int count=c>=194&&c<=223?1:c>=224&&c<=239?2:c>=240&&c<=244?3:0;
                if(!count)fail();
                t+=c;
                for(int k=0;k<count;++k){
                    unsigned char b=peek();
                    if((b&192)!=128 || (!k&&((c==224&&b<160)||(c==237&&b>=160)||(c==240&&b<144)||(c==244&&b>=144))))fail();
                    t+=b;++i;
                }
            }else if(c!='\\')t+=c;
            else if(eat('u')){
                unsigned v=hex4();
                if(v>=0xd800&&v<=0xdbff){
                    if(!eat('\\')||!eat('u'))fail();
                    unsigned b=hex4();if(b<0xdc00||b>0xdfff)fail();
                    v=65536+1024*(v-0xd800)+b-0xdc00;
                }else if(v>=0xdc00&&v<=0xdfff)fail();
                if(v<128)t+=char(v);
                else{
                    int n=v<2048?1:v<65536?2:3;
                    t+=char((n==1?192:n==2?224:240)|(v>>(6*n)));
                    while(n--)t+=char(128|((v>>(6*n))&63));
                }
            }else{
                auto j=string_view("\"\\/bfnrt").find(peek());if(j==string_view::npos)fail();
                t+="\"\\/\b\f\n\r\t"[j];++i;
            }
        }
        return t;
    }
    void digits(){size_t b=i;while(peek()>='0'&&peek()<='9')++i;if(i==b)fail();}
    Json value(unsigned depth){
        if(depth>256)throw std::invalid_argument("JSON demasiado anidado");
        space();
        if(peek()=='"')return text();
        if(eat('{')){
            Object o;space();if(eat('}'))return o;
            do{space();auto k=text();space();if(!eat(':'))fail();
                if(!o.emplace(k,value(depth+1)).second)fail();
                space();
            }while(eat(','));
            if(!eat('}'))fail();
            return o;
        }
        if(eat('[')){
            Array a;space();if(eat(']'))return a;
            do{a.push_back(value(depth+1));space();}while(eat(','));
            if(!eat(']'))fail();
            return a;
        }
        if(s.substr(i,4)=="null"){i+=4;return {};}
        if(s.substr(i,4)=="true"){i+=4;return true;}
        if(s.substr(i,5)=="false"){i+=5;return false;}
        size_t b=i;eat('-');if(!eat('0'))digits();
        if(eat('.'))digits();
        if(eat('e')||eat('E')){if(!eat('+'))eat('-');digits();}
        return Number{string(s.substr(b,i-b))};
    }
public:
    explicit Reader(string_view input):s(input){}
    Json parse(){auto j=value(0);space();if(i!=s.size())fail();return j;}
};
}

// III. Audit evidence and public contracts
namespace experiment::auditor {
using Z=arithmetic::Integer;
using wire::Json;
using wire::Object;
using wire::Array;
using std::string;
enum class EstadoAuditor { COMPUESTO_VERIFICADO, PRIMO_POR_DESCARTE,
                          EVIDENCIA_INSUFICIENTE, CONTRADICCION_DETECTADA };
struct Evidencia {
    string via,afirmacion;
    Object datos;
    bool concluyente=false;
    string descarte;
};
struct ResultadoAuditor {
    Z n;
    EstadoAuditor estado;
    std::vector<Evidencia> evidencias;
    string justificacion,motor;
    Json json()const;
};
Z entero_estricto(const Json&);
string sha256_decimal(const Z&);
Object identidad_entero(const Z&);
std::pair<Z,Z> lucas_uv(const Z&,const Z&,const Z&,const Z&);
bool testigo_miller_rabin(const Z&,const Z&);
Json FDP(const Z&);
Json verificar_numero_manual(const Json&);
Json verificar_paso_manual(const Json&);
Json inspeccionar_certificado(const Json&,const string* raw=nullptr);
Json verificar_certificado_tana(const Json&,const Z* objetivo=nullptr,const string* raw=nullptr);
Json verificar_nodo_certificado(const Json&,const Json&,bool profundo=false);
Evidencia via_factor(const Z&,const Json&);
Evidencia via_modulo(const Z&,const Array&);
Evidencia via_pinza(const Z&);
Evidencia via_td(const Z&,const Json&,const Json&);
Evidencia via_remainder(const Z&,const Array&);
Evidencia via_certificado_tana(const Z&,const Json&);
ResultadoAuditor combinar(const Z&,std::vector<Evidencia>,string motor="");
ResultadoAuditor auditar(const Json&);
string ejecutar(const string& metodo,const string& entrada);
bool incidencia_pinza(const Z& n);
string ejecutar_administrado(const string& metodo,const string& entrada);
}
extern "C" const char* auditor_call(const char* metodo,const char* entrada);
