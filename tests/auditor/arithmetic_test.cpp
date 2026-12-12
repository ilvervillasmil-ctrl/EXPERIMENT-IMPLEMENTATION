#include "arithmetic.hpp"
#include "mathematics.hpp"
#include <cassert>
#include <iostream>
using namespace experiment::auditor::arithmetic;
namespace m=experiment::auditor::mathematics;
int main(){
 using Z=Integer;
 assert(m::proper_divisor(Z(91),Z(7)));
 assert(m::exact_quotient(Z(91),Z(7))==13);
 assert(m::shift_residue(Z(-5),Z(2),Z(7))==4);
 assert(m::lower_index(Z(0),Z(3))==1);
 assert(m::upper_index(Z(100),Z(3))==3);
 assert(m::fermat_condition(Z(7),Z(2)));
 assert(m::order_condition(Z(7),Z(2),Z(1)));
 assert(m::general_positive_branch(Z(3),Z(2))==13);
 assert(m::mr_decomposition(Z(13),Z(2),Z(3)));
 assert(m::mr_initial(Z(7),Z(2),Z(3)));
 assert(m::mr_chain(Z(7),Z(3),Z(0),Z(3)));
 assert(m::hasse_restriction(Z(2),Z(5)));
 assert(!m::hasse_restriction(Z(1),Z(5)));
 Set a{{Z(2),Z(3)}},b{{Z(3),Z(5)}};
 assert(m::ancestral_product(a)==6);
 assert(m::nodal_intersection(a,b).values==Set{{Z(3)}}.values);
 assert(m::valid_restriction(Set{{Z(3)}},a));
 assert(m::exploration_empty(Set{}));
 assert(power(Z(2),Z(1000)).native()==(mpz_class(1)<<1000));
 assert(power(Z(1),Z("184467440737095516160"))==1);
 for(int r=0;r<100;++r)for(int l=0;l<100;++l){Z t=Z(r)+1-Z(l);assert(m::hasse_restriction(Z(l),Z(r))==(t<=0||t*t<=Z(4)*Z(r)));}
 std::cout<<"PASS: 19 explicit assertions + 10000 radical comparisons\n";
}
