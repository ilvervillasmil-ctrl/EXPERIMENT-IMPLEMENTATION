#include "arithmetic.hpp"
#include "mathematics.hpp"
#include <iostream>
#include <chrono>
using namespace experiment::auditor::arithmetic;
using namespace experiment::auditor::mathematics;
int main(int,char**argv){int b=std::stoi(argv[1]);std::string mode=argv[2];auto t=std::chrono::steady_clock::now(); Integer n=power(Integer(2),Integer(b))-1; bool ok=false; if(mode=="fermat") ok=fermat_condition(n,Integer(2)); else if(mode=="dense"){Integer m=n-158; auto r=power_mod(Integer(3),m-1,m); auto ref=power_mod(Integer(3),(m-1)/2,m);ok=r==mod(ref*ref,m);} else if(mode=="root") {auto r=isqrt(n);ok=r*r<=n&&(r+1)*(r+1)>n;} else if(mode=="hugeexp") {auto r=power_mod(Integer(2),n,Integer(7));ok=r==power_mod(Integer(2),mod(n,Integer(3)),Integer(7));} std::cout<<mode<<" bits="<<b<<" ok="<<ok<<" seconds="<<std::chrono::duration<double>(std::chrono::steady_clock::now()-t).count()<<std::endl;}
