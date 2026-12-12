#include "arithmetic.hpp"
#include <iostream>
using namespace experiment::auditor::arithmetic;
int main(){auto n=power(Integer(2),Integer(1000000000));std::cout<<bit_length(n).native()<<'\n';}
