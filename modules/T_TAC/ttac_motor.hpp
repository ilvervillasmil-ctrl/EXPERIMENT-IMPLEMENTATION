// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
// ▓  UIS–TANA–OMEGA / SPARTACO — T-TAC
// ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
//
// RESOURCE:             UNIFIED T-TAC MATHEMATICS
// Author:               Ilver Villasmil
// Container module:     T_TAC
// File:                 modules/T_TAC/ttac_motor.hpp
// Language:             C++23
// ··────────────────────────────────────────────────────────────────────··
// • FUNCTION
// ··────────────────────────────────────────────────────────────────────··
//
// Exact arithmetic, geometry, structural reduction and representation.
// T-TAC-01 through T-TAC-24 share one mathematical authority.
// ··────────────────────────────────────────────────────────────────────··
// ··────────────────────────────────────────────────────────────────────··
// • DESIGN DECISION
// ··────────────────────────────────────────────────────────────────────··
//
// No direct GMP/MPFR dependency, device access or resource policy.
// Z must provide exact signed integer operations; bounded types are valid
// only when every intermediate result is representable.
// ··────────────────────────────────────────────────────────────────────··
// ··────────────────────────────────────────────────────────────────────··
// • CONTRACT AND COMPILATION
// ··────────────────────────────────────────────────────────────────────··
//
// Integer division / and % must truncate toward zero. floor_div corrects
// this convention for negative numerators. Rational denominators are positive.
// Prime lists must be certified externally; local checks are not certification.
// Exceptions indicate violated checked premises, not mathematical verdicts.
// Header-only C++23; compile through a translation unit with an exact provider.
// Documentation describes the existing implementation, not a full proof audit.
// ··────────────────────────────────────────────────────────────────────··
#pragma once

#include <string>
#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <functional>
#include <map>
#include <limits>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>
namespace spartaco::t_tac::ttac_motor {
inline void require(bool condition)
{
    if (!condition)
        throw std::domain_error("T-TAC: invalid mathematical premise");
}

// ··────────────────────────────────────────────────────────────────────··
// • abs
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// |a| = a if a >= 0, otherwise -a.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z abs(Z a)
{
    if constexpr (std::numeric_limits<Z>::is_bounded && std::numeric_limits<Z>::is_signed)
        require(a != std::numeric_limits<Z>::lowest());
    return a < Z(0) ? Z(-a) : a;
}

// División euclidiana: b > 0.
// ··────────────────────────────────────────────────────────────────────··
// • floor_div
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// b > 0; q = floor(a/b); a = bq+r, 0 <= r < b.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z floor_div(Z a, Z b)
{
    require(b > Z(0));

    Z q = a / b;
    Z r = a % b;

    if (r < Z(0))
        --q;

    return q;
}

// ··────────────────────────────────────────────────────────────────────··
// • ceil_div
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// b > 0; ceil(a/b) = -floor(-a/b).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z ceil_div(Z a, Z b)
{
    require(b > Z(0));
    Z q = a / b;
    if (a % b > Z(0)) ++q;
    return q;
}

// ··────────────────────────────────────────────────────────────────────··
// • mod
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// m > 0; r = a-m floor(a/m), 0 <= r < m.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z mod(Z a, Z m)
{
    require(m > Z(0));

    Z r = a % m;

    if (r < Z(0))
        r += m;

    return r;
}

// ··────────────────────────────────────────────────────────────────────··
// • gcd
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// gcd(a,b) = gcd(|a|,|b|); gcd(a,0)=|a|. Euclidean recurrence.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z gcd(Z a, Z b)
{
    a = abs<Z>(a);
    b = abs<Z>(b);

    while (b != Z(0)) {
        Z r = a % b;
        a = b;
        b = r;
    }

    return a;
}

// ··────────────────────────────────────────────────────────────────────··
// • lcm
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// lcm(a,b)=|ab|/gcd(a,b) for nonzero inputs; otherwise 0.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z lcm(Z a, Z b)
{
    if (a == Z(0) || b == Z(0))
        return Z(0);

    return abs<Z>((a / gcd<Z>(a, b)) * b);
}

// ··────────────────────────────────────────────────────────────────────··
// • power
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// e >= 0; result = base^e, including base^0=1.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z power(Z base, Z exponent)
{
    require(exponent >= Z(0));

    Z result = 1;

    while (exponent > Z(0)) {
        if (exponent % Z(2) != Z(0))
            result *= base;

        exponent /= Z(2);

        if (exponent != Z(0))
            base *= base;
    }

    return result;
}

// ··────────────────────────────────────────────────────────────────────··
// • cube
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// B^3 = B*B*B.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z cube(Z b)
{
    return b * b * b;
}

// Fracción exacta normalizada.
template<class Z>
class Rational {
    // Immutable components: even a throwing assignment cannot split the pair.
    const Z numerator_;
    const Z denominator_;
    struct Normalized { Z n; Z d; };
    static Normalized normalize(Z n, Z d) {
        require(d != Z(0));
        // Native providers reject unrepresentable intermediate magnitudes.
        if constexpr (std::numeric_limits<Z>::is_bounded && std::numeric_limits<Z>::is_signed) {
            require(n != std::numeric_limits<Z>::lowest());
            require(d != std::numeric_limits<Z>::lowest());
        }
        if (d < Z(0)) { n = -n; d = -d; }
        const Z g = gcd<Z>(n, d);
        return {Z(n/g), Z(d/g)};
    }
    explicit Rational(Normalized v) : numerator_(v.n), denominator_(v.d) {}
public:
    Rational(Z n, Z d) : Rational(normalize(n,d)) {}
    Z numerator() const { return numerator_; }
    Z denominator() const { return denominator_; }
};

template<class Z>
struct Coordinate3 {
    Z x;
    Z y;
    Z z;
};

template<class Z>
struct Coordinate2 {
    Z u;
    Z v;
};

// T-TAC-01
// n = L + x + By + B²z.
// ··────────────────────────────────────────────────────────────────────··
// • address
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-01. B >= 1; 0 <= x,y,z < B. n=L+x+By+B²z.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z address(Z L, Z B, Coordinate3<Z> c)
{
    require(B > Z(0));

    require(c.x >= Z(0) && c.x < B);
    require(c.y >= Z(0) && c.y < B);
    require(c.z >= Z(0) && c.z < B);

    return L + c.x + B*c.y + B*B*c.z;
}

// ··────────────────────────────────────────────────────────────────────··
// • coordinates
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-01. 0 <= r=n-L < B³. x=r mod B; y=floor(r/B) mod B; z=floor(r/B²). Inverse of address.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Coordinate3<Z> coordinates(Z L, Z B, Z n)
{
    require(B > Z(0));

    Z r = n - L;

    require(r >= Z(0) && r < cube(B));

    return {
        mod(r, B),
        mod<Z>(r/B, B),
        r/(B*B)
    };
}

// Sequences as mathematical objects, not as memory layouts.
// ··────────────────────────────────────────────────────────────────────··
// • Sequence
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// A finite sequence (s_0,...,s_{n-1}) is the pair (n, i -> s_i), 0<=i<n.
// A provider exposes count() = n, term(i) = s_i, value_type and index_type.
// index_type is part of the provider: it need not be std::size_t, and the terms
// need not be stored, contiguous or even finite in memory (generated on demand).
// Mathematical results do not depend on how a provider obtains its terms.
//
// Semantic requirements on a provider (not checkable by the compiler):
//   n = count() >= 0 and 0 <= i < n are valid arguments of term(i);
//   term(i) is a pure function of i for the whole duration of an evaluation
//   (the same i always yields the same value: f_t(i) = f_t'(i) at any two times
//   t, t' of the evaluation);
//   index_type must represent every index 0..n inclusive, since n is compared.
// ··────────────────────────────────────────────────────────────────────··
template<class S>
concept Sequence = requires(const S& s, typename S::index_type i) {
    typename S::value_type;
    typename S::index_type;
    { s.count() } -> std::convertible_to<typename S::index_type>;
    { s.term(i) } -> std::convertible_to<typename S::value_type>;
};

// Validate the provider's declared count before using it as a bound.
template<Sequence S>
typename S::index_type checked_count(const S& s) {
    using I = typename S::index_type;
    const I n = s.count();
    require(n >= I(0));
    return n;
}


// ··────────────────────────────────────────────────────────────────────··
// • SpanSequence
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// Adapter of a materialized contiguous range to the Sequence contract.
// Every std::span entry point of this file that has a Sequence entry point
// delegates to it; the span overload is only a materialized-storage adapter.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
struct SpanSequence {
    using value_type = Z;
    using index_type = std::size_t;

    std::span<const Z> data;

    index_type count() const { return data.size(); }
    const Z& term(index_type i) const { require(i < data.size()); return data[i]; }
};

// T-TAC-01 — Generalización dimensional.
// M = product(B_i).
// ··────────────────────────────────────────────────────────────────────··
// • dimensional_capacity
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// Proposed generalization of T-TAC-01. d>=1; B_i>=1; M=product B_i.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type dimensional_capacity(const S& bases)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    require(checked_count(bases) > Index(0));

    Z M = 1;

    for (Index i = Index(0); i < checked_count(bases); i = i + Index(1)) {
        const Z B = bases.term(i);
        require(B > Z(0));
        M *= B;
    }

    return M;
}

template<class Z>
Z dimensional_capacity(std::span<const Z> bases)
{
    return dimensional_capacity(SpanSequence<Z>{bases});
}

