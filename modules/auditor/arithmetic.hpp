// EXPERIMENT IMPLEMENTATION — SPARTACO / AUDITOR DESCARTE
// Author of source mathematics / Autor de la matemática: Ilver Villasmil
// Layer 02: arithmetic instruments / Capa 02: instrumentos aritméticos.
// No hardware policy, primality authority or execution scheduler.
#pragma once
#include <gmpxx.h>
#include <set>
#include <compare>
#include <utility>
#include <stdexcept>
namespace experiment::auditor::arithmetic {
// ┌─ 01 — Exact domains / Dominios exactos ──────────────────────┐
// │ Z ∈ ℤ; Q ∈ ℚ. GMP supplies exact arithmetic / aritmética exacta. │
// └─────────────────────────────────────────────────────────────┘
class Integer {
    mpz_class value_;
public:
    Integer() = default;
    Integer(int n): value_(n) {}
    explicit Integer(mpz_class n): value_(std::move(n)) {}
    explicit Integer(const char* decimal): value_(decimal,10) {}
    const mpz_class& native() const { return value_; }
    friend bool operator==(const Integer&,const Integer&) = default;
    friend auto operator<=>(const Integer& a,const Integer& b) {
        return mpz_cmp(a.value_.get_mpz_t(),b.value_.get_mpz_t()) <=> 0;
    }
    friend Integer operator+(const Integer&a,const Integer&b){return Integer(mpz_class(a.value_+b.value_));}
    friend Integer operator-(const Integer&a,const Integer&b){return Integer(mpz_class(a.value_-b.value_));}
    friend Integer operator*(const Integer&a,const Integer&b){return Integer(mpz_class(a.value_*b.value_));}
    friend Integer operator/(const Integer&,const Integer&);
    friend Integer operator%(const Integer&,const Integer&);
};
using Rational = mpq_class;
// ┌─ 02 — Quotient and residue / Cociente y residuo ─────────────┐
// │ a = bq+r; 0 ≤ r < b; b>0. Exact quotient requires r=0.       │
// │ Cociente exacto exige r=0; división por suelo separada.      │
// └─────────────────────────────────────────────────────────────┘
Integer floor_div(const Integer&,const Integer&);
Integer mod(const Integer&,const Integer&);
// ┌─ 03 — Powers / Potencias ───────────────────────────────────┐
// │ a^e, e≥0; exponent remains arbitrary precision / exacto.   │
// └─────────────────────────────────────────────────────────────┘
Integer power(const Integer&,const Integer&);
// ┌─ 04 — Number theory / Teoría de números ─────────────────────┐
// │ gcd(a,b); floor(sqrt(a)); Jacobi(a,n), n positive odd.      │
// │ MCD, raíz entera, símbolo de Jacobi con n impar positivo.    │
// └─────────────────────────────────────────────────────────────┘
Integer gcd(const Integer&,const Integer&);
Integer isqrt(const Integer&);
int jacobi(const Integer&,const Integer&);
Integer maximum(const Integer&,const Integer&);
// ┌─ 05 — Exact radical / Radical exacto ────────────────────────┐
// │ a+b√r; r≥0. No decimal approximation / sin aproximación.   │
// └─────────────────────────────────────────────────────────────┘
struct Radical { Integer a,b,r; };
Radical root(const Integer&);
Radical operator-(const Radical&,const Integer&);
Radical square(const Radical&);
bool operator>=(const Integer&,const Radical&);
// ┌─ 06 — Finite sets / Conjuntos finitos ───────────────────────┐
// │ A∩B, A⊆B, A=∅, ∏a. Explicit finite sets / conjuntos finitos. │
// └─────────────────────────────────────────────────────────────┘
struct Set { std::set<Integer> values; };
Set intersection(const Set&,const Set&);
bool subset(const Set&,const Set&);
bool empty(const Set&);
Integer product(const Set&);
}
