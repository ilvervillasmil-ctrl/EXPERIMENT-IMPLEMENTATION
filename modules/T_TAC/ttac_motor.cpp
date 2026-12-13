// UIS–TANA–OMEGA / SPARTACO — T-TAC
// Mathematical authority: Ilver Villasmil.
// Concrete GMP execution adapter; C++23. No resource admission policy.
#include "ttac_gmp.hpp"
namespace spartaco::t_tac::execution {
// T-TAC-05: B_k=p^(3^k). Materialization is requested by caller.
Integer growth(const Integer& p, const Integer& k) {
    return math::recursive_growth(p,k);
}
// T-TAC-19/20: H(a,b,W)=F(0,a-1,b), consolidated exactly.
Integer occupation(const Integer& a, const Integer& b, PrimeView primes) {
    return math::reduced_occupation_consolidated(a,b,primes);
}
// T-TAC-12: active family occupancy. Preserve original motor authority.
Integer family(const Integer& q, const Integer& a, const Integer& b, PrimeView primes) {
    return math::family_occupation(q,a,b,primes);
}
// T-TAC-21/23: n=L+kB^3+x+By+B^2z.
math::ExtendedGeometry<Integer> geometry(const Integer& L,const Integer& B,const Integer& n) {
    return math::extended_geometry(L,B,n);
}
Integer address(const Integer& L,const Integer& B,const math::Coordinate3<Integer>& c) {
    return math::address(L,B,c);
}
// T-TAC-14: phi(W)/W, normalized exact rational.
math::Rational<Integer> density(PrimeView primes) {
    return math::residual_density(primes);
}
// Euclidean division: a=bq+r, 0<=r<b.
Integer floor_quotient(const Integer& a,const Integer& b) {
    return math::floor_div(a,b);
}
Integer residue(const Integer& a,const Integer& b) {
    return math::mod(a,b);
}
}
