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
