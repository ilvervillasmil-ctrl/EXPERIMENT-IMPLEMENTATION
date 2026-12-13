#pragma once
#include "ttac_exploration.hpp"
#include <cmath>
#include <numbers>
namespace spartaco::t_tac::representation {
using exploration::Z; namespace m=ttac_motor; using Q=m::Rational<Z>;
inline Q fraction(const Z& t,const Z& B){m::require(B>0&&t>=0&&t<B);return Q(2*t+1,2*B);}
inline Q normalized(const Z& t,const Z& B){m::require(B>0&&t>=0&&t<B);return Q(2*t+1-B,B);}
inline Q region_fraction(const m::Interval<Z>& a,const Z& B){m::require(B>0&&a.lower>=0&&a.lower<a.upper&&a.upper<=B);return Q(a.lower+a.upper,2*B);}
inline double approximate(const Q& q){mpq_class r(q.numerator(),q.denominator());double v=r.get_d();m::require(std::isfinite(v));return v;}
inline std::array<Q,4> prime_weights(const exploration::Counts& c,const Z& certified,const Z& scale){
    m::require(c.volume>0&&scale>0&&certified>=0&&certified<=c.primes&&c.primes>=0&&c.composites>=0&&c.unknown>=0&&c.low>=0&&c.primes+c.composites+c.unknown+c.low==c.volume);
    return {Q(scale*(c.primes-certified),c.volume),Q(scale*c.composites,c.volume),Q(scale*(c.low+c.unknown),c.volume),Q(scale*certified,c.volume)};
}
inline std::array<Q,2> metric_weights(const Z& count,const Z& volume,const Z& scale){m::require(volume>0&&count>=0&&count<=volume&&scale>0);return {Q(scale*count,volume),Q(scale*(volume-count),volume)};}
using Point=std::array<double,3>;using Matrix=std::array<double,9>;
inline void finite(double x){m::require(std::isfinite(x));}
// Approximate continuous geometry, not arithmetic identity. Binary64 matches original UI policy.
inline Point torus(const Q& u,const Q& v,double spin=0){m::require(u.numerator()>=0&&u.numerator()<u.denominator()&&v.numerator()>=0&&v.numerator()<v.denominator());finite(spin);double t=2*std::numbers::pi*approximate(u)+spin,p=2*std::numbers::pi*approximate(v),w=2.1+.55*std::cos(p);return {w*std::cos(t),.55*std::sin(p),w*std::sin(t)};}
inline Point torus_cell(const exploration::Box& b,const Z& B){auto u=region_fraction(b[0],B);region_fraction(b[1],B);region_fraction(b[2],B);return torus(u,Q(b[1].lower+b[1].upper+B*(b[2].lower+b[2].upper-1),2*B*B));}
inline Matrix rotation(double x,double y,double z){finite(x);finite(y);finite(z);double d=std::numbers::pi/180;double a=x*d,b=y*d,c=z*d,ca=cos(a),sa=sin(a),cb=cos(b),sb=sin(b),cc=cos(c),sc=sin(c);return {cc*cb-sc*sa*sb,-sc*ca,cc*sb+sc*sa*cb,sc*cb+cc*sa*sb,cc*ca,sc*sb-cc*sa*cb,-ca*sb,sa,ca*cb};}
struct Projection{double x,y,depth,factor,side;};
inline std::optional<Projection> project(const Matrix& mtx,const Point& p,double W,double H,double zoom,double panx,double pany,double size){
    for(double v:mtx)finite(v);
    for(double v:p)finite(v);
    for(double v:{W,H,zoom,panx,pany,size})finite(v);
    m::require(W>0&&H>0&&zoom>0&&size>=0);
    double x=0,y=0,z=0;for(int i=0;i<3;++i){x+=mtx[i]*p[i];y+=mtx[3+i]*p[i];z+=mtx[6+i]*p[i];}finite(x);finite(y);finite(z);if(5.2+z<=.0001)return std::nullopt;
    double f=std::min(W,H)*.34*zoom*5.2/(5.2+z+.0001);Projection r{W/2+panx+x*f,H/2+pany-y*f,z,f,std::max(1.,std::floor(size*f))};for(double v:{r.x,r.y,r.depth,r.factor,r.side})finite(v);if(r.x+r.side<0||r.y+r.side<0||r.x-r.side>W||r.y-r.side>H)return std::nullopt;return r;
}
}