// n = L + kM + sum(x_i*w_i).
// ··────────────────────────────────────────────────────────────────────··
// • dimensional_address
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// w_i=product_{j<i} B_j; n=L+kM+sum x_i w_i; k>=0; 0<=x_i<B_i.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence SB, Sequence SC>
    requires std::same_as<typename SB::value_type, typename SC::value_type> &&
             std::same_as<typename SB::index_type, typename SC::index_type>
typename SB::value_type dimensional_address(
    typename SB::value_type L,
    typename SB::value_type k,
    const SB& bases,
    const SC& coordinates)
{
    using Z = typename SB::value_type;
    using Index = typename SB::index_type;

    require(checked_count(bases) > Index(0));
    require(checked_count(bases) == checked_count(coordinates));
    require(k >= Z(0));

    Z r = 0;
    Z w = 1;

    for (Index i = Index(0); i < checked_count(bases); i = Index(i + Index(1))) {
        const Z B = bases.term(i);
        const Z x = coordinates.term(i);

        require(B > Z(0));
        require(x >= Z(0));
        require(x < B);

        r += x*w;
        w *= B;
    }

    return L + k*w + r;
}

template<class Z>
Z dimensional_address(
    Z L,
    Z k,
    std::span<const Z> bases,
    std::span<const Z> coordinates)
{
    return dimensional_address(
        L, k, SpanSequence<Z>{bases}, SpanSequence<Z>{coordinates});
}

template<class Z>
struct DimensionalPosition {
    Z cycle;
    std::vector<Z> coordinates;
};

// ··────────────────────────────────────────────────────────────────────··
// • dimensional_inverse
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// s=n-L>=0; k=floor(s/M); r=s mod M; x_i=floor(r/w_i) mod B_i.
// ··────────────────────────────────────────────────────────────────────··
// Progressive emission: emit(x_i) is called once per coordinate, in order i=0..d-1,
// and the cycle k is returned. No coordinate container is required.
template<Sequence S, class Emit>
typename S::value_type dimensional_inverse(
    typename S::value_type L,
    typename S::value_type n,
    const S& bases,
    Emit&& emit)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    require(n >= L);

    Z M = dimensional_capacity(bases);
    Z s = n - L;
    Z r = mod(s, M);

    for (Index i = Index(0); i < checked_count(bases); i = Index(i + Index(1))) {
        const Z B = bases.term(i);
        emit(Z(mod(r, B)));
        r /= B;
    }

    return s/M;
}

template<class Z>
DimensionalPosition<Z> dimensional_inverse(
    Z L,
    Z n,
    std::span<const Z> bases)
{
    DimensionalPosition<Z> result{Z(0), {}};

    result.cycle = dimensional_inverse(
        L, n, SpanSequence<Z>{bases},
        [&](const Z& x) { result.coordinates.push_back(x); });

    return result;
}

// T-TAC-02
// Cada sección cúbica elemental contiene B² posiciones.
// ··────────────────────────────────────────────────────────────────────··
// • section_cardinality
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-02. B>=1; each elementary coordinate or equality-diagonal section has B² positions.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z section_cardinality(Z B)
{
    require(B > Z(0));
    return B*B;
}

enum class Section {
    x, y, z, xy, xz, yz
};

// ··────────────────────────────────────────────────────────────────────··
// • in_section
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-02. Tests x=value, y=value, z=value, x=y, x=z or y=z. Caller supplies valid coordinates; diagonal tests ignore value.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
bool in_section(
    Coordinate3<Z> c,
    Section section,
    Z value)
{
    switch (section) {
        case Section::x:  return c.x == value;
        case Section::y:  return c.y == value;
        case Section::z:  return c.z == value;
        case Section::xy: return c.x == c.y;
        case Section::xz: return c.x == c.z;
        case Section::yz: return c.y == c.z;
    }

    return false;
}

// T-TAC-03
// S(B) = B³ - max(B-2,0)³.
// ··────────────────────────────────────────────────────────────────────··
// • interior
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-03. I(B)=max(B-2,0)^3, B>=1.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z interior(Z B)
{
    require(B > Z(0));

    if (B <= Z(2))
        return Z(0);

    return cube<Z>(B-Z(2));
}

// ··────────────────────────────────────────────────────────────────────··
// • boundary
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-03. S(B)=B³-I(B).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z boundary(Z B)
{
    return cube(B) - interior(B);
}

// Generalización a dimensiones arbitrarias.
// ··────────────────────────────────────────────────────────────────────··
// • dimensional_boundary
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// Proposed generalization: S=product B_i - product max(B_i-2,0).
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type dimensional_boundary(const S& bases)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    Z total = dimensional_capacity(bases);
    Z inner = 1;

    for (Index i = Index(0); i < checked_count(bases); i = i + Index(1)) {
        const Z B = bases.term(i);
        if (B <= Z(2))
            return total;

        inner *= B-Z(2);
    }

    return total-inner;
}

template<class Z>
Z dimensional_boundary(std::span<const Z> bases)
{
    return dimensional_boundary(SpanSequence<Z>{bases});
}

// T-TAC-04
// S_0 = 1; S_k = 24k²+2.
// ··────────────────────────────────────────────────────────────────────··
// • concentric_layer
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-04. S(0)=1; S(k)=(2k+1)^3-(2k-1)^3=24k²+2 for k>=1.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z concentric_layer(Z k)
{
    require(k >= Z(0));

    if (k == Z(0))
        return Z(1);

    return Z(24)*k*k + Z(2);
}

// ··────────────────────────────────────────────────────────────────────··
// • layer_of
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// Odd B>=1; r=(B-1)/2; k=max(|x-r|,|y-r|,|z-r|).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z layer_of(Z B, Coordinate3<Z> c)
{
    require(B > Z(0));
    require(mod(B, Z(2)) == Z(1));

    require(c.x >= Z(0) && c.x < B);
    require(c.y >= Z(0) && c.y < B);
    require(c.z >= Z(0) && c.z < B);

    Z r = (B-Z(1))/Z(2);

    return std::max({
        abs<Z>(c.x-r),
        abs<Z>(c.y-r),
        abs<Z>(c.z-r)
    });
}

// T-TAC-05
// B_k = p^(3^k).
// ··────────────────────────────────────────────────────────────────────··
// • recursive_growth
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-05. p>=2, k>=0; B_k=p^(3^k), B_{k+1}=B_k³.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z recursive_growth(Z p, Z k)
{
    require(p >= Z(2));
    require(k >= Z(0));

    return power(p, power(Z(3), k));
}

// T-TAC-06
// n' = 2L + B³ - 1 - n.
// ··────────────────────────────────────────────────────────────────────··
// • central_symmetry
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-06. n'=2L+B³-1-n; n in [L,L+B³). Involution.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z central_symmetry(Z L, Z B, Z n)
{
    require(B > Z(0));
    require(n >= L && n < L+cube(B));

    return Z(2)*L + cube(B) - Z(1) - n;
}

// ··────────────────────────────────────────────────────────────────────··
// • center
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-06. Odd B: L+(B³-1)/2; even B: no single central integer position.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
std::optional<Z> center(Z L, Z B)
{
    require(B > Z(0));

    if (mod(B, Z(2)) == Z(0))
        return std::nullopt;

    return L + (cube(B)-Z(1))/Z(2);
}

// T-TAC-09
// u = x; v = y + Bz.
// ··────────────────────────────────────────────────────────────────────··
// • cube_to_torus
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-09. u=x; v=y+Bz; 0<=u<B, 0<=v<B².
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Coordinate2<Z> cube_to_torus(
    Z B,
    Coordinate3<Z> c)
{
    require(B > Z(0));
    require(c.x >= Z(0) && c.x < B);
    require(c.y >= Z(0) && c.y < B);
    require(c.z >= Z(0) && c.z < B);

    return {c.x, c.y+B*c.z};
}

// ··────────────────────────────────────────────────────────────────────··
// • torus_to_cube
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-09. x=u; y=v mod B; z=floor(v/B).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Coordinate3<Z> torus_to_cube(
    Z B,
    Coordinate2<Z> c)
{
    require(B > Z(0));
    require(c.u >= Z(0) && c.u < B);
    require(c.v >= Z(0) && c.v < B*B);

    return {
        c.u,
        mod(c.v, B),
        c.v/B
    };
}

// T-TAC-10
// D = gcd(M,q); T = M/D.
template<class Z>
struct OrbitalClosure {
    Z number_of_orbits;
    Z orbit_length;
};

// ··────────────────────────────────────────────────────────────────────··
// • orbital_closure
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-10. Translation by q on Z/MZ, M>0: gcd(M,q) orbits, length M/gcd(M,q).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
OrbitalClosure<Z> orbital_closure(Z M, Z q)
{
    require(M > Z(0));

    Z D = gcd<Z>(M, q);

    return {D, M/D};
}

// T-TAC-07
// r = (-L - By - B²z) mod p.
// ··────────────────────────────────────────────────────────────────────··
// • row_residue
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-07. r=(-L-By-B²z) mod p; B>0,p>1,0<=y,z<B.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z row_residue(Z L, Z B, Z p, Z y, Z z)
{
    require(B > Z(0));
    require(p > Z(1));
    require(y >= Z(0) && y < B);
    require(z >= Z(0) && z < B);

    return mod<Z>(-L - B*y - B*B*z, p);
}

// ··────────────────────────────────────────────────────────────────────··
// • row_occupation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-07. Count x in [0,B) congruent to r: 0 if r>=B, else 1+floor((B-1-r)/p).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z row_occupation(Z L, Z B, Z p, Z y, Z z)
{
    Z r = row_residue(L, B, p, y, z);

    if (r >= B)
        return Z(0);

    return Z(1) + (B - Z(1) - r) / p;
}

