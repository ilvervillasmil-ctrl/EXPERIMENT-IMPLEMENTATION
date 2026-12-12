#include "arithmetic.hpp"
#include "mathematics.hpp"
#include <chrono>
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
void phase(const char* name) {
    std::cout << "PHASE " << name << std::endl;
    std::ifstream f("/proc/self/status"); std::string line;
    while (std::getline(f,line)) if(line.starts_with("VmRSS:") || line.starts_with("VmHWM:") || line.starts_with("VmSwap:")) std::cout << line << std::endl;
}
using namespace experiment::auditor::arithmetic;
using namespace experiment::auditor::mathematics;

// [01] Exact input / Entrada exacta: no native int narrowing of bit counts.
// N = 2^b - 1; b is an arbitrary-precision integer, not a policy limit.
int main(int argc, char** argv) {
    if (argc != 3) return 2;
    const std::string digits=argv[1], mode=argv[2];
    if (digits.empty() || digits.find_first_not_of("0123456789") != std::string::npos) return 2;
    const Integer b(digits.c_str());
    if (b < 2 || (mode!="root" && mode!="hugeexp" && mode!="fermat" && mode!="dense")) return 2;
    std::cout << "BEGIN mode=" << mode << " bits=" << digits << std::endl;
    const auto t=std::chrono::steady_clock::now();
    phase("construct_begin");
    const Integer n=power(Integer(2),b)-1;
    phase("construct_end");
    bool ok=bit_length(n)==b;
    // [02] Original probes / Pruebas originales: exact postconditions.
    if (mode=="root") {
        phase("sqrt_begin");
        const auto r=isqrt(n);
        phase("sqrt_end");
        if (std::getenv("SPARTACO_BASELINE")) {
            phase("baseline_verify_begin");
            ok=ok && r*r<=n && (r+1)*(r+1)>n;
        } else {
            phase("lower_begin");
            { const Integer lower=r*r; ok=ok && lower<=n; }
            phase("lower_end");
            phase("upper_begin");
            { const Integer next=r+1; const Integer upper=next*next; ok=ok && upper>n; }
            phase("upper_end");
        }
    } else if (mode=="hugeexp") {
        const auto r=power_mod(Integer(2),n,Integer(7));
        ok=ok && r==power_mod(Integer(2),mod(n,Integer(3)),Integer(7));
    } else if (mode=="fermat") {
        // [03] Structural equivalence / Equivalencia estructural.
        // A false Fermat predicate is not a failed test.
        const bool actual=fermat_condition(n,Integer(2));
        const bool expected=power_mod(Integer(2),b,b)==mod(Integer(2),b);
        ok=ok && actual==expected;
        std::cout << "fermat_condition=" << actual << " expected=" << expected << '\n';
    } else {
        // [04] Generic large modulus / Modulo grande no Mersenne.
        // Independent exponent split; not a primality certificate.
        if (b<8) return 2;
        const Integer m=n-158;
        const auto r=power_mod(Integer(3),m-1,m);
        const auto half=power_mod(Integer(3),(m-1)/2,m);
        ok=ok && r==mod(half*half,m);
    }
    std::cout << "END mode=" << mode << " bits=" << digits << " ok=" << ok
              << " seconds=" << std::chrono::duration<double>(std::chrono::steady_clock::now()-t).count() << std::endl;
    return ok?0:1;
}
