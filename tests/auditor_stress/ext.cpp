#include "arithmetic.hpp"
#include "mathematics.hpp"
#include <chrono>
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <filesystem>
#include <limits>
#include <cstdint>
void phase(const char* name) {
    std::cout << "PHASE " << name << std::endl;
    std::ifstream f("/proc/self/status"); std::string line;
    while (std::getline(f,line)) if(line.starts_with("VmRSS:") || line.starts_with("VmHWM:") || line.starts_with("VmSwap:")) std::cout << line << std::endl;
}
using namespace experiment::auditor::arithmetic;
using namespace experiment::auditor::mathematics;

// Managed stages use the same auditor operations; GMP raw I/O is only transport.
// Local GMP limb checkpoint: 64-bit count, no 2 GiB raw-format limit.
Integer load_raw(const std::string& path) {
    std::ifstream f(path,std::ios::binary); uint64_t count=0;
    f.read(reinterpret_cast<char*>(&count),sizeof(count));
    if(!f || count==0 || count>static_cast<uint64_t>(std::numeric_limits<mp_size_t>::max()) || count>static_cast<uint64_t>(std::numeric_limits<std::streamsize>::max())/sizeof(mp_limb_t)) throw std::runtime_error("invalid checkpoint count");
    if(std::filesystem::file_size(path)!=sizeof(count)+count*sizeof(mp_limb_t)) throw std::runtime_error("invalid checkpoint length");
    mpz_class x; auto limbs=mpz_limbs_write(x.get_mpz_t(),static_cast<mp_size_t>(count));
    f.read(reinterpret_cast<char*>(limbs),static_cast<std::streamsize>(count*sizeof(mp_limb_t)));
    if(!f || limbs[count-1]==0) throw std::runtime_error("invalid checkpoint payload");
    mpz_limbs_finish(x.get_mpz_t(),static_cast<mp_size_t>(count)); return Integer(std::move(x));
}
void save_raw(const Integer& x,const std::string& path) {
    std::ofstream f(path,std::ios::binary|std::ios::trunc); uint64_t count=mpz_size(x.native().get_mpz_t());
    f.write(reinterpret_cast<const char*>(&count),sizeof(count));
    f.write(reinterpret_cast<const char*>(mpz_limbs_read(x.native().get_mpz_t())),static_cast<std::streamsize>(count*sizeof(mp_limb_t)));
    f.close(); if(!f) throw std::runtime_error("write checkpoint");
}
// BEGIN demand
// Verifiable demand declared by the instrument itself, derived from the real
// limb ABI and from the objects each stage actually holds. It is a lower bound
// of resident operands, not an RSS bound: GMP scratch inside power/isqrt/mul is
// not observed here and is never presented as certain. Output keys are the
// resource identifiers used by the administrator: bytes, disk_bytes, cpu.
// No coefficient, slack or budget is introduced.
bool stage_demand(uint64_t b,const std::string& mode,const std::string& stage,uint64_t out[3]) {
    using u128=unsigned __int128;
    const u128 lb=GMP_LIMB_BITS, ls=sizeof(mp_limb_t), hdr=sizeof(uint64_t);
    auto limbs=[&](u128 bits){return (bits+lb-1)/lb;};
    const u128 n=limbs(b), rb=(u128(b)+1)/2, r=limbs(rb);
    u128 ram=0, disk=0;
    if(stage=="construct") { ram=n*ls; disk=hdr+n*ls; }
    else if(stage=="sqrt") { ram=(n+r)*ls; disk=hdr+r*ls; }
    else if(stage=="lower") { ram=(n+r+limbs(2*rb))*ls; }
    else if(stage=="upper") { ram=(n+r+limbs(rb+1)+limbs(2*(rb+1)))*ls; }
    else if(stage=="compute" && mode=="hugeexp") ram=n*ls;
    else if(stage=="compute" && mode=="dense") ram=6*n*ls; // n, m, r, half, half*half
    else return false;
    const u128 cap=std::numeric_limits<uint64_t>::max();
    if(ram>cap || disk>cap) return false;
    out[0]=static_cast<uint64_t>(ram); out[1]=static_cast<uint64_t>(disk);
    out[2]=1; // one sequential flow: these GMP calls are single-threaded
    return true;
}
// END demand
int managed(const Integer& b,const std::string& mode,const std::string& stage,const std::string& dir) {
    phase((stage+"_begin").c_str()); bool ok=true;
    if(stage=="construct") { const Integer n=power(Integer(2),b)-1; ok=bit_length(n)==b; if(ok) save_raw(n,dir+"/n.tmp"); }
    else {
        const Integer n=load_raw(dir+"/n.raw");
        if(stage=="sqrt") { const auto r=isqrt(n); save_raw(r,dir+"/r.tmp"); }
        else if(stage=="lower") { const auto r=load_raw(dir+"/r.raw"); const Integer lower=r*r; ok=lower<=n; }
        else if(stage=="upper") { const auto r=load_raw(dir+"/r.raw"); const Integer next=r+1; const Integer upper=next*next; ok=upper>n; }
        else if(stage=="compute" && mode=="hugeexp") { const auto r=power_mod(Integer(2),n,Integer(7)); ok=r==power_mod(Integer(2),mod(n,Integer(3)),Integer(7)); }
        else if(stage=="compute" && mode=="dense") { if(b<8)return 2; const Integer m=n-158; const auto r=power_mod(Integer(3),m-1,m); const auto half=power_mod(Integer(3),(m-1)/2,m); ok=r==mod(half*half,m); }
        else return 2;
    }
    phase((stage+"_end").c_str()); return ok?0:1;
}

// [01] Exact input / Entrada exacta: no native int narrowing of bit counts.
// N = 2^b - 1; b is an arbitrary-precision integer, not a policy limit.
int main(int argc, char** argv) {
    if (argc != 3 && argc != 5) return 2;
    const std::string digits=argv[1], mode=argv[2];
    if (digits.empty() || digits.find_first_not_of("0123456789") != std::string::npos) return 2;
    const Integer b(digits.c_str());
    if (b < 2 || (mode!="root" && mode!="hugeexp" && mode!="dense")) return 2;
    if(argc==5 && std::string(argv[4])=="--demand") {
        static_assert(sizeof(unsigned long)==sizeof(uint64_t));
        if(!b.native().fits_ulong_p()) return 2;
        uint64_t d[3];
        if(!stage_demand(b.native().get_ui(),mode,argv[3],d)) return 2;
        std::cout<<"bytes="<<d[0]<<"\ndisk_bytes="<<d[1]<<"\ncpu="<<d[2]<<std::endl;
        return 0;
    }
    if(argc==5) return managed(b,mode,argv[3],argv[4]);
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
