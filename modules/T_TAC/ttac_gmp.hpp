#pragma once
#include <gmpxx.h>
#include "ttac_motor.hpp"
namespace spartaco::t_tac::execution {
using Integer = mpz_class;
namespace math = ttac_motor;
using PrimeView = std::span<const Integer>;
// All prime bases must be certified by the caller; no primality policy here.
Integer growth(const Integer& p, const Integer& k);
Integer occupation(const Integer& a, const Integer& b, PrimeView primes);
Integer family(const Integer& q, const Integer& a, const Integer& b, PrimeView primes);
math::ExtendedGeometry<Integer> geometry(const Integer& L, const Integer& B, const Integer& n);
Integer address(const Integer& L, const Integer& B, const math::Coordinate3<Integer>& c);
math::Rational<Integer> density(PrimeView primes);
Integer floor_quotient(const Integer& a, const Integer& b);
Integer residue(const Integer& a, const Integer& b);
// T-TAC-01 / 09 / 21.4 / 22.9 / 23
using Coordinate3 = math::Coordinate3<Integer>;
using Coordinate2 = math::Coordinate2<Integer>;
using Interval = math::Interval<Integer>;
using Window3 = math::Window3<Integer>;
Coordinate3 coordinates(const Integer& L, const Integer& B, const Integer& n);
Coordinate2 cube_to_torus(const Integer& B, const Coordinate3& c);
Coordinate3 torus_to_cube(const Integer& B, const Coordinate2& c);
Interval partition(const Integer& L, const Integer& K, const Integer& V, const Integer& j);
Integer partition_index(const Integer& L, const Integer& K, const Integer& V, const Integer& n);
Interval refine(const Interval& r, const Integer& subdivisions, const Integer& index);
Interval zoom_axis(const Interval& r, const Integer& G, const Integer& x);
Window3 zoom(const Window3& r, const Integer& G, const Coordinate3& point);
Integer recover_cube(const Integer& L, const Integer& B, const Integer& k, const Coordinate3& c);
Integer recover_torus(const Integer& L, const Integer& B, const Integer& k, const Coordinate2& c);
bool identity_conserved(const Integer& L, const Integer& B, const Integer& n);
// Noncontiguous and generative providers retain their native index domain.
template<math::Sequence S> requires std::same_as<typename S::value_type, Integer>
Integer occupation(const Integer& a, const Integer& b, const S& primes) {
    return math::reduced_occupation_consolidated(a,b,primes);
}
template<math::Sequence S> requires std::same_as<typename S::value_type, Integer>
Integer family(const Integer& q, const Integer& a, const Integer& b, const S& primes) {
    return math::family_occupation(q,a,b,primes);
}
template<math::Sequence S> requires std::same_as<typename S::value_type, Integer>
math::Rational<Integer> density(const S& primes) {
    return math::residual_density(primes);
}
}
