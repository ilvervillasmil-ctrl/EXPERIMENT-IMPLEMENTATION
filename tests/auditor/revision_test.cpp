#include "arithmetic.hpp"
#include "mathematics.hpp"
#include <cassert>
#include <iostream>
using namespace experiment::auditor::arithmetic;
namespace m=experiment::auditor::mathematics;
using Z=Integer;
static_assert(!std::is_constructible_v<Z,double>);
static_assert(!std::is_constructible_v<Z,bool>);
template<class F> void rejects(F f){bool caught=false;try{f();}catch(const std::domain_error&){caught=true;}assert(caught);}
int main(){
 assert(Z(std::numeric_limits<unsigned long long>::max()).native().get_str()==std::to_string(std::numeric_limits<unsigned long long>::max()));
 assert(Z(std::numeric_limits<long long>::min()).native().get_str()==std::to_string(std::numeric_limits<long long>::min()));
 assert(Z(6)/Z(-3)==-2);assert(floor_div(-7,-3)==2);assert(floor_div(7,-3)==-3);
 rejects([]{(void)(Z(1)/Z(0));});rejects([]{(void)(Z(1)/Z(2));});
 assert(Rational(2,-4).numerator()==-1);assert(Rational(2,-4).denominator()==2);
 assert(Rational(1,3)+Rational(1,6)==Rational(1,2));assert(Rational(1,3)/Rational(2,3)==Rational(1,2));
 rejects([]{Rational x(1,0);});rejects([]{Radical x(0,1,-1);});
 assert(bit_length(Z(0))==0);assert(decimal_length(Z(-1000))==4);assert(inverse_mod(3,7)==5);
 assert(m::positive_identity(Z(73),Z(1),Z(72)));assert(m::certified_factor_product(Factors{{2,3},{3,2}})==72);
 assert(cardinality(Set{{2,3}})==2);assert(contains(Set{{2,3}},3));
 for(int a=-100;a<=100;++a)if(a){auto [s,d]=decompose_twos(a);assert(power(Z(2),s)*d==a&&d%2==1);}
 unsigned count=0;
 for(int n=1;n<=31;++n)for(int a=-20;a<=20;++a)for(int e=0;e<=20;++e){assert(power_mod(a,e,n)==mod(power(Z(a),Z(e)),Z(n)));++count;}
 for(int p:{3,5,7,11,13,17,19,23,29,31})assert(m::character_sum(Z(p))==-1);
 for(int P=-4;P<=4;++P)for(int Q=-3;Q<=3;++Q){std::vector<Z> U{0,1},V{2,P};for(int k=2;k<=20;++k){U.push_back(m::general_lucas_next(Z(P),Z(Q),U[k-2],U[k-1]));V.push_back(m::general_lucas_next(Z(P),Z(Q),V[k-2],V[k-1]));}for(int k=0;k<10;++k){assert(m::lucas_double_u(U[k],V[k])==U[2*k]);assert(m::lucas_double_v(V[k],power(Z(Q),Z(k)))==V[2*k]);assert(m::lucas_add_u(Z(P),U[k],V[k])==U[k+1]);assert(m::lucas_add_v(m::general_discriminant(Z(P),Z(Q)),Z(P),U[k],V[k])==V[k+1]);}}
 for(int n=3;n<200;++n){bool prime=true;for(int d=2;d*d<=n;++d)if(n%d==0)prime=false;assert(m::clamp_exclusion(Z(n),isqrt(Z(n)))==prime);}
 assert(m::mr_witness_relation(Z(9),Z(2),Z(3),Z(1)));
 std::cout<<"PASS: "<<count<<" modular comparisons; 200 signed decompositions; 2520 Lucas identities; 10 character sums; 197 clamp comparisons; boundary assertions\n";
}