// T-TAC-08
// x + by + b²z ≡ -L (mod p).
template<class Z>
struct ModularOrientation {
    Z b;
    Z b_squared;
    Z rhs;
};

// ··────────────────────────────────────────────────────────────────────··
// • orientation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-08. b=B mod p; b2=b² mod p; rhs=(-L) mod p.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
ModularOrientation<Z> orientation(Z L, Z B, Z p)
{
    require(B > Z(0));
    require(p > Z(1));

    Z b = mod(B, p);

    return {
        b,
        mod<Z>(b*b, p),
        mod<Z>(-L, p)
    };
}

// T-TAC-11
// W_q = product of all primes p < q.
//
// Premisa externa:
// primes contiene exactamente los primos menores que q,
// ordenados, sin duplicados y certificados por su autoridad.
// ··────────────────────────────────────────────────────────────────────··
// • primorial
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-11. W_q=product_{p<q} p; empty product=1. Caller guarantees complete distinct prime base.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type primorial(const S& primes)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    Z result = 1;

    for (Index i = Index(0); i < checked_count(primes); i = i + Index(1)) {
        const Z p = primes.term(i);
        require(p > Z(1));
        result *= p;
    }

    return result;
}

template<class Z>
Z primorial(std::span<const Z> primes)
{
    return primorial(SpanSequence<Z>{primes});
}

// ··────────────────────────────────────────────────────────────────────··
// • factorial_period
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-11. P_q=q W_q; q prime and complete smaller prime base required for family interpretation.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type factorial_period(typename S::value_type q, const S& primes)
{
    using Z = typename S::value_type;

    require(q > Z(1));

    return q * primorial(primes);
}

template<class Z>
Z factorial_period(Z q, std::span<const Z> primes)
{
    return factorial_period(q, SpanSequence<Z>{primes});
}

// ··────────────────────────────────────────────────────────────────────··
// • family_member
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// n>=q², q divides n, gcd(n/q,W_q)=1. Outside active domain returns false.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
bool family_member(
    typename S::value_type n,
    typename S::value_type q,
    const S& primes)
{
    using Z = typename S::value_type;

    require(q > Z(1));

    if (n < q*q || mod(n, q) != Z(0))
        return false;

    Z k = n / q;

    return gcd<Z>(k, primorial(primes)) == Z(1);
}

template<class Z>
bool family_member(
    Z n,
    Z q,
    std::span<const Z> primes)
{
    return family_member(n, q, SpanSequence<Z>{primes});
}

// T-TAC-12
// Cantidad exacta de múltiplos en [L,U].
// ··────────────────────────────────────────────────────────────────────··
// • multiples
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-12. Inclusive [L,U]: floor(U/q)-floor((L-1)/q); empty interval returns 0.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z multiples(Z q, Z L, Z U)
{
    require(q > Z(0));

    if (U < L)
        return Z(0);

    return floor_div(U, q)
         - floor_div<Z>(L-Z(1), q);
}

// T-TAC-13
// P | Q => (n mod Q) mod P = n mod P.
// ··────────────────────────────────────────────────────────────────────··
// • primorial_projection
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-13. P,Q>0; P divides Q; (n mod Q) mod P=n mod P.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z primorial_projection(Z n, Z P, Z Q)
{
    require(P > Z(0) && Q > Z(0));
    require(mod(Q, P) == Z(0));

    return mod(mod(n, Q), P);
}

// T-TAC-14
// phi(P) = product(p - 1).
// ··────────────────────────────────────────────────────────────────────··
// • residual_occupation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-14. phi(W)=product(p-1), for distinct prime factors.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type residual_occupation(const S& primes)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    Z result = 1;

    for (Index i = Index(0); i < checked_count(primes); i = i + Index(1)) {
        const Z p = primes.term(i);
        require(p > Z(1));
        result *= p - Z(1);
    }

    return result;
}

template<class Z>
Z residual_occupation(std::span<const Z> primes)
{
    return residual_occupation(SpanSequence<Z>{primes});
}

// ··────────────────────────────────────────────────────────────────────··
// • residual_density
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-14. rho=phi(W)/W, exact rational.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
Rational<typename S::value_type> residual_density(const S& primes)
{
    return {
        residual_occupation(primes),
        primorial(primes)
    };
}

template<class Z>
Rational<Z> residual_density(std::span<const Z> primes)
{
    return residual_density(SpanSequence<Z>{primes});
}

// T-TAC-15
// Intersección modular mediante mcm.
// Para primos distintos coincide con su producto.
// ··────────────────────────────────────────────────────────────────────··
// • intersection_modulus
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-15. Q=lcm(m_i), m_i>0; empty list gives 1.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type intersection_modulus(const S& moduli)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    Z m = 1;

    for (Index i = Index(0); i < checked_count(moduli); i = i + Index(1)) {
        const Z p = moduli.term(i);
        require(p > Z(0));
        m = lcm<Z>(m, p);
    }

    return m;
}

template<class Z>
Z intersection_modulus(std::span<const Z> moduli)
{
    return intersection_modulus(SpanSequence<Z>{moduli});
}

// ··────────────────────────────────────────────────────────────────────··
// • modular_intersection
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-15. All m_i divide n iff lcm(m_i) divides n.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
bool modular_intersection(
    typename S::value_type n,
    const S& moduli)
{
    using Z = typename S::value_type;

    return mod(n, intersection_modulus(moduli)) == Z(0);
}

template<class Z>
bool modular_intersection(
    Z n,
    std::span<const Z> moduli)
{
    return modular_intersection(n, SpanSequence<Z>{moduli});
}

// Inversión modular exacta.
// ··────────────────────────────────────────────────────────────────────··
// • modular_inverse
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// m>1. Returns a^(-1) mod m iff gcd(a,m)=1; otherwise nullopt.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
std::optional<Z> modular_inverse(Z a, Z m)
{
    require(m > Z(1));

    Z r0 = m;
    Z r1 = mod(a, m);
    Z t0 = 0;
    Z t1 = 1;

    while (r1 != Z(0)) {
        Z q = r0 / r1;

        Z r = r0 - q*r1;
        Z t = t0 - q*t1;

        r0 = r1;
        r1 = r;

        t0 = t1;
        t1 = t;
    }

    if (r0 != Z(1))
        return std::nullopt;

    return mod(t0, m);
}

// T-TAC-16
// A + alpha*i + beta*j ≡ 0 (mod p).
// ··────────────────────────────────────────────────────────────────────··
// • section_incidence
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-16. A+alpha*i+beta*j congruent to 0 mod p.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
bool section_incidence(
    Z A, Z alpha, Z beta,
    Z i, Z j, Z p)
{
    require(p > Z(1));

    return mod<Z>(A + alpha*i + beta*j, p) == Z(0);
}

// ··────────────────────────────────────────────────────────────────────··
// • section_residue
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-16. If gcd(alpha,p)=1, i= -alpha^(-1)(A+beta*j) mod p. Nullopt means no inverse, not necessarily no solutions.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
std::optional<Z> section_residue(
    Z A, Z alpha, Z beta,
    Z j, Z p)
{
    auto inverse = modular_inverse(alpha, p);

    if (!inverse)
        return std::nullopt;

    return mod<Z>(-(*inverse)*(A + beta*j), p);
}


/*
 * SPARTACO — T-TAC / T-REIM
 * Autor: Ilver Villasmil
 * Archivo: modules/T_TAC/ttac_motor.hpp
 *
 * T-TAC-17, 18, 19, 20.
 *
 * Sin caché administrativa.
 * Sin políticas de memoria.
 * Sin generación de bases primas.
 */






// T-TAC-17
// C(d) = floor(b/d) - floor((a-1)/d).
// ··────────────────────────────────────────────────────────────────────··
// • divisor_occupation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-17. C(d)=floor(b/d)-floor((a-1)/d) for a<=b,d>0; empty interval gives 0.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z divisor_occupation(Z a, Z b, Z d)
{
    require(d > Z(0));

    return multiples(d, a, b);
}

// Anulación estructural hereditaria.
// C(d)=0 => C(dp)=0 para todo p entero positivo.
// ··────────────────────────────────────────────────────────────────────··
// • hereditary_annulment
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-17. Tests C(d)=0; since multiples of dm are a subset of multiples of d, C(dm)=0 for m>=1.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
bool hereditary_annulment(Z a, Z b, Z d)
{
    return divisor_occupation(a, b, d) == Z(0);
}

// T-TAC-18
// Conservación exacta de la inversión de Möbius.
//
// H(a,b,W) = sum_{d|W} mu(d)*C(d).
//
// Premisa: la base contiene primos distintos.
// ··────────────────────────────────────────────────────────────────────··
// • mobius_branch
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-18. Signed subset expansion from divisor d and suffix i; prune C(d)=0. Caller supplies valid suffix and distinct primes.
// ··────────────────────────────────────────────────────────────────────··

// Continuation of the expansion: (next suffix index, divisor, sign).
// It is a mathematical object, independent of where it is stored.
template<class Z, class Index = std::size_t>
struct MobiusContinuation {
    Index next;
    Z d;
    bool positive;
};

// ··────────────────────────────────────────────────────────────────────··
// • ContinuationStore
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// Storage of pending continuations is instrumental, not mathematical: any LIFO
// container of frames C (empty, back, push_back, pop_back) yields the same value.
// std::vector is only the default adapter. A store passed in must be empty on
// entry and is left empty on return.
// ··────────────────────────────────────────────────────────────────────··
template<class Store, class Frame>
concept ContinuationStore = requires(Store& st, Frame f) {
    { st.empty() } -> std::convertible_to<bool>;
    { st.back() } -> std::convertible_to<Frame&>;
    st.push_back(f);
    st.pop_back();
};

