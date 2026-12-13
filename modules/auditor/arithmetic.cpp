// EXPERIMENT IMPLEMENTATION — SPARTACO / AUDITOR DESCARTE
// Layer 02 — concrete instruments / instrumentos concretos.
#include "arithmetic.hpp"
#include <algorithm>
#include <iterator>
namespace experiment::auditor::arithmetic {
// 02 — Euclidean arithmetic / Aritmética euclídea.
Integer floor_div(const Integer&a,const Integer&b){
    if(b==0) throw std::domain_error("nonzero divisor required");
    mpz_class q; mpz_fdiv_q(q.get_mpz_t(),a.native().get_mpz_t(),b.native().get_mpz_t()); return Integer(q);
}
Integer mod(const Integer&a,const Integer&b){
    if(b<=0) throw std::domain_error("positive modulus required");
    mpz_class r; mpz_mod(r.get_mpz_t(),a.native().get_mpz_t(),b.native().get_mpz_t()); return Integer(r);
}
Integer operator/(const Integer&a,const Integer&b){
    if(b==0 || !mpz_divisible_p(a.native().get_mpz_t(),b.native().get_mpz_t())) throw std::domain_error("exact quotient required");
    mpz_class q; mpz_divexact(q.get_mpz_t(),a.native().get_mpz_t(),b.native().get_mpz_t()); return Integer(q);
}
Integer operator%(const Integer&a,const Integer&b){return mod(a,b);}
// 03 — Binary integer power / Potencia entera binaria.
// No narrowing of exponent / sin estrechar el exponente.
Integer power(const Integer&a,const Integer&e){
    if(e<0) throw std::domain_error("nonnegative exponent required");
    mpz_class n=e.native(), b=a.native(), r=1;
    while(n!=0){
        if(mpz_odd_p(n.get_mpz_t())) r*=b;
        mpz_fdiv_q_2exp(n.get_mpz_t(),n.get_mpz_t(),1);
        if(n!=0) b*=b;
    }
    return Integer(r); 
}
// 04 — Exact primitives / Primitivas exactas.
Integer gcd(const Integer&a,const Integer&b){mpz_class r;mpz_gcd(r.get_mpz_t(),a.native().get_mpz_t(),b.native().get_mpz_t());return Integer(r);}
Integer isqrt(const Integer&a){if(a<0)throw std::domain_error("nonnegative radicand required");mpz_class r;mpz_sqrt(r.get_mpz_t(),a.native().get_mpz_t());return Integer(r);}
int jacobi(const Integer&a,const Integer&n){if(n<=0||n%2!=1)throw std::domain_error("positive odd denominator required");return mpz_jacobi(a.native().get_mpz_t(),n.native().get_mpz_t());}
Integer maximum(const Integer&a,const Integer&b){return a>=b?a:b;}
// 05 — Radical algebra / Álgebra radical.
Radical root(const Integer&r){if(r<0)throw std::domain_error("nonnegative radicand required");return {0,1,r};}
Radical operator-(const Radical&x,const Integer&n){return {x.a-n,x.b,x.r};}
Radical square(const Radical&x){return {x.a*x.a+x.b*x.b*x.r,2*x.a*x.b,x.r};}
// t≥b√r: compare signs before squaring / comparar signos antes de elevar.
bool operator>=(const Integer&n,const Radical&x){
    if(x.r<0)throw std::domain_error("nonnegative radicand required");
    Integer t=n-x.a;
    if(x.b==0||x.r==0)return t>=0;
    if(x.b>0)return t>=0&&t*t>=x.b*x.b*x.r;
    return t>=0||t*t<=x.b*x.b*x.r;
}
// 06 — Explicit set instruments / Instrumentos de conjuntos explícitos.
Set intersection(const Set&a,const Set&b){Set r;std::set_intersection(a.values.begin(),a.values.end(),b.values.begin(),b.values.end(),std::inserter(r.values,r.values.end()));return r;}
bool subset(const Set&a,const Set&b){return std::includes(b.values.begin(),b.values.end(),a.values.begin(),a.values.end());}
bool empty(const Set&a){return a.values.empty();}
Integer product(const Set&a){Integer r=1;for(const auto&x:a.values)r=r*x;return r;}
// 07 — Exact instruments / Instrumentos exactos.
Rational::Rational(const Integer&a,const Integer&b){
    if(b==0) throw std::domain_error("nonzero denominator required");
    value_=mpq_class(a.native(),b.native()); value_.canonicalize();
}
Integer Rational::numerator() const{return Integer(value_.get_num());}
Integer Rational::denominator() const{return Integer(value_.get_den());}
Rational operator+(const Rational&a,const Rational&b){mpq_class v=a.value_+b.value_;return {Integer(v.get_num()),Integer(v.get_den())};}
Rational operator-(const Rational&a,const Rational&b){mpq_class v=a.value_-b.value_;return {Integer(v.get_num()),Integer(v.get_den())};}
Rational operator*(const Rational&a,const Rational&b){mpq_class v=a.value_*b.value_;return {Integer(v.get_num()),Integer(v.get_den())};}
Rational operator/(const Rational&a,const Rational&b){if(b.value_==0)throw std::domain_error("nonzero divisor required");mpq_class v=a.value_/b.value_;return {Integer(v.get_num()),Integer(v.get_den())};}
Radical::Radical(Integer A,Integer B,Integer R):a(std::move(A)),b(std::move(B)),r(std::move(R)){if(r<0)throw std::domain_error("nonnegative radicand required");}
Integer absolute(const Integer&a){return a<0?-a:a;}
Integer power_mod(const Integer&a,const Integer&e,const Integer&n){
    if(e<0||n<=0)throw std::domain_error("nonnegative exponent and positive modulus required");
    mpz_class r;mpz_powm(r.get_mpz_t(),a.native().get_mpz_t(),e.native().get_mpz_t(),n.native().get_mpz_t());return Integer(r);
}
Integer inverse_mod(const Integer&a,const Integer&n){
    if(n<=1)throw std::domain_error("modulus greater than one required");
    mpz_class r;if(!mpz_invert(r.get_mpz_t(),a.native().get_mpz_t(),n.native().get_mpz_t()))throw std::domain_error("inverse does not exist");return Integer(r);
}
Integer bit_length(const Integer&a){return a==0?Integer(0):Integer(mpz_sizeinbase(a.native().get_mpz_t(),2));}
Integer decimal_length(const Integer&a){return Integer(absolute(a).native().get_str(10).size());}
std::pair<Integer,Integer> decompose_twos(const Integer&a){
    if(a==0)throw std::domain_error("nonzero integer required");
    auto s=mpz_scan1(a.native().get_mpz_t(),0);mpz_class d;
    mpz_tdiv_q_2exp(d.get_mpz_t(),a.native().get_mpz_t(),s);return {Integer(s),Integer(d)};
}
// 08 — Finite reductions / Reducciones finitas.
Integer cardinality(const Set&a){return Integer(a.values.size());}
bool contains(const Set&a,const Integer&x){return a.values.contains(x);}
Integer factor_product(const Factors&f){Integer r=1;for(const auto&[a,e]:f)r=r*power(a,e);return r;}
}

namespace experiment::auditor::arithmetic {
std::strong_ordering operator<=>(const Rational& a,const Rational& b) {
    return mpq_cmp(a.value_.get_mpq_t(),b.value_.get_mpq_t()) <=> 0;
}
Rational operator-(const Rational& a) {
    return {-a.numerator(),a.denominator()};
}
}
