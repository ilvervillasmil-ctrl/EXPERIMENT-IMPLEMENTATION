#include "arithmetic.hpp"
#include "mathematics.hpp"
#include <iostream>
using namespace experiment::auditor::arithmetic;using namespace experiment::auditor::mathematics;
int main(){for(int n=3;n<100;n+=2)for(int a=-10;a<11;++a)for(int e=0;e<20;++e)if(power_mod(Integer(a),Integer(e),Integer(n))!=mod(power(Integer(a),Integer(e)),Integer(n)))return 1;std::cout<<"PASS 20580 modular comparisons\n";std::cout<<"MR invalid decomposition N=7 a=2 s=1 d=1: "<<mr_witness_relation(Integer(7),Integer(2),Integer(1),Integer(1))<<'\n';std::cout<<"negative identity N=71 u=-1 F=-72: "<<negative_identity(Integer(71),Integer(-1),Integer(-72))<<'\n';}