template<Sequence S, class Store>
    requires ContinuationStore<Store, MobiusContinuation<typename S::value_type, typename S::index_type>>
typename S::value_type mobius_branch(
    typename S::value_type a,
    typename S::value_type b,
    const S& primes,
    typename S::index_type i,
    typename S::value_type d,
    bool positive,
    Store& pending)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    require(pending.empty());

    require(i >= Index(0) && i <= checked_count(primes));
    Z C = divisor_occupation(a, b, d);

    if (C == Z(0))
        return Z(0);

    Z result = positive ? C : Z(-C);

    // The expansion is evaluated over an explicit continuation state
    // (next suffix index, divisor, sign), not over the call stack.
    pending.push_back({i, d, positive});

    while (!pending.empty()) {
        auto& c = pending.back();

        if (!(c.next < checked_count(primes))) {
            pending.pop_back();
            continue;
        }

        const Index j = c.next;
        c.next = Index(j + Index(1));

        const Z p = primes.term(j);
        require(p > Z(1));

        const Z child_d = Z(c.d*p);
        const bool child_positive = !c.positive;
        const Z child_C = divisor_occupation(a, b, child_d);

        if (child_C == Z(0))
            continue;

        result += child_positive ? child_C : Z(-child_C);
        pending.push_back({Index(j + Index(1)), child_d, child_positive});
    }

    return result;
}

template<Sequence S>
typename S::value_type mobius_branch(
    typename S::value_type a,
    typename S::value_type b,
    const S& primes,
    typename S::index_type i,
    typename S::value_type d,
    bool positive)
{
    std::vector<MobiusContinuation<typename S::value_type, typename S::index_type>> pending;
    return mobius_branch(a, b, primes, i, d, positive, pending);
}

template<class Z>
Z mobius_branch(
    Z a,
    Z b,
    std::span<const Z> primes,
    std::size_t i,
    Z d,
    bool positive)
{
    return mobius_branch(a, b, SpanSequence<Z>{primes}, i, d, positive);
}

// ··────────────────────────────────────────────────────────────────────··
// • mobius_occupation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-18. H=sum_{d|W} mu(d) C(d), W squarefree.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S, class Store>
    requires ContinuationStore<Store, MobiusContinuation<typename S::value_type, typename S::index_type>>
typename S::value_type mobius_occupation(
    typename S::value_type a,
    typename S::value_type b,
    const S& primes,
    Store& pending)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    require(pending.empty());

    if (b < a)
        return Z(0);

    return mobius_branch(
        a, b, primes, Index(0), Z(1), true, pending
    );
}

template<Sequence S>
typename S::value_type mobius_occupation(
    typename S::value_type a,
    typename S::value_type b,
    const S& primes)
{
    std::vector<MobiusContinuation<typename S::value_type, typename S::index_type>> pending;
    return mobius_occupation(a, b, primes, pending);
}

template<class Z>
Z mobius_occupation(
    Z a,
    Z b,
    std::span<const Z> primes)
{
    return mobius_occupation(a, b, SpanSequence<Z>{primes});
}

// T-TAC-19
// Equivalencia del estado aritmético reducido.
template<class Z, class Index = std::size_t>
struct ReducedState {
    Index i;
    Z A;
    Z B;

    bool operator==(const ReducedState&) const = default;
};

// Continuation of the structural recurrence: a reduced state and its sign.
template<class Z, class Index = std::size_t>
struct RecurrenceContinuation {
    ReducedState<Z, Index> state;
    bool positive;
};

// ··────────────────────────────────────────────────────────────────────··
// • reduce_state
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-19. (i,A,B)=(i,floor((a-1)/d),floor(b/d)); equivalence is relative to a fixed prime suffix.
// ··────────────────────────────────────────────────────────────────────··
template<class Z, class Index = std::size_t>
ReducedState<Z, Index> reduce_state(
    Z a,
    Z b,
    Z d,
    std::type_identity_t<Index> i)
{
    require(d > Z(0));
    require(a <= b);
    require(i >= Index(0));

    return {
        i,
        floor_div<Z>(a-Z(1), d),
        floor_div(b, d)
    };
}

// T-TAC-20
//
// F(i,A,B) = F(i+1,A,B)
//          - F(i+1,floor(A/p_i),floor(B/p_i)).
//
// F(i,A,A) = 0.
// F(r,A,B) = B-A.
//
// El índice de implementación comienza en cero.
// ··────────────────────────────────────────────────────────────────────··
// • structural_recurrence
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-20. F(i,A,B)=F(i+1,A,B)-F(i+1,floor(A/p_i),floor(B/p_i)).
// F(i,A,A)=0; F(r,A,B)=B-A with zero-based indexing and r=prime count.
// Distinct primes are essential: p_j divides p_i*m iff p_j divides m for j>i.
//
// PROOF (proposed for incorporation into T-TAC-20; the treatise lists the formal
// proof as pending, so this block is a proposal and not part of the treatise text).
// Definition. For integers A<=B and distinct primes p_0..p_{r-1}:
//   F(i,A,B) = #{ n in (A,B] : p_j does not divide n for every j>=i }.
// Terminal cases. If A=B the interval (A,B] is empty, so F(i,A,A)=0.
//   For i=r the condition is vacuous, so F(r,A,B)=|(A,B]|=B-A.
// Recurrence. The integers counted by F(i+1,A,B) are those of (A,B] with no
//   p_j, j>i, dividing them. Those also counted by F(i,A,B) are exactly the ones
//   not divisible by p_i; hence F(i,A,B)=F(i+1,A,B)-E, where E is the number of
//   n in (A,B] divisible by p_i and by no p_j with j>i.
//   Write n=p_i*m. Then A<p_i*m<=B <=> floor(A/p_i)<m<=floor(B/p_i).
//   For j>i, p_j is a prime different from p_i, so p_j | p_i*m <=> p_j | m.
//   Therefore n -> m is a bijection from the set counted by E onto
//   { m in (floor(A/p_i),floor(B/p_i)] : p_j does not divide m, j>i },
//   whose cardinality is F(i+1,floor(A/p_i),floor(B/p_i)). Hence the recurrence.
// Occupation. H(a,b,W)=F(0,a-1,b): the integers of [a,b] coprime to W=prod p_j. QED
//
// Evaluation: signed sum of the leaves of the recurrence tree over an explicit
// continuation store (see ContinuationStore); no call-stack depth is involved.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S, class Store>
    requires ContinuationStore<Store, RecurrenceContinuation<typename S::value_type, typename S::index_type>>
typename S::value_type structural_recurrence(
    const S& primes,
    ReducedState<typename S::value_type, typename S::index_type> state,
    Store& pending)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    require(state.i >= Index(0) && state.i <= checked_count(primes));
    require(state.A <= state.B);
    require(pending.empty());

    // F(state) is the signed sum of the leaves of the recurrence tree.
    // Pending states and signs form an explicit continuation, not a call stack.
    Z total = Z(0);

    pending.push_back({state, true});

    while (!pending.empty()) {
        const RecurrenceContinuation<Z, Index> c = pending.back();
        pending.pop_back();

        if (c.state.A == c.state.B)
            continue;

        if (c.state.i == checked_count(primes)) {
            const Z leaf = c.state.B-c.state.A;
            total += c.positive ? leaf : Z(-leaf);
            continue;
        }

        const Z p = primes.term(c.state.i);

        require(p > Z(1));

        const Index next = Index(c.state.i + Index(1));

        pending.push_back({{next, c.state.A, c.state.B}, c.positive});
        pending.push_back({
            {next, floor_div(c.state.A, p), floor_div(c.state.B, p)},
            !c.positive
        });
    }

    return total;
}

template<Sequence S>
typename S::value_type structural_recurrence(
    const S& primes,
    ReducedState<typename S::value_type, typename S::index_type> state)
{
    std::vector<RecurrenceContinuation<typename S::value_type, typename S::index_type>> pending;
    return structural_recurrence(primes, state, pending);
}

template<class Z>
Z structural_recurrence(
    std::span<const Z> primes,
    ReducedState<Z> state)
{
    return structural_recurrence(SpanSequence<Z>{primes}, state);
}

// ··────────────────────────────────────────────────────────────────────··
// • structural_recurrence_consolidated
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-REIM refinement of T-TAC-20, independent and verifiable against it.
// Equivalent reduced states (same level i, same pair (A,B), T-TAC-19) have the
// same F. The recurrence is linear, so the leaves of level i can be grouped:
//   F(i0,A0,B0) = sum over level-i states (A,B) of c_i(A,B) * F(i,A,B),
//   c_{i+1}(A,B)               += c_i(A,B),
//   c_{i+1}(floor(A/p_i),floor(B/p_i)) -= c_i(A,B),
// with c_{i0}(A0,B0)=1, states with A=B dropped (F=0) and zero multiplicities
// dropped. At level r: F = sum c_r(A,B)*(B-A).
// Result equals structural_recurrence exactly; the number of live states per level
// is bounded by the number of distinct (A,B), not by 2^(levels). Multiplicities
// are exact integers of Z. Storage is supplied by a level provider.
// External levels may retain partial state on exceptions; no rollback promised.
// Difference of validation: require(p>1) is checked only on levels that still
// hold a live state; a level where every state cancelled is not inspected.
// ··────────────────────────────────────────────────────────────────────··
// Instrumental adapter. A level represents a finite signed measure.
template<class Z>
class MapConsolidationLevel {
    std::map<std::pair<Z,Z>,Z> entries;
public:
    bool empty() const { return entries.empty(); }
    void clear() { entries.clear(); }
    void add(const Z& A,const Z& B,const Z& c) {
        if (A == B || c == Z(0)) return;
        auto it = entries.try_emplace({A,B},Z(0)).first;
        it->second += c;
        if (it->second == Z(0)) entries.erase(it);
    }
    template<class Emit> void visit(Emit&& emit) const {
        for (const auto& [key,c] : entries) emit(key.first,key.second,c);
    }
};

