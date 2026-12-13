#pragma once
#include "ttac_gmp.hpp"
#include <cstdint>
namespace spartaco::t_tac::exploration {
using Z=execution::Integer;
namespace m=ttac_motor;
using Box=std::array<m::Interval<Z>,3>;
// Exact reference provider: trial division, no probable-prime acceptance.
inline bool prime(const Z& n) {
    if(n<2) return false;
    if(n==2) return true;
    if(n%2==0) return false;
    for(Z d=3; d<=n/d; d+=2) if(n%d==0) return false;
    return true;
}
class PrimeBase {
    std::vector<Z> p_;
    explicit PrimeBase(std::vector<Z> p):p_(std::move(p)){}
public:
    using value_type=Z; using index_type=std::size_t;
    static PrimeBase below(const Z& q) {
        m::require(q>=2); std::vector<Z> p;
        for(Z n=2;n<q;++n) if(prime(n)) p.push_back(n);
        return PrimeBase(std::move(p));
    }
    static PrimeBase first(std::size_t k) {
        std::vector<Z> p; for(Z n=2;p.size()<k;++n) if(prime(n)) p.push_back(n);
        return PrimeBase(std::move(p));
    }
    std::size_t count() const {return p_.size();}
    const Z& term(std::size_t i) const {return p_.at(i);}
};
class Classifier {
    const Z q_, square_, previous_, primorial_;
    static Z previous(const Z& q) {m::require(prime(q)); return m::primorial(PrimeBase::below(q));}
public:
    Classifier(Z q,const PrimeBase& base):q_(q),square_(q*q),previous_(previous(q)),primorial_(m::primorial(base)){}
    // Original scanJob flag layout. Unknown is not composite.
    std::uint8_t flags(const Z& n,bool determine_prime=true) const {
        m::require(n>=0);
        unsigned f=n<2?64:!determine_prime?32:prime(n)?1:2;
        if(n%q_==0){f|=4;if(n>=square_ && m::gcd<Z>(Z(n/q_),previous_)==1) f|=8;}
        if(m::gcd<Z>(n,primorial_)==1) f|=16;
        return static_cast<std::uint8_t>(f);
    }
};
struct Counts { Z volume=0, primes=0, composites=0, multiples=0, family=0, coprime=0, unknown=0, low=0; };
inline void validate_box(const Z& L,const Z& B,const Box& box){
    m::require(L>=0 && B>0); for(const auto& a:box) m::require(a.lower>=0 && a.lower<=a.upper && a.upper<=B);
}
template<class Emit> void visit_box(const Z& L,const Z& B,const Box& box,const Classifier& c,bool classify,Emit emit){
    validate_box(L,B,box);
    for(Z z=box[2].lower;z<box[2].upper;++z) for(Z y=box[1].lower;y<box[1].upper;++y)
        for(Z x=box[0].lower;x<box[0].upper;++x){Z n=m::address<Z>(L,B,{x,y,z});emit(n,c.flags(n,classify));}
}
inline Counts scan(const Z& L,const Z& B,const Box& box,const Classifier& c,bool classify=true){
    Counts r; visit_box(L,B,box,c,classify,[&](const Z&,unsigned f){++r.volume;r.primes+=bool(f&1);r.composites+=bool(f&2);r.multiples+=bool(f&4);r.family+=bool(f&8);r.coprime+=bool(f&16);r.unknown+=bool(f&32);r.low+=bool(f&64);});return r;
}
inline Box cell(const Z& B,const Z& G,const m::Coordinate3<Z>& i){
    m::require(B>0 && G>0 && G<=B);return {m::partition<Z>(0,B,G,i.x),m::partition<Z>(0,B,G,i.y),m::partition<Z>(0,B,G,i.z)};
}
inline Z box_multiples(const Z& L,const Z& B,const Box& box,const Z& p){
    validate_box(L,B,box);m::require(p>1);Z r=0;
    if(box[0].lower==box[0].upper)return r;
    for(Z z=box[2].lower;z<box[2].upper;++z)for(Z y=box[1].lower;y<box[1].upper;++y){Z a=m::address<Z>(L,B,{box[0].lower,y,z});r+=m::multiples<Z>(p,a,Z(a+box[0].cardinality()-1));}
    return r;
}
// T-RACI: recompute only disjoint outgoing/incoming intervals; no untrusted cached count.
inline Z reuse_family(const Z& q,const PrimeBase& base,m::Interval<Z> old,m::Interval<Z> next){
    m::require(prime(q)); auto expected=PrimeBase::below(q);m::require(base.count()==expected.count());for(std::size_t i=0;i<base.count();++i)m::require(base.term(i)==expected.term(i));
    old.cardinality();next.cardinality();auto count=[&](Z a,Z b)->Z{return a>=b?Z(0):m::family_occupation(q,a,Z(b-1),base);};
    Z a=std::max(old.lower,next.lower),b=std::min(old.upper,next.upper);
    if(a>=b)return count(next.lower,next.upper);
    return count(old.lower,old.upper)-count(old.lower,a)-count(b,old.upper)+count(next.lower,a)+count(b,next.upper);
}
}
