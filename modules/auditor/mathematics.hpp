// ============================================================================
// EXPERIMENT IMPLEMENTATION / SPARTACO — AUDITOR_DESCARTE
// Author of source mathematics / Autor de la matemática: Ilver Villasmil
// Experimental mathematical layer / Capa matemática experimental — 0.1.0
// Source: SPARTACO-PRIMALITY-AUDITOR-VERIFIER-main 14.zip
// Contract: exact integer semantics; no physical resource policy.
// Contrato: semántica entera exacta; sin política de recursos físicos.
// Z must provide exact signed integer arithmetic, without silent overflow.
// Z debe proporcionar aritmética entera exacta con signo, sin desbordamiento.
// Ops supplies exact mod, gcd, pow_mod and jacobi; no implementation here.
// Ops proporciona mod, gcd, pow_mod y jacobi exactos; no se implementan aquí.
// Preconditions are mathematical, not resource limits. Predicates are local
// relations, not certificate verdicts. Certified ancestors are external premises.
// Las precondiciones son matemáticas, no límites físicos. Los predicados son
// relaciones locales, no veredictos. Los ancestros certificados son premisas.
// ============================================================================
#pragma once
namespace experiment::auditor::mathematics {
// SHA-256 auditor_descarte.py: 121f85061672654276d2d8b878dd9c4a5c512db339069c4ee66e9f24a09b9a05
// SHA-256 TANA.md: 504438bb629db39197bb351936109c01b7fb01702ee2ea7ae5e644aa9688c526
// SHA-256 FDP.md: 82e773593133cb4f0d5a967c9fb4cace5ddd9caf6106c3f7f743ff6daba713bc

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 01 — INTEGER DOMAIN                            ┃
// ┃ Dominio entero                                 ┃
// ┃ Mathematics / Matemática: N ≥ 2                ┃
// ┃ Source / Fuente: auditor_descarte.py:1262–1283 ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool natural_candidate(const Z& N) { return N >= 2; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 02 — EXACT DIVISIBILITY / FDP-B1                             ┃
// ┃ Divisibilidad exacta                                         ┃
// ┃ Mathematics / Matemática: 1 < d < N ∧ N mod d = 0            ┃
// ┃ Source / Fuente: auditor_descarte.py:247–270,316–390; FDP.md ┃
// ┃ Quotient premise / Premisa del cociente: d > 0, d | N.       ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z, class Ops> bool proper_divisor(const Z& N, const Z& d, const Ops& op) {
    return d > 1 && d < N && op.mod(N,d) == 0;
}
inline constexpr int fdp_divisors[] = {3, 2, 7, 5};
template<class Z> Z exact_quotient(const Z& N, const Z& d) { return N / d; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 03 — UIS IDENTITY                            ┃
// ┃ Identidad UIS                                ┃
// ┃ Mathematics / Matemática: N = 2p + d         ┃
// ┃ Source / Fuente: auditor_descarte.py:361–369 ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> Z uis_identity(const Z& p, const Z& d) { return 2*p+d; }
template<class Z> bool uis_identity_holds(const Z& N,const Z& p,const Z& d) { return N == uis_identity(p,d); }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 04 — EXPLORATION AND CLAMP / TEO-1, TEO-5                                             ┃
// ┃ Exploración y Pinza                                                                   ┃
// ┃ Mathematics / Matemática: d ≤ √N ⇔ d² ≤ N; d ∈ ℕ, N ≥ 2                               ┃
// ┃ Source / Fuente: TANA.md §1, §3; auditor_descarte.py:636–679                          ┃
// ┃ Coverage only / Solo cobertura: exclusion of divisors must be established separately. ┃
// ┃ No se incluye la Pinza privada; no private Clamp engine is included.                  ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool exploration_member(const Z& N,const Z& d) { return d >= 2 && d*d <= N; }
template<class Z> bool clamp_complete(const Z& N,const Z& B) { return B >= 1 && (B+1)*(B+1)>N; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 05 — TANA NODAL RESTRICTIONS / F-04, F-05                                          ┃
// ┃ Restricciones nodales                                                              ┃
// ┃ Mathematics / Matemática: M₀ = Ω_N; Mᵢ = Mᵢ₋₁ ∩ Qᵢ                                 ┃
// ┃ Source / Fuente: TANA.md §2                                                        ┃
// ┃ Pointwise set relation / Relación puntual de conjuntos.                            ┃
// ┃ Closure premise: every restriction is valid / Premisa: toda restricción es válida. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
constexpr bool restriction_intersection(bool in_memory,bool in_restriction) { return in_memory && in_restriction; }
constexpr bool closure_empty(bool memory_empty) { return memory_empty; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 06 — CONGRUENTIAL CLOSURE / F-07, F-10                                            ┃
// ┃ Cierre por congruencia                                                            ┃
// ┃ Mathematics / Matemática: (F+1)² > N; (2F+1)² > N                                 ┃
// ┃ Source / Fuente: TANA.md §4                                                       ┃
// ┃ Premise / Premisa: F ≥ 1 and every prime divisor satisfies the stated congruence. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool progression_bound(const Z& N,const Z& F) { return (F+1)*(F+1)>N; }
template<class Z> bool odd_progression_bound(const Z& N,const Z& F) { return N%2==1 && F%2==1 && (2*F+1)*(2*F+1)>N; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 07 — POCKLINGTON / TEO-8, TEO-9                                 ┃
// ┃ Pocklington                                                     ┃
// ┃ Mathematics / Matemática: N−1=uF; F²>N or odd F and (2F+1)²>N   ┃
// ┃ Source / Fuente: auditor_descarte.py:682–729; TANA.md §5, §11.2 ┃
// ┃ F-11: a^(N−1) ≡ 1 (mod N); F-12: gcd(a^u−1,N)=1.                ┃
// ┃ Premises / Premisas: N odd > 2, F certified prime, u ≥ 1.       ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool odd_candidate(const Z& N) { return N>2 && N%2==1; }
template<class Z> bool positive_identity(const Z& N,const Z& u,const Z& F) { return u>=1 && N-1==u*F; }
template<class Z> bool pock_bound(const Z& N,const Z& F) { return F*F>N || odd_progression_bound(N,F); }
template<class Z,class Ops> bool fermat_condition(const Z& N,const Z& a,const Ops& op) { return op.pow_mod(a,Z(N-1),N)==1; }
template<class Z,class Ops> bool order_condition(const Z& N,const Z& a,const Z& u,const Ops& op) { return op.gcd(Z(op.pow_mod(a,u,N)-1),N)==1; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 08 — MULTI-ANCESTRAL CLOSURE / T-MA1                                        ┃
// ┃ Cierre multiancestral                                                       ┃
// ┃ Mathematics / Matemática: F=∏qᵢ; (F+1)²>N                                   ┃
// ┃ Source / Fuente: auditor_descarte.py:732–798; TANA.md §5.6                  ┃
// ┃ At least two distinct previously certified odd primes / Al menos dos primos ┃
// ┃ impares distintos certificados previamente. q | N−1 before ancestor_order.  ┃
// ┃ MA-3 uses progression_bound; F-19 uses fermat_condition.                    ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool ancestor_domain(const Z& N,const Z& q) { return q>2 && q<N && q%2==1; }
template<class Z,class Ops> bool ancestor_divides(const Z& N,const Z& q,const Ops& op) { return op.mod(Z(N-1),q)==0; }
template<class Z> Z ancestor_product(const Z& F,const Z& q) { return F*q; }
template<class Z,class Ops> bool ancestor_order(const Z& N,const Z& q,const Z& a,const Ops& op) { return order_condition(N,a,Z((N-1)/q),op); }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 09 — LUCAS RECURRENCE                                                 ┃
// ┃ Recurrencia de Lucas                                                  ┃
// ┃ Mathematics / Matemática: U₀=0, U₁=1; V₀=2, V₁=P; Xₖ₊₂=P Xₖ₊₁−Q Xₖ    ┃
// ┃ Source / Fuente: auditor_descarte.py:542–562; TANA.md §6 (Q=1)        ┃
// ┃ Doubling/addition expressions are reduced modulo N by exact Ops.      ┃
// ┃ Las expresiones se reducen módulo N mediante Ops exacto. N impar > 1. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> Z lucas_discriminant(const Z& P,const Z& Q) { return P*P-4*Q; }
template<class Z> Z lucas_next(const Z& P,const Z& Q,const Z& Xk,const Z& Xk1) { return P*Xk1-Q*Xk; }
template<class Z> Z lucas_double_u(const Z& U,const Z& V) { return U*V; }
template<class Z> Z lucas_double_v(const Z& V,const Z& Qk) { return V*V-2*Qk; }
template<class Z> Z inverse_two(const Z& N) { return (N+1)/2; }
template<class Z> Z lucas_add_u(const Z& P,const Z& U,const Z& V,const Z& inv2) { return (P*U+V)*inv2; }
template<class Z> Z lucas_add_v(const Z& D,const Z& P,const Z& U,const Z& V,const Z& inv2) { return (D*U+P*V)*inv2; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 10 — LUCAS CLOSURE / LU-1…LU-7                                                  ┃
// ┃ Cierre de Lucas                                                                 ┃
// ┃ Mathematics / Matemática: N+1=uF; (D/N)=−1; gcd(N,2PQD)=1                       ┃
// ┃ Source / Fuente: auditor_descarte.py:801–865; TANA.md §7                        ┃
// ┃ F certified prime; N odd ≥ 5; Uu and Un1 are exact sequence values or residues. ┃
// ┃ F primo certificado; Uu y Un1 son valores exactos o residuos de la sucesión.    ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool lucas_domain(const Z& N) { return N>3 && N%2==1; }
template<class Z> bool negative_identity(const Z& N,const Z& u,const Z& F) { return u>=1 && F>=3 && N+1==u*F; }
template<class Z,class Ops> bool lucas_character(const Z& D,const Z& N,const Ops& op) { return D!=0 && op.jacobi(D,N)==-1; }
template<class Z,class Ops> bool lucas_coprime(const Z& N,const Z& P,const Z& Q,const Z& D,const Ops& op) { return op.gcd(N,Z(2*P*Q*D))==1; }
template<class Z,class Ops> bool lucas_order(const Z& N,const Z& Uu,const Ops& op) { return op.gcd(Uu,N)==1; }
template<class Z,class Ops> bool lucas_zero(const Z& N,const Z& Un1,const Ops& op) { return op.mod(Un1,N)==0; }
template<class Z> bool lucas_bound(const Z& N,const Z& F) { return (F%2==1 && (2*F-1)*(2*F-1)>N) || (F-1)*(F-1)>N; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 11 — MILLER–RABIN RELATIONS                                          ┃
// ┃ Relaciones de Miller–Rabin                                           ┃
// ┃ Mathematics / Matemática: N−1=2ˢd; aᵈ≡1 or a^(2ʳd)≡−1 (mod N)        ┃
// ┃ Source / Fuente: auditor_descarte.py:569–590,418–425                 ┃
// ┃ 64-bit coverage is a theorem premise, not a hardware limit.          ┃
// ┃ La cobertura de 64 bits es premisa del criterio, no límite físico.   ┃
// ┃ Full witness evaluation and decomposition are deferred to execution. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool mr_initial_pass(const Z& N,const Z& x) { return x==1 || x==N-1; }
template<class Z> bool mr_chain_pass(const Z& N,const Z& x) { return x==N-1; }
template<class Z,class Ops> Z mr_square(const Z& N,const Z& x,const Ops& op) { return op.mod(Z(x*x),N); }
inline constexpr unsigned long mr64_bases[] = {2,325,9375,28178,450775,9780504,1795265022};
inline constexpr int mr_witness_bases[] = {2,3,5,7,11,13,17,19,23,29,31,37};
template<class Z> bool mr64_coverage(const Z& N) { Z bound=1; for(int i=0;i<64;++i) bound*=2; return N>3 && N%2==1 && N<bound; }

// ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
// ┃ 12 — ANCESTRAL AND ROOT RELATIONS / TEO-21                                       ┃
// ┃ Relaciones ancestrales y raíz                                                    ┃
// ┃ Mathematics / Matemática: q ∈ {nⱼ:j<i}; n_last=N                                 ┃
// ┃ Source / Fuente: auditor_descarte.py:906–925,1109–1174                           ┃
// ┃ Chain traversal, identity binding and proof storage are not implemented here.    ┃
// ┃ El recorrido, vínculo de identidad y almacenamiento de pruebas quedan separados. ┃
// ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
template<class Z> bool root_matches(const Z& N,const Z& root) { return N==root; }
constexpr bool ancestor_precedes(bool certified_before) { return certified_before; }
constexpr bool node_admissible(bool local_conditions,bool dependencies,bool distinct_node) { return local_conditions && dependencies && distinct_node; }

} // namespace experiment::auditor::mathematics
