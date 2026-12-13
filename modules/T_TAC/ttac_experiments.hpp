#pragma once
#include "ttac_representation.hpp"
#include <chrono>
namespace spartaco::t_tac::experiments {
using exploration::Z;using exploration::PrimeBase;namespace m=ttac_motor;
inline Z end(const Z& L,const Z& B){m::require(L>=0&&B>0);return L+m::cube(B)-1;}
// E-01: one row; caller controls sweep and storage.
struct OrientationRow{Z B; m::ModularOrientation<Z> orientation; Z incidences;};
inline OrientationRow e01(Z L,Z B,Z p){return {B,m::orientation(L,B,p),m::multiples(p,L,end(L,B))};}
// E-02: one prime row.
struct Incidence{Z multiples,family,period;};
inline Incidence e02(Z L,Z B,Z q){m::require(exploration::prime(q));auto b=PrimeBase::below(q);Z U=end(L,B);return {m::multiples(q,L,U),m::family_occupation(q,L,U,b),m::factorial_period(q,b)};}
// E-03: one nonempty subset, no presentation cap.
inline Z e03(Z L,Z B,std::span<const Z> p){m::require(!p.empty());for(auto& q:p)m::require(q>1);return m::multiples(m::intersection_modulus(p),L,end(L,B));}
// E-04: six face counts and unique frontier.
struct Faces{std::array<Z,6> counts;Z sum,unique,duplicates;};
inline Faces e04(Z L,Z B,Z p){end(L,B);Faces r{};for(int a=0;a<3;++a)for(int s=0;s<2;++s){exploration::Box b{{{0,B},{0,B},{0,B}}};Z v=s?Z(B-1):Z(0);b[a]={v,Z(v+1)};r.counts[2*a+s]=exploration::box_multiples(L,B,b,p);r.sum+=r.counts[2*a+s];}Z inside=0;if(B>2){Z h=B-1;inside=exploration::box_multiples(L,B,{{{1,h},{1,h},{1,h}}},p);}r.unique=m::multiples(p,L,end(L,B))-inside;r.duplicates=r.sum-r.unique;return r;}
// E-05: affine section count by congruence, including noninvertible coefficient.
inline Z affine(Z A,Z a,Z b,Z B,Z p){m::require(B>0&&p>1);Z d=m::gcd(b,p),modulus=p/d,total=0;auto inv=modulus==1?std::optional<Z>(Z(0)):m::modular_inverse(Z(b/d),modulus);m::require(inv.has_value());for(Z i=0;i<B;++i){Z s=A+a*i;if(s%d!=0)continue;Z j=m::mod<Z>(Z(-s/d*(*inv)),modulus);if(j<B)total+=1+(B-1-j)/modulus;}return total;}
inline std::array<Z,6> e05(Z L,Z B,Z p,Z k){end(L,B);m::require(k>=0&&k<B);Z b=B*B;return {affine(L+b*k,1,B,B,p),affine(L+B*k,1,b,B,p),affine(L+k,B,b,B,p),affine(L,1+B,b,B,p),affine(L,1+b,B,B,p),affine(L,B+b,1,B,p)};}
struct Symmetry{Z sum,primes,both,other;};
inline Symmetry e06(Z L,Z B){Z U=end(L,B);Symmetry r{L+U,0,0,0};for(Z n=L;n<=U;++n)if(exploration::prime(n)){++r.primes;if(exploration::prime(m::central_symmetry(L,B,n)))++r.both;else ++r.other;}return r;}
struct Layer{Z cardinality,multiples,primes;};
inline Layer e07(Z L,Z B,Z p,Z k){Z U=end(L,B);m::require(B%2==1&&p>1&&k>=0&&k<=B/2);Layer r{m::concentric_layer(k),0,0};for(Z n=L;n<=U;++n)if(m::layer_of(B,m::coordinates(L,B,n))==k){r.multiples+=n%p==0;r.primes+=exploration::prime(n);}return r;}
inline m::OrbitalClosure<Z> e08(Z C,Z H,Z q){m::require(C>0&&H>0);return m::orbital_closure(Z(C*H),q);}
inline Z orbit_position(Z C,Z H,Z q,Z i){auto o=e08(C,H,q);m::require(i>=0&&i<o.orbit_length);return m::mod<Z>(Z(i*q),Z(C*H));}
struct PrimorialLevel{Z period,phi,excluded; m::Rational<Z> density;bool projection;};
inline PrimorialLevel e09(std::size_t j,Z n){m::require(j>0);auto b=PrimeBase::first(j);Z P=m::primorial(b),phi=m::residual_occupation(b),prev=P/b.term(j-1);return {P,phi,P-phi,m::residual_density(b),m::primorial_projection(n,prev,P)==m::mod(n,prev)};}
inline Z e10(Z p,Z k){return m::recursive_growth(p,k);}
struct Comparison{Z analytic,direct,cumulative,windows;bool agrees()const{return analytic==direct&&direct==cumulative;}};
inline Comparison e11(Z q,Z L,Z U,Z window){m::require(L>=0&&L<=U&&window>0&&exploration::prime(q));auto b=PrimeBase::below(q);exploration::Classifier c(q,b);Comparison r{m::family_occupation(q,L,U,b),0,0,0};for(Z n=L;n<=U;++n)r.direct+=bool(c.flags(n,false)&8);for(Z a=L;a<=U;){Z stop=std::min(Z(a+window),Z(U+1)),v=0;for(Z n=a;n<stop;++n)v+=bool(c.flags(n,false)&8);r.cumulative+=v;++r.windows;a=stop;}return r;}
struct Measurement{Z mobius,reim,direct,positions,incremental,recalculated;double mobius_ms,reim_ms,direct_ms;};
inline Measurement e12(Z L,Z B,Z q){m::require(L>=2&&exploration::prime(q));Z U=end(L,B),a=std::max(q,m::ceil_div(L,q)),b=m::floor_div(U,q);auto base=PrimeBase::below(q);using Clock=std::chrono::steady_clock;auto t=Clock::now();Z v=a>b?Z(0):m::mobius_occupation(a,b,base);auto t1=Clock::now();Z w=a>b?Z(0):m::reduced_occupation_consolidated(a,b,base);auto t2=Clock::now();Z d=0;exploration::Classifier c(q,base);for(Z n=L;n<=U;++n)d+=bool(c.flags(n,false)&8);auto t3=Clock::now();Z shift=std::max(Z(1),Z((U-L+1)/100));Z inc=exploration::reuse_family(q,base,{L,Z(U+1)},{Z(L+shift),Z(U+1+shift)});Z full=m::family_occupation(q,Z(L+shift),Z(U+shift),base);auto ms=[](auto x,auto y){return std::chrono::duration<double,std::milli>(y-x).count();};return {v,w,d,U-L+1,inc,full,ms(t,t1),ms(t1,t2),ms(t2,t3)};}
}