// Semantic contract: exact accumulation, unique live keys, no zero
// coefficients, synchronous nonmutating visitation, independent storage.
template<class L,class Z>
concept ConsolidationLevel = requires(L& l,const L& cl,const Z& z) {
    { cl.empty() } -> std::convertible_to<bool>;
    l.clear();
    l.add(z,z,z);
    cl.visit([](const Z&,const Z&,const Z&){});
};

template<Sequence S,class L>
    requires ConsolidationLevel<L,typename S::value_type>
typename S::value_type structural_recurrence_consolidated(
    const S& primes,
    ReducedState<typename S::value_type,typename S::index_type> state,
    L& first,L& second)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;
    require(std::addressof(first) != std::addressof(second));
    require(first.empty() && second.empty());
    require(state.i >= Index(0) && state.i <= checked_count(primes));
    require(state.A <= state.B);
    L* current = &first;
    L* next = &second;
    if (state.A != state.B) current->add(state.A,state.B,Z(1));
    for (Index i = state.i; i < checked_count(primes) && !current->empty();
         i = Index(i+Index(1))) {
        const Z p = primes.term(i);
        require(p > Z(1));
        std::as_const(*current).visit([&](const Z& A,const Z& B,const Z& c) {
            next->add(A,B,c);
            const Z A2 = floor_div(A,p);
            const Z B2 = floor_div(B,p);
            if (A2 != B2) next->add(A2,B2,Z(-c));
        });
        current->clear();
        std::swap(current,next);
    }
    Z total = Z(0);
    std::as_const(*current).visit([&](const Z& A,const Z& B,const Z& c) {
        total += Z(c*(B-A));
    });
    current->clear();
    return total;
}

template<Sequence S>
typename S::value_type structural_recurrence_consolidated(
    const S& primes,
    ReducedState<typename S::value_type,typename S::index_type> state)
{
    MapConsolidationLevel<typename S::value_type> first,second;
    return structural_recurrence_consolidated(primes,state,first,second);
}

template<class Z>
Z structural_recurrence_consolidated(
    std::span<const Z> primes,
    ReducedState<Z> state)
{
    return structural_recurrence_consolidated(SpanSequence<Z>{primes}, state);
}

// ··────────────────────────────────────────────────────────────────────··
// • reduced_occupation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-20. H(a,b,W)=F(0,a-1,b), inclusive interval.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S, class Store>
    requires ContinuationStore<Store, RecurrenceContinuation<typename S::value_type, typename S::index_type>>
typename S::value_type reduced_occupation(
    typename S::value_type a,
    typename S::value_type b,
    const S& primes,
    Store& pending)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    require(pending.empty());

    if (b < a)
        return Z(0);

    return structural_recurrence(
        primes,
        ReducedState<Z, Index>{Index(0), Z(a-Z(1)), b},
        pending
    );
}

template<Sequence S>
typename S::value_type reduced_occupation(
    typename S::value_type a,
    typename S::value_type b,
    const S& primes)
{
    std::vector<RecurrenceContinuation<typename S::value_type, typename S::index_type>> pending;
    return reduced_occupation(a, b, primes, pending);
}

template<class Z>
Z reduced_occupation(
    Z a,
    Z b,
    std::span<const Z> primes)
{
    return reduced_occupation(a, b, SpanSequence<Z>{primes});
}

// ··────────────────────────────────────────────────────────────────────··
// • reduced_occupation_consolidated
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-20 with algebraic consolidation of equivalent states (T-TAC-19).
// H(a,b,W)=F(0,a-1,b); equal to reduced_occupation.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type reduced_occupation_consolidated(
    typename S::value_type a,
    typename S::value_type b,
    const S& primes)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    if (b < a)
        return Z(0);

    return structural_recurrence_consolidated(
        primes,
        ReducedState<Z, Index>{Index(0), Z(a-Z(1)), b}
    );
}

template<class Z>
Z reduced_occupation_consolidated(
    Z a,
    Z b,
    std::span<const Z> primes)
{
    return reduced_occupation_consolidated(a, b, SpanSequence<Z>{primes});
}

// T-TAC-12
// Ocupación exacta de la familia q en [L,U].
// ··────────────────────────────────────────────────────────────────────··
// • family_occupation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-12. a=max(q,ceil(L/q)); b=floor(U/q); count coprime to W_q in [a,b].
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type family_occupation(
    typename S::value_type q,
    typename S::value_type L,
    typename S::value_type U,
    const S& previous_primes)
{
    using Z = typename S::value_type;

    require(q > Z(1));

    if (U < L)
        return Z(0);

    Z a = ceil_div(L, q);
    Z b = floor_div(U, q);

    if (a < q)
        a = q;

    return reduced_occupation(
        a, b, previous_primes
    );
}

template<class Z>
Z family_occupation(
    Z q,
    Z L,
    Z U,
    std::span<const Z> previous_primes)
{
    return family_occupation(q, L, U, SpanSequence<Z>{previous_primes});
}


/*
 * SPARTACO — T-TAC
 * Autor: Ilver Villasmil
 * Archivo: modules/T_TAC/ttac_motor.hpp
 *
 * T-TAC-21 — Conservative Toroidal Extension.
 * T-TAC-22 — Multiscale Representational Coupling.
 *
 * Responsabilidad matemática:
 *   Identidad, extensión, partición, escala,
 *   navegación, cuantización y conservación.
 *
 * Sin HTML, JavaScript, GPU, framebuffer físico,
 * administración de memoria ni dependencias de hardware.
 */




template<class Z>
struct Interval {
    Z lower;
    Z upper;

    Z cardinality() const
    {
        require(upper >= lower);
        return upper-lower;
    }
};

template<class Z>
struct Extension {
    Z cycle;
    Z residue;
};

// T-TAC-21
// n-L = kM+r.
// ··────────────────────────────────────────────────────────────────────··
// • extend
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-21. s=n-L>=0; M>0; k=floor(s/M); r=s mod M.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Extension<Z> extend(Z L, Z M, Z n)
{
    require(M > Z(0));
    require(n >= L);

    Z s = n-L;

    return {s/M, mod(s, M)};
}

// ··────────────────────────────────────────────────────────────────────··
// • recover
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-21. n=L+kM+r, k>=0,0<=r<M.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z recover(Z L, Z M, Extension<Z> e)
{
    require(M > Z(0));
    require(e.cycle >= Z(0));
    require(e.residue >= Z(0));
    require(e.residue < M);

    return L+e.cycle*M+e.residue;
}

// ··────────────────────────────────────────────────────────────────────··
// • cycle_interval
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-21. I_k=[L+kM,L+(k+1)M).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Interval<Z> cycle_interval(Z L, Z M, Z k)
{
    require(M > Z(0));
    require(k >= Z(0));

    return {
        L+k*M,
        L+(k+Z(1))*M
    };
}

// T-TAC-21.1
// P | M => invariancia modular entre ciclos.
// ··────────────────────────────────────────────────────────────────────··
// • modular_conservation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-21.1. P divides M iff a cycle shift by M preserves residue mod P.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
bool modular_conservation(Z M, Z P)
{
    require(M > Z(0));
    require(P > Z(0));

    return mod(M, P) == Z(0);
}

// T-TAC-21.2
// T = P/gcd(M,P).
// ··────────────────────────────────────────────────────────────────────··
// • cycle_period
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-21.2. Minimum positive cycle count T=P/gcd(M,P).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z cycle_period(Z M, Z P)
{
    require(M > Z(0));
    require(P > Z(0));

    return P/gcd<Z>(M, P);
}

// T-TAC-21.3
// Redimensionamiento conservativo.
// ··────────────────────────────────────────────────────────────────────··
// • resize
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-21.3. Recover n then divide n-L by new_M; identity is unchanged.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Extension<Z> resize(
    Z L,
    Z M,
    Z new_M,
    Extension<Z> state)
{
    Z n = recover(L, M, state);

    return extend(L, new_M, n);
}

// T-TAC-21.4
// J_j = [L+floor(jK/V), L+floor((j+1)K/V)).
// ··────────────────────────────────────────────────────────────────────··
// • partition
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-21.4. J_j=[L+floor(jK/V),L+floor((j+1)K/V)); K>=0,V>0,0<=j<V. Disjoint union covers [L,L+K).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Interval<Z> partition(Z L, Z K, Z V, Z j)
{
    require(K >= Z(0));
    require(V > Z(0));
    require(j >= Z(0) && j < V);

    return {
        L+(j*K)/V,
        L+((j+Z(1))*K)/V
    };
}

// Inversa exacta de la partición.
// ··────────────────────────────────────────────────────────────────────··
// • partition_index
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-21.4. j=floor(((n-L+1)V-1)/K); K>0 and n in [L,L+K).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z partition_index(Z L, Z K, Z V, Z n)
{
    require(K > Z(0));
    require(V > Z(0));
    require(n >= L && n < L+K);

    return ((n-L+Z(1))*V-Z(1))/K;
}

