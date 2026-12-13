// AUDITOR DESCARTE
// Author of source mathematics / Autor de la matemática: Ilver Villasmil
// Layer 02: arithmetic instruments / Capa 02: instrumentos aritméticos.
// No hardware policy, primality authority or execution scheduler.
#pragma once
#include <gmpxx.h>
#include <concepts>
#include <type_traits>
#include <vector>
#include <limits>
#include <set>
#include <compare>
#include <utility>
#include <stdexcept>
#include <algorithm>
#include <iterator>
namespace experiment::auditor::arithmetic {
// ┌─ 01 — Exact domains / Dominios exactos ──────────────────────┐
// │ Z ∈ ℤ; Q ∈ ℚ. GMP supplies exact arithmetic / aritmética exacta. │
// └─────────────────────────────────────────────────────────────┘
class Integer {
    mpz_class value_;
public:
    Integer() = default;
    // Exact native conversion / Conversión nativa exacta (no narrowing).
    template<std::integral T> requires (!std::same_as<T,bool>)
    Integer(T n) {
        using U = std::make_unsigned_t<T>;
        U magnitude = static_cast<U>(n);
        if constexpr (std::is_signed_v<T>) if(n<0) magnitude=U(0)-magnitude;
        mpz_import(value_.get_mpz_t(),1,1,sizeof(U),0,
                   sizeof(U)*std::numeric_limits<unsigned char>::digits-std::numeric_limits<U>::digits,&magnitude);
        if constexpr (std::is_signed_v<T>) if(n<0) mpz_neg(value_.get_mpz_t(),value_.get_mpz_t());
    }
    Integer(bool) = delete;
    template<std::floating_point T> Integer(T) = delete;
    explicit Integer(mpz_class n): value_(std::move(n)) {}
    explicit Integer(const char* decimal): value_(decimal,10) {}
    const mpz_class& native() const { return value_; }
    friend bool operator==(const Integer&,const Integer&) = default;
    friend auto operator<=>(const Integer& a,const Integer& b) {
        return mpz_cmp(a.value_.get_mpz_t(),b.value_.get_mpz_t()) <=> 0;
    }
    friend Integer operator-(const Integer&a){return Integer(mpz_class(-a.value_));}
    friend Integer operator+(const Integer&a,const Integer&b){return Integer(mpz_class(a.value_+b.value_));}
    friend Integer operator-(const Integer&a,const Integer&b){return Integer(mpz_class(a.value_-b.value_));}
    friend Integer operator*(const Integer&a,const Integer&b){return Integer(mpz_class(a.value_*b.value_));}
    friend Integer operator/(const Integer&,const Integer&);
    friend Integer operator%(const Integer&,const Integer&);
};
class Rational {
    mpq_class value_;
public:
    Rational(const Integer& a, const Integer& b = Integer(1));
    Integer numerator() const;
    Integer denominator() const;
    friend Rational operator+(const Rational&,const Rational&);
    friend Rational operator-(const Rational&,const Rational&);
    friend Rational operator*(const Rational&,const Rational&);
    friend Rational operator/(const Rational&,const Rational&);
    friend bool operator==(const Rational&,const Rational&) = default;
    friend std::strong_ordering operator<=>(
    const Rational&,
    const Rational&
);
    friend Rational operator-(const Rational&);
};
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
template<class F>
bool exists(
    const Integer& a,
    const Integer& b,
    F f
) {
    for(Integer i=a; i<b; i=i+1)
        if(f(i)) return true;

    return false;
}
// ┌─ 05 — Exact radical / Radical exacto ────────────────────────┐
// │ a+b√r; r≥0. No decimal approximation / sin aproximación.   │
// └─────────────────────────────────────────────────────────────┘
struct Radical { const Integer a,b,r; Radical(Integer, Integer, Integer); };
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
// ┌─ 07 — Exact primitives / Primitivas exactas ─────────────────┐
// │ |a|, a^e mod n, a⁻¹ mod n, a=2^s d; d odd / impar.          │
// └─────────────────────────────────────────────────────────────┘
Integer absolute(const Integer&);
Integer power_mod(const Integer&,const Integer&,const Integer&);
Integer inverse_mod(const Integer&,const Integer&);
Integer bit_length(const Integer&);
Integer decimal_length(const Integer&);
std::pair<Integer,Integer> decompose_twos(const Integer&);
// ┌─ 08 — Finite reductions / Reducciones finitas ──────────────┐
// │ Σ f(i), ∏ f(i), ∀ i in [a,b); multiplicity preserved.       │
// │ Multiplicidad conservada; intervalo semiabierto.            │
// └─────────────────────────────────────────────────────────────┘
Integer cardinality(const Set&);
bool contains(const Set&,const Integer&);
using Factors = std::vector<std::pair<Integer,Integer>>;
Integer factor_product(const Factors&);
template<class F> Integer sum(const Integer&a,const Integer&b,F f){
    Integer r=0; for(Integer i=a;i<b;i=i+1) r=r+f(i); return r;
}
template<class F>
Integer product(
    const Integer& a,
    const Integer& b,
    F f
) {
    Integer r = 1;

    for(Integer i=a; i<b; i=i+1)
        r = r*f(i);

    return r;
}
template<class F> bool all(const Integer&a,const Integer&b,F f){
    for(Integer i=a;i<b;i=i+1) if(!f(i)) return false;
    return true;
}
} // namespace experiment::auditor::arithmetic