// Refinamiento conservativo de cualquier región.
// ··────────────────────────────────────────────────────────────────────··
// • refine
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// Partition a half-open region into subdivisions; sum of child cardinalities equals parent cardinality.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Interval<Z> refine(
    Interval<Z> region,
    Z subdivisions,
    Z index)
{
    return partition(
        region.lower,
        region.cardinality(),
        subdivisions,
        index
    );
}

// T-TAC-21.5
// Extensión cúbica y toroidal conservativa.
template<class Z>
struct ExtendedGeometry {
    Z cycle;
    Coordinate3<Z> cube;
    Coordinate2<Z> torus;
};

// ··────────────────────────────────────────────────────────────────────··
// • extended_geometry
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-21.5. M=B³; n=L+kM+r; r=x+By+B²z=u+Bv.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
ExtendedGeometry<Z> extended_geometry(
    Z L,
    Z B,
    Z n)
{
    require(B > Z(0));

    Z M = cube(B);
    auto e = extend(L, M, n);

    auto c = coordinates(
        Z(0), B, e.residue
    );

    return {
        e.cycle,
        c,
        cube_to_torus(B, c)
    };
}

// T-TAC-21.6
// Longitud binaria exacta del índice.
// Convención matemática original: b(0)=0.
// ··────────────────────────────────────────────────────────────────────··
// • index_bits
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-21.6. b(0)=0 (index convention); b(k)=floor(log2 k)+1 for k>0.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z index_bits(Z k)
{
    require(k >= Z(0));

    Z bits = 0;

    while (k > Z(0)) {
        k /= Z(2);
        ++bits;
    }

    return bits;
}

// T-TAC-22.1
// Identidad conservada en representación lineal.
// ··────────────────────────────────────────────────────────────────────··
// • planar_address
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-22.1. n-L=jC+c; 0<=c<C.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Extension<Z> planar_address(Z L, Z C, Z n)
{
    return extend(L, C, n);
}

// T-TAC-22.2
// J = max(0,V-|delta|).
// ··────────────────────────────────────────────────────────────────────··
// • common_positions
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-22.2. Equal-length windows shifted by delta: overlap=max(0,V-|delta|).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z common_positions(Z V, Z delta)
{
    require(V >= Z(0));

    if (delta >= V) return Z(0);
    if constexpr (!std::is_unsigned_v<Z>) {
        if (delta <= -V) return Z(0);
    }
    Z d = abs<Z>(delta);

    if (d >= V)
        return Z(0);

    return V-d;
}

// ··────────────────────────────────────────────────────────────────────··
// • conserved_residues
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-22.2. V if delta congruent to 0 mod m, otherwise 0; compares aligned positions.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z conserved_residues(Z V, Z m, Z delta)
{
    require(V >= Z(0));
    require(m > Z(0));

    return mod(delta, m) == Z(0) ? V : Z(0);
}

// T-TAC-22.3
// Q | B => n ≡ L+x (mod Q).
// ··────────────────────────────────────────────────────────────────────··
// • modular_reduction
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-22.3. Q divides B implies n congruent to L+x mod Q.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z modular_reduction(Z L, Z B, Z Q, Z x)
{
    require(B > Z(0));
    require(Q > Z(0));
    require(mod(B, Q) == Z(0));
    require(x >= Z(0) && x < B);

    return mod<Z>(L+x, Q);
}

// T-TAC-22.4
// O_q = h*phi(W_q).
//
// Premisa: intervalo formado por h periodos completos,
// situado dentro del dominio activo de la familia.
// ··────────────────────────────────────────────────────────────────────··
// • periodic_occupation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-22.4. O_q=h phi(W_q) for h complete periods within active family domain.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type periodic_occupation(
    typename S::value_type h,
    const S& primes)
{
    using Z = typename S::value_type;

    require(h >= Z(0));

    return h*residual_occupation(primes);
}

template<class Z>
Z periodic_occupation(
    Z h,
    std::span<const Z> primes)
{
    return periodic_occupation(h, SpanSequence<Z>{primes});
}

// T-TAC-22.5
// Q = lcm(P_1,...,P_r).
// ··────────────────────────────────────────────────────────────────────··
// • joint_period
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-22.5. Q=lcm(P_i).
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type joint_period(const S& periods)
{
    using Z = typename S::value_type;
    using Index = typename S::index_type;

    Z Q = 1;

    for (Index i = Index(0); i < checked_count(periods); i = i + Index(1)) {
        const Z P = periods.term(i);
        require(P > Z(0));
        Q = lcm<Z>(Q, P);
    }

    return Q;
}

template<class Z>
Z joint_period(std::span<const Z> periods)
{
    return joint_period(SpanSequence<Z>{periods});
}

// ··────────────────────────────────────────────────────────────────────··
// • minimum_joint_cycle
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-22.5. T=Q/gcd(Q,M).
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
typename S::value_type minimum_joint_cycle(
    typename S::value_type M,
    const S& periods)
{
    using Z = typename S::value_type;

    require(M > Z(0));

    Z Q = joint_period(periods);

    return Q/gcd<Z>(Q, M);
}

template<class Z>
Z minimum_joint_cycle(
    Z M,
    std::span<const Z> periods)
{
    return minimum_joint_cycle(M, SpanSequence<Z>{periods});
}

// T-TAC-22.6
// Cota inferior de la máxima multiplicidad,
// para una asignación total de M elementos a P posiciones.
// ··────────────────────────────────────────────────────────────────────··
// • minimum_maximum_multiplicity
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-22.6. Total assignment of M elements to P>0 positions implies max occupancy >=ceil(M/P).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z minimum_maximum_multiplicity(Z M, Z P)
{
    require(M >= Z(0));
    require(P > Z(0));

    return ceil_div(M, P);
}

// T-TAC-22.7
// Equivalencia representacional.
//
// La igualdad se aplica al estado suficiente completo.
// No a una identidad matemática aislada.
// ··────────────────────────────────────────────────────────────────────··
// • equivalent
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-22.7. Tests state equality; reuse requires complete sufficient state and deterministic transform. Not a proof of sufficiency.
// ··────────────────────────────────────────────────────────────────────··
template<class State>
bool equivalent(const State& a, const State& b)
{
    return a == b;
}

// T-TAC-22.8
// Volumen compacto de F superficies W*H,
// con beta unidades de almacenamiento por posición.
//
// RGBA8 es el caso particular beta=4 bytes.
// ··────────────────────────────────────────────────────────────────────··
// • compact_volume
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-22.8. V=FWH beta; beta=4 bytes for RGBA8. Compact payload only, excludes metadata and padding.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z compact_volume(Z F, Z W, Z H, Z beta)
{
    require(F >= Z(0));
    require(W > Z(0));
    require(H > Z(0));
    require(beta > Z(0));

    return F*W*H*beta;
}

// ====================================================
// REFINAMIENTOS REPRESENTACIONALES
// ====================================================

// T-TAC-22.9
// Fractal arithmetic refinement.
// ··────────────────────────────────────────────────────────────────────··
// • Window3
// • zoom_axis
// • zoom
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
//
// C = [0,B)^3
// R = Rx × Ry × Rz
// R' ⊆ R ⊆ C
//
// A(x,y,z) = L + x + By + B²z
//
// A|R'(p) = A|R(p) = A(p)
//
// G >= 2
// g = min(G, |I|)
//
// I_j = [a + floor(jm/g),
//        a + floor((j+1)m/g))
//
// R = disjoint_union(R_ijk)
//
// |R| = sum |R_ijk|
//
// Absolute coordinates remain invariant.
// Arithmetic identity remains invariant.
// The observation window alone is refined.
//
// Dependencies:
// T-TAC-01
// T-TAC-21.4
// T-TAC-22.1
// T-TAC-22.6
// T-TAC-22.8
//
// ··────────────────────────────────────────────────────────────────────··

template<class Z>
using Window3 = Coordinate3<Interval<Z>>;


// ··────────────────────────────────────────────────────────────────────··
// • zoom_axis
// ··────────────────────────────────────────────────────────────────────··

template<class Z>
Interval<Z> zoom_axis(
    Interval<Z> r,
    Z G,
    Z x)
{
    const Z m = r.cardinality();

    require(G >= Z(2));
    require(m > Z(0));

    const Z g = G < m ? G : m;

    return refine(
        r,
        g,
        partition_index(
            r.lower,
            m,
            g,
            x
        )
    );
}


// ··────────────────────────────────────────────────────────────────────··
// • zoom
// ··────────────────────────────────────────────────────────────────────··

template<class Z>
Window3<Z> zoom(
    Window3<Z> r,
    Z G,
    Coordinate3<Z> p)
{
    return {
        zoom_axis(r.x, G, p.x),
        zoom_axis(r.y, G, p.y),
        zoom_axis(r.z, G, p.z)
    };
}

// Correspondencia exacta del centro de una posición
// sobre una extensión virtual.
// ··────────────────────────────────────────────────────────────────────··
// • normalized_center
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// Proposed refinement. u_i=(2i+1)/(2N), N>0,0<=i<N.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Rational<Z> normalized_center(Z i, Z N)
{
    require(N > Z(0));
    require(i >= Z(0) && i < N);

    return {
        Z(2)*i+Z(1),
        Z(2)*N
    };
}

// x_i = a + (2i+1)*length/(2N).
// ··────────────────────────────────────────────────────────────────────··
// • virtual_center
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// x_i=a+(2i+1)length/(2N); length,N>0.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Rational<Z> virtual_center(
    Z a,
    Z length,
    Z i,
    Z N)
{
    require(length > Z(0));
    require(N > Z(0));
    require(i >= Z(0) && i < N);

    return {
        Z(2)*N*a+(Z(2)*i+Z(1))*length,
        Z(2)*N
    };
}

// Direccionamiento directo normalizado.
// ··────────────────────────────────────────────────────────────────────··
// • normalized_address
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// u=(n-L)/K, K>0,n in [L,L+K).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Rational<Z> normalized_address(Z L, Z K, Z n)
{
    require(K > Z(0));
    require(n >= L && n < L+K);

    return {n-L, K};
}

// Conservación exacta de ocupación.
template<class Z>
struct Occupation {
    Z occupied;
    Z capacity;

    Rational<Z> density() const
    {
        require(capacity > Z(0));
        require(occupied >= Z(0));
        require(occupied <= capacity);

        return {occupied, capacity};
    }
};

// T-TAC-22.9. Coordinates always refer to the original cube.
template<class Z> void validate_window(Z B, const Window3<Z>& r) {
    for (const auto* i : {&r.x,&r.y,&r.z})
        require(i->lower>=0 && i->lower<i->upper && i->upper<=B);
}

template<class Z> Z window_capacity(const Window3<Z>& r) {
    return r.x.cardinality()*r.y.cardinality()*r.z.cardinality();
}

// Sum floor((a*i+b)/m), 0 <= i < n. Euclidean reduction, including b < 0.
template<class Z> Z affine_floor_sum(Z n,Z m,Z a,Z b) {
    require(n>=0 && m>0 && a>=0);
    Z total=0;
    while(n>0) {
        total+=(n*(n-1)/2)*(a/m)+n*floor_div(b,m);
        a%=m;
        b=mod(b,m);
        Z next=a*n+b;
        if(next<m) break;
        n=next/m;
        b=next%m;
        std::swap(a,m);
    }
    return total;
}

// Each row starts at s and contains [s,s+width). Sum over rows
// without enumerating each integer. Outer planes repeat modulo p.
template<class Z>
Occupation<Z> window_multiples(Z L,Z B,Z k,const Window3<Z>& r,Z p) {
    validate_window(B,r);
    require(p>0 && k>=0);
    const Z start=address<Z>(Z(L+k*cube(B)),B,{r.x.lower,r.y.lower,r.z.lower});
    const Z width=r.x.cardinality(), capacity=window_capacity(r);
    if (width%p==0) return {Z(capacity/p),capacity};
    Z rows=r.y.cardinality(), planes=r.z.cardinality(), a=B, b=B*B;
    Z period=p/gcd<Z>(b,p), alt=p/gcd<Z>(a,p);
    if(std::min(rows,alt)<std::min(planes,period)) {
        std::swap(rows,planes);
        std::swap(a,b);
        period=alt;
    }
    const Z cycles=planes/period, extra=planes%period;
    Z occupied=0;
    for(Z i=0;i<std::min(planes,period);++i) {
        Z base=start+b*i-1;
        Z count=affine_floor_sum<Z>(rows,p,a,Z(base+width))
               -affine_floor_sum<Z>(rows,p,a,base);
        occupied+=count*(cycles+(i<extra?1:0));
    }
    return {occupied,capacity};
}

// Premisa: las regiones son disjuntas.
// ··────────────────────────────────────────────────────────────────────··
// • consolidate
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// O=sum O_i; K=sum K_i; 0<=O_i<=K_i. Regions must be disjoint; density O/K only for K>0.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S>
auto consolidate(const S& regions)
{
    using O = typename S::value_type;
    using Index = typename S::index_type;
    using Z = std::remove_cvref_t<decltype(std::declval<const O&>().occupied)>;

    Occupation<Z> result{Z(0), Z(0)};

    for (Index i = Index(0); i < checked_count(regions); i = Index(i + Index(1))) {
        const O r = regions.term(i);

        require(r.capacity >= Z(0));
        require(r.occupied >= Z(0));
        require(r.occupied <= r.capacity);

        result.occupied += r.occupied;
        result.capacity += r.capacity;
    }

    return result;
}

template<class Z>
Occupation<Z> consolidate(
    std::span<const Occupation<Z>> regions)
{
    return consolidate(SpanSequence<Occupation<Z>>{regions});
}

// Cuantización exacta con redondeo al más próximo.
// Empates hacia el nivel superior.
//
// C = 2^b-1.
// c = floor((2CO+K)/(2K)).
// ··────────────────────────────────────────────────────────────────────··
// • quantize
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// C=2^b-1; c=floor((2CO+K)/(2K)); b>0,K>0,0<=O<=K. Nearest, ties upward; |c/C-O/K|<=1/(2C).
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z quantize(Z O, Z K, Z b)
{
    require(K > Z(0));
    require(O >= Z(0) && O <= K);
    require(b > Z(0));

    Z C = power(Z(2), b)-Z(1);

    return (Z(2)*C*O+K)/(Z(2)*K);
}

// Conservación diferencial bidimensional.
//
// Premisas:
// desplazamiento entero, escala constante,
// contenido invariante y correspondencia trasladable.
template<class Z>
struct DifferentialRegion {
    Z conserved;
    Z entering;
    Z leaving;
};

// ··────────────────────────────────────────────────────────────────────··
// • differential_region
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// C=max(0,W-|dx|)max(0,H-|dy|); entering=leaving=WH-C. Integer translation, fixed scale, invariant content.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
DifferentialRegion<Z> differential_region(
    Z W, Z H,
    Z dx, Z dy)
{
    require(W > Z(0));
    require(H > Z(0));

    Z conserved =
        common_positions(W, dx) *
        common_positions(H, dy);

    Z total = W*H;

    return {
        conserved,
        total-conserved,
        total-conserved
    };
}

// Diferencia entre dos estados discretos.
// No determina cómo deben transferirse.
// ··────────────────────────────────────────────────────────────────────··
// • changed_positions
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// Delta={i: before_i != after_i}; returns |Delta|. Equal-length states; no transfer policy.
// ··────────────────────────────────────────────────────────────────────··
template<class Z, Sequence S1, Sequence S2>
    requires std::same_as<typename S1::index_type, typename S2::index_type>
Z changed_positions(const S1& before, const S2& after)
{
    using Index = typename S1::index_type;

    require(checked_count(before) == checked_count(after));

    Z count = 0;

    for (Index i = Index(0); i < checked_count(before); i = Index(i + Index(1))) {
        if (!(before.term(i) == after.term(i)))
            ++count;
    }

    return count;
}

template<class Z, class State>
Z changed_positions(
    std::span<const State> before,
    std::span<const State> after)
{
    return changed_positions<Z>(
        SpanSequence<State>{before}, SpanSequence<State>{after});
}

// Tiempo de navegación lineal uniforme.
//
// T = D*W*z/(v*K).
// Todas las magnitudes deben utilizar unidades coherentes.
// ··────────────────────────────────────────────────────────────────────··
// • navigation_time
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T=DWz/(vK), uniform linear motion, coherent units; D>=0, W,z,v,K>0.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Rational<Z> navigation_time(
    Z D, Z W, Z z, Z v, Z K)
{
    require(D >= Z(0));
    require(W > Z(0));
    require(z > Z(0));
    require(v > Z(0));
    require(K > Z(0));

    return {D*W*z, v*K};
}

// Volumen lógico de información por imagen.
// ··────────────────────────────────────────────────────────────────────··
// • information_volume
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// S=WHb bits, compact logical image, no protocol overhead.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z information_volume(Z W, Z H, Z bits)
{
    return compact_volume(Z(1), W, H, bits);
}

// Flujo bruto ideal.
// B = W*H*b*f.
// ··────────────────────────────────────────────────────────────────────··
// • information_flow
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// B=WHbf bits/s if f is images/s; exact rational raw flow.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Rational<Z> information_flow(
    Z W,
    Z H,
    Z bits,
    Rational<Z> frequency)
{
    require(frequency.numerator() >= Z(0));

    return {
        information_volume(W,H,bits) *
        frequency.numerator(),
        frequency.denominator()
    };
}

// Cota matemática inferior de transferencia.
//
// T >= S/B.
// No mide ni administra un canal físico.
// ··────────────────────────────────────────────────────────────────────··
// • transfer_lower_bound
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T>=S/B for positive effective rate B; returns S/B, excludes additional latency.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Rational<Z> transfer_lower_bound(
    Z information,
    Rational<Z> bandwidth)
{
    require(information >= Z(0));
    require(bandwidth.numerator() > Z(0));

    return {
        information*bandwidth.denominator(),
        bandwidth.numerator()
    };
}

// Latencia matemática entre dos acontecimientos.
// ··────────────────────────────────────────────────────────────────────··
// • manifestation_latency
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T=t_visible-t_available>=0, timestamps in same units and clock domain.
// ··────────────────────────────────────────────────────────────────────··
template<class Z>
Z manifestation_latency(Z available, Z visible)
{
    require(visible >= available);

    return visible-available;
}



// T-TAC-11: ocupación por período mínimo q W_q y densidad.
// Premisa: q primo y base certificada completa de primos menores que q.
// ··────────────────────────────────────────────────────────────────────··
// • family_density
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-11. rho_q=phi(W_q)/(qW_q), active full-period density.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S> Rational<typename S::value_type> family_density(typename S::value_type q, const S& primes) {
    return {residual_occupation(primes), factorial_period(q, primes)};
}
template<class Z> Rational<Z> family_density(Z q, std::span<const Z> primes) {
    return family_density(q, SpanSequence<Z>{primes});
}
// ··────────────────────────────────────────────────────────────────────··
// • family_period_conserved
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-11. n,m>=q²; n-m divisible by qW_q implies equal family membership.
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S> bool family_period_conserved(typename S::value_type n, typename S::value_type m, typename S::value_type q, const S& primes) {
    using Z = typename S::value_type;
    require(q > Z(1)); require(n >= q*q && m >= q*q);
    require(mod<Z>(n-m, factorial_period(q,primes)) == Z(0));
    return family_member(n,q,primes) == family_member(m,q,primes);
}
template<class Z> bool family_period_conserved(Z n, Z m, Z q, std::span<const Z> primes) {
    return family_period_conserved(n, m, q, SpanSequence<Z>{primes});
}
// T-TAC-14: actualización exacta R_{j+1}=R_j(p-1)/p.
// ··────────────────────────────────────────────────────────────────────··
// • residual_update
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-14. rho_new=rho*(p-1)/p; prime p must be new for primorial interpretation.
// ··────────────────────────────────────────────────────────────────────··
template<class Z> Rational<Z> residual_update(Rational<Z> r, Z p) {
    require(p > Z(1)); require(r.numerator() >= Z(0) && r.numerator() <= r.denominator());
    return {r.numerator()*(p-Z(1)), r.denominator()*p};
}
// T-TAC-15: ocupación de la intersección modular.
// ··────────────────────────────────────────────────────────────────────··
// • intersection_occupation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-15. Count multiples of lcm(m_i) in inclusive [L,U].
// ··────────────────────────────────────────────────────────────────────··
template<Sequence S> typename S::value_type intersection_occupation(typename S::value_type L,typename S::value_type U,const S& moduli) {
    return multiples(intersection_modulus(moduli),L,U);
}
template<class Z> Z intersection_occupation(Z L,Z U,std::span<const Z> moduli) {
    return intersection_occupation(L, U, SpanSequence<Z>{moduli});
}
// T-TAC-16: para p primo, la fila tiene una clase, todas o ninguna.
enum class SectionKind { none, all, residue };
// ··────────────────────────────────────────────────────────────────────··
// • section_solution
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-16. Prime p required. If alpha=0 mod p: all or none according to A+beta*j; otherwise unique residue class.
// ··────────────────────────────────────────────────────────────────────··
template<class Z> struct SectionSolution { SectionKind kind; std::optional<Z> residue; };
template<class Z> SectionSolution<Z> section_solution(Z A,Z alpha,Z beta,Z j,Z p) {
    require(p > Z(1));
    if (mod(alpha,p)==Z(0)) return {mod<Z>(A+beta*j,p)==Z(0)?SectionKind::all:SectionKind::none,std::nullopt};
    auto r=section_residue(A,alpha,beta,j,p); require(r.has_value());
    return {SectionKind::residue,r};
}
// T-TAC-17: 0 <= C_dm <= C_d, m>=1.
// ··────────────────────────────────────────────────────────────────────··
// • hereditary_bound
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-17. d,m>0; 0<=C(dm)<=C(d).
// ··────────────────────────────────────────────────────────────────────··
template<class Z> bool hereditary_bound(Z a,Z b,Z d,Z m) {
    require(d>Z(0) && m>Z(0));
    Z child=divisor_occupation(a,b,Z(d*m));
    return child>=Z(0) && child<=divisor_occupation(a,b,d);
}
// T-TAC-23: identidad reversible en ciclos finitos.
// ··────────────────────────────────────────────────────────────────────··
// • recover_cube
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-23. n=L+kB³+x+By+B²z.
// ··────────────────────────────────────────────────────────────────────··
template<class Z> Z recover_cube(Z L,Z B,Z k,Coordinate3<Z> c) {
    require(B>Z(0) && k>=Z(0));
    return address(Z(L+k*cube(B)),B,c);
}
// ··────────────────────────────────────────────────────────────────────··
// • recover_torus
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-23. n=L+kB³+u+Bv.
// ··────────────────────────────────────────────────────────────────────··
template<class Z> Z recover_torus(Z L,Z B,Z k,Coordinate2<Z> c) {
    return recover_cube(L,B,k,torus_to_cube(B,c));
}
// ··────────────────────────────────────────────────────────────────────··
// • identity_conserved
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-23. Checks both inverse maps recover n for supplied input.
// ··────────────────────────────────────────────────────────────────────··
template<class Z> bool identity_conserved(Z L,Z B,Z n) {
    auto e=extended_geometry(L,B,n);
    return recover_cube(L,B,e.cycle,e.cube)==n && recover_torus(L,B,e.cycle,e.torus)==n;
}
// T-TAC-24: Psi_ij = Phi_j o Phi_i^{-1}.
// Premisa: biyecciones sobre el mismo dominio de identidad.
// ··────────────────────────────────────────────────────────────────────··
// • relational_transport
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-24. Psi_ij=Phi_j composed with Phi_i inverse; maps must be bijections on common identity domain.
// ··────────────────────────────────────────────────────────────────────··
template<class R,class Inverse,class Forward>
auto relational_transport(const R& r,Inverse inverse,Forward forward) {
    return std::invoke(forward,std::invoke(inverse,r));
}
// ··────────────────────────────────────────────────────────────────────··
// • transport_relation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// T-TAC-24. Apply Psi_ij componentwise to an N-ary tuple; preserves transported relation under bijective premises.
// ··────────────────────────────────────────────────────────────────────··
// Dynamic arity: emit(Psi(t_i)) is called once per component, in order; the
// number of components is returned. Neither N nor a container is required.
template<Sequence S, class Inverse, class Forward, class Emit>
typename S::index_type transport_relation(
    const S& tuple,
    Inverse inverse,
    Forward forward,
    Emit&& emit)
{
    using Index = typename S::index_type;

    Index i = Index(0);

    for (; i < checked_count(tuple); i = Index(i + Index(1)))
        emit(relational_transport(tuple.term(i), inverse, forward));

    return i;
}

// Fixed arity constructs the array directly; no default construction required.
// This adapter intentionally does not delegate to the emitting overload.
template<class R,std::size_t N,class Inverse,class Forward>
auto transport_relation(const std::array<R,N>& tuple,Inverse inverse,Forward forward) {
    using T=decltype(relational_transport(std::declval<const R&>(),inverse,forward));
    return [&]<std::size_t... I>(std::index_sequence<I...>){return std::array<T,N>{relational_transport(tuple[I],inverse,forward)...};}(std::make_index_sequence<N>{});
}
// ··────────────────────────────────────────────────────────────────────··
// • representational_equivalence
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// Proposed refinement. X~Y iff R(X)=R(Y), for deterministic R. Does not imply X=Y.
// ··────────────────────────────────────────────────────────────────────··
template<class State,class Transform> bool representational_equivalence(const State& a,const State& b,Transform transform) {
    return std::invoke(transform,a)==std::invoke(transform,b);
}
// ··────────────────────────────────────────────────────────────────────··
// • encoding_conservation
// ··────────────────────────────────────────────────────────────────────··
//
// MATHEMATICAL FOUNDATION / CONTRACT
// Proposed refinement. Tests Decode(Encode(G))=G for supplied state; not universal proof.
// ··────────────────────────────────────────────────────────────────────··
template<class State,class Encoder,class Decoder> bool encoding_conservation(const State& state,Encoder encode,Decoder decode) {
    return std::invoke(decode,std::invoke(encode,state))==state;
}
// Exact regional incidence. Base primes are provided by AUDITOR.
// Inclusion-exclusion operates on the original window, never its bounding interval.
template<class Z>
Z window_residual(Z L,Z B,Z k,const Window3<Z>& r,Z divisor,
                  std::span<const Z> primes) {
    auto sum=[&](auto&& self,Z d,std::size_t first)->Z {
        Z count=window_multiples<Z>(L,B,k,r,d).occupied;
        if(count==0) return 0;
        for(auto i=first;i<primes.size();++i)
            count-=self(self,Z(d*primes[i]),i+1);
        return count;
    };
    return sum(sum,divisor,0);
}

template<class Z, class IsPrime>
Occupation<Z> window_incidence(Z L,Z B,Z k,const Window3<Z>& r,
    const std::string& mode,Z p,std::span<const Z> previous,IsPrime prime) {
    validate_window(B,r);
    if(mode=="mult") return window_multiples<Z>(L,B,k,r,p);
    const Z volume=window_capacity(r);
    if(mode=="co")return {window_residual<Z>(L,B,k,r,1,previous),volume};
    require(mode=="fam" || mode=="pr");
    const Z origin=L+k*cube(B);
    if(mode=="fam" && origin>=1){
        // Among positive multiples of p with no smaller prime divisor,
        // only p itself is below p².
        Z total=window_residual<Z>(L,B,k,r,p,previous);
        if(p>=origin && p<origin+cube(B)){
            auto c=extended_geometry<Z>(L,B,p).cube;
            auto inside=[](const auto& a,const Z& v){return a.lower<=v && v<a.upper;};
            if(inside(r.x,c.x)&&inside(r.y,c.y)&&inside(r.z,c.z))--total;
        }
        return {total,volume};
    }
    Z total=0;
    for(Z z=r.z.lower;z<r.z.upper;++z)
        for(Z y=r.y.lower;y<r.y.upper;++y){
            Z n=address<Z>(origin,B,{r.x.lower,y,z});
            const Z end=n+r.x.cardinality();
            if(mode=="fam"){
                if(end>p*p)total+=family_occupation<Z>(p,std::max(n,Z(p*p)),Z(end-1),previous);
            } else {
                for(n=std::max(n,Z(2));n<end;++n) if(prime(n))++total;
            }
        }
    return {total,volume};
}
} // namespace spartaco::t_tac::ttac_motor
