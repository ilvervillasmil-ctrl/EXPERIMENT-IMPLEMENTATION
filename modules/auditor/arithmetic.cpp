// EXPERIMENT IMPLEMENTATION — SPARTACO / AUDITOR DESCARTE
// Layer 02 — concrete instruments / instrumentos concretos.
#include "arithmetic.hpp"
#include "../../core/AARC_adapter.hpp"
#include <algorithm>
#include <iterator>
#include "mathematics.hpp"
#include <array>
#include <bit>
#include <optional>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <unistd.h>
#endif
#include <chrono>
#include <sstream>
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

namespace experiment::auditor {
namespace m=mathematics;
using namespace arithmetic;
using std::to_string;
using Clock=std::chrono::steady_clock;
struct Timer {
    Clock::time_point start=Clock::now();
    Json ms()const{return wire::Number{to_string(std::chrono::duration<double,std::milli>(Clock::now()-start).count())};}
};
static string dec(const Z& x){return x.native().get_str();}
static size_t bits(const Z& x){return bit_length(x).native().get_ui();}
static string trim(const string& x){
    auto a=x.find_first_not_of(" \r\n\t\v\f");
    return a==string::npos?"":x.substr(a,x.find_last_not_of(" \r\n\t\v\f")-a+1);
}
Z entero_estricto(const Json& x){
    string s=x.data.index()==2?x.dump():trim(x.str());
    size_t pos=!s.empty()&&(s[0]=='-'||s[0]=='+');
    if(s.size()<=pos||s.find_first_not_of("0123456789",pos)!=string::npos)
        throw std::invalid_argument("Se requiere un entero decimal exacto / Exact decimal integer required");
    return Z(s.c_str()+(s[0]=='+'));
}
// SHA-256 for identity and metadata only. It never decides a mathematical verdict.
static string sha(const string& input){
    using W=std::uint32_t;
    static constexpr W constants[64]={
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
    std::array<W,8> state{0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
                          0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    auto block=[&](const unsigned char* p){
        W w[64]{};
        for(int i=0;i<64;++i)w[i/4]=(w[i/4]<<8)|p[i];
        for(int i=16;i<64;++i){
            W x=w[i-15],y=w[i-2];
            W s0=std::rotr(x,7)^std::rotr(x,18)^(x>>3);
            W s1=std::rotr(y,17)^std::rotr(y,19)^(y>>10);
            w[i]=w[i-16]+s0+w[i-7]+s1;
        }
        auto [a,b,c,d,e,f,g,h]=state;
        for(int i=0;i<64;++i){
            W sum1=std::rotr(e,6)^std::rotr(e,11)^std::rotr(e,25);
            W sum0=std::rotr(a,2)^std::rotr(a,13)^std::rotr(a,22);
            W t1=h+sum1+((e&f)^(~e&g))+constants[i]+w[i];
            W t2=sum0+((a&b)^(a&c)^(b&c));
            h=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
        }
        state[0]+=a;state[1]+=b;state[2]+=c;state[3]+=d;
        state[4]+=e;state[5]+=f;state[6]+=g;state[7]+=h;
    };
    if(input.size()>UINT64_MAX/8)throw std::length_error("SHA-256");
    auto p=reinterpret_cast<const unsigned char*>(input.data());
    size_t left=input.size();
    while(left>=64){block(p);p+=64;left-=64;}
    unsigned char tail[128]{};
    std::copy_n(p,left,tail);tail[left]=0x80;
    size_t end=left<56?64:128;
    auto length=std::uint64_t(input.size())*8;
    for(int i=0;i<8;++i)tail[end-1-i]=static_cast<unsigned char>(length>>(8*i));
    block(tail);
    if(end==128)block(tail+64);
    string result;
    for(W word:state)for(int i=28;i>=0;i-=4)result+="0123456789abcdef"[(word>>i)&15];
    return result;
}
string sha256_decimal(const Z& x){return sha(dec(x));}
Object identidad_entero(const Z& x){
    auto s=dec(x);
    return {{"N_str",s},{"bits",bits(x)},{"digitos",s.size()-(x<0)},{"sha256_N",sha(s)}};
}
static Json check(string id,string formula,bool ok){
    return Object{{"id",id},{"formula",formula},{"ok",ok},
        {"detail_es",formula+(ok?" se cumple":" falla")},{"detail_en",formula+(ok?" holds":" fails")}};
}
Json FDP(const Z& n){
    if(n<2)throw std::invalid_argument("FDP N >= 2");
    for(int d:{3,2,7,5})if(m::proper_divisor(n,Z(d)))
        return Array{"COMPUESTO",dec(d),dec(m::exact_quotient(n,Z(d)))};
    return Array{"SUPERA_FILTRO",Json{},Json{}};
}
bool testigo_miller_rabin(const Z& n,const Z& a){
    if(n<=3||n%2==0)throw std::invalid_argument("MR N impar > 3");
    auto [s,d]=decompose_twos(n-1);
    return m::mr_witness_relation(n,a,s,d);
}
std::pair<Z,Z> lucas_uv(const Z& p,const Z& q,const Z& k,const Z& n){
    if(n<=1||n%2==0||k<0)throw std::invalid_argument("Lucas k >= 0, N impar > 1");
    Z d=m::general_discriminant(p,q),u=0,v=2,r=1;
    for(char b:k.native().get_str(2)){
        u=m::lucas_double_u_mod(u,v,n);
        v=m::lucas_double_v_mod(v,r,n);
        r=mod(r*r,n);
        if(b=='1'){
            auto next=m::lucas_add_u_mod(p,u,v,n);
            v=m::lucas_add_v_mod(d,p,u,v,n);
            u=next;r=mod(r*q,n);
        }
    }
    return {u,v};
}
// A cursor is created here only. JSON can never assert prior divisor coverage.
struct PinzaCursor {
    Z n, root, next;
    uint64_t observed=0, elapsed=0;
    explicit PinzaCursor(const Z& value,Z first):n(value),root(isqrt(value)),next(first){}
};
struct Paused { Z n,next,root; };
static thread_local std::optional<PinzaCursor> saved_pinza;
[[maybe_unused]] static uint64_t host_interval(){
#ifdef _WIN32
    DWORD increment=0, adjustment=0;
    BOOL disabled=0;
    if(!GetSystemTimeAdjustment(&adjustment,&increment,&disabled))return 0;
    return uint64_t(increment)*100;
#elif defined(_SC_CLK_TCK)
    long hz=sysconf(_SC_CLK_TCK);
    return hz>0?1000000000ULL/uint64_t(hz):0;
#else
    return 0;
#endif
}
// CORE partitions the physical counter. Only AUDITOR advances the exact cursor.
static uint64_t grant(const PinzaCursor& s){
    const Z remaining=floor_div(s.root-s.next,2)+1;
    const Z batch=std::min(remaining,Z(UINT64_MAX));
    Object demand{{"pendiente",dec(batch)}};
    demand["observados"]=std::to_string(s.observed);
    demand["duracion_ns"]=std::to_string(s.elapsed);
    demand["intervalo_ns"]=std::to_string(host_interval());
    const auto raw=adapter_request("segmento",Json(demand).dump());
    const auto reply=wire::Reader(raw).parse();
    if(reply["estado"].str()=="SUSPENDIDA")return 0;
    if(reply["estado"].str()!="SEGMENTO")throw std::runtime_error("CORE: segmento inválido");
    Z n=entero_estricto(reply["cantidad"]);
    if(n<=0 || n>batch)throw std::runtime_error("CORE: segmento fuera de demanda");
    uint64_t count=0;
    mpz_export(&count,nullptr,1,sizeof count,0,0,n.native().get_mpz_t());
    return count;
}
// The physical counter is bounded. The mathematical cursor is not.
static Z run_slice(PinzaCursor& s,uint64_t count){
    auto begin=Clock::now();
    mpz_class k=s.next.native();
    auto candidate=k.get_mpz_t();
    for(uint64_t i=0;i<count;++i){
        if(mpz_cmp(candidate,s.root.native().get_mpz_t())>0)throw std::logic_error("Segmento fuera de dominio");
        if(mpz_divisible_p(s.n.native().get_mpz_t(),candidate))return Z(k);
        mpz_add_ui(candidate,candidate,2);
    }
    s.next=Z(std::move(k));
    s.observed=count;
    s.elapsed=std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-begin).count();
    return 0;
}
static Z pinza_exacta(const Z& n,const Z& root){
    if(n!=2&&n%2==0)return 2;
    PinzaCursor s(n,3);
    if(saved_pinza&&saved_pinza->n==n){
        s.next=saved_pinza->next;
        saved_pinza.reset();
    }
    while(s.next<=root){
        auto count=grant(s);
        if(!count){
            saved_pinza=s;
            throw Paused{n,s.next,root};
        }
        Z d=run_slice(s,count);
        if(d!=0)return d;
    }
    return 0;
}

bool incidencia_pinza(const Z& n){
    return n>=2 && pinza_exacta(n,isqrt(n))==0;
}

Json verificar_numero_manual(const Json& input){
    Timer timer;
    Z n=entero_estricto(input);
    Object r=identidad_entero(n);
    Array checks;
    auto finish=[&](string state,string method,string es,string en)->Json{
        r["estado"]=state;r["metodo"]=method;r["veredicto_es"]=es;r["veredicto_en"]=en;
        r["checks"]=std::move(checks);r["tiempo_ms"]=timer.ms();return r;
    };
    auto composite=[&](const Z& d,string method){
        r["bits_cociente"]=bits(m::exact_quotient(n,d));r["divisor"]=dec(d);r["cociente"]=dec(m::exact_quotient(n,d));
        return finish("COMPUESTO_VERIFICADO",method,"Divisor propio "+dec(d),"Proper divisor "+dec(d));
    };
    if(n<=3){
        checks.push_back(check("DEF",n<2?"N ≥ 2":"N ∈ {2,3}",n>=2));
        if(n<2)return finish("NO_PRIMO","DEFINICION","N menor que 2","N below 2");
        return finish("PRIMO_DETERMINISTA","DEFINICION","Primo por definición","Prime by definition");
    }
    auto f=FDP(n);
    checks.push_back(check("FDP-B1","d ∈ {3,2,7,5}, d < N ⇒ d ∤ N",f.list()[1].null()));
    if(!f.list()[1].null())return composite(entero_estricto(f.list()[1]),"FDP");
    // The manual route samples and uses the first measured allotment, then
    // continues with its existing witness policy. TEO-5 requires full coverage.
    PinzaCursor trial(n,11);
    while(trial.next<=trial.root){
        bool measured=trial.observed!=0;
        auto count=grant(trial);
        if(!count)break;
        Z d=run_slice(trial,count);
        if(d!=0){
            checks.push_back(check("TD","N mod "+dec(d)+" ≠ 0",false));
            return composite(d,"DIVISION_EXACTA");
        }
        if(measured)break;
    }
    Z limit=std::min(trial.root,trial.next-1);
    checks.push_back(check("TD","∀ d ∈ [2,"+dec(limit)+"], d ∤ N",true));
    if(trial.next>trial.root)return finish("PRIMO_DETERMINISTA","DIVISION_EXACTA","División completa","Complete trial division");
    bool small=bits(n)<=64;
    const std::vector<int> bases=small?std::vector<int>{2,325,9375,28178,450775,9780504,1795265022}
                                    :std::vector<int>{2,3,5,7,11,13,17,19,23,29,31,37};
    for(auto a:bases)if(testigo_miller_rabin(n,a)){
        checks.push_back(check(small?"MR64":"MR-W","MR "+to_string(a),false));r["testigo"]=to_string(a);
        return finish("COMPUESTO_VERIFICADO","TESTIGO_MILLER_RABIN","Testigo de composición","Compositeness witness");
    }
    checks.push_back(check(small?"MR64":"MR-W","Miller–Rabin",true));
    if(small)return finish("PRIMO_DETERMINISTA","MILLER_RABIN_DETERMINISTA_64","Primo determinista","Deterministic prime");
    return finish("EVIDENCIA_INSUFICIENTE","SIN_TESTIGO","Se requiere certificado o paso manual","Certificate or manual step required");
}

struct Evaluation {
    Array checks;
    std::vector<Z> refs;
    Object params;
    bool ok=true;
    bool test(string id,string formula,bool result){
        checks.push_back(check(id,formula,result));ok&=result;return result;
    }
};
// Shared theorem dispatch for manual steps, local nodes and complete chains.
static Evaluation evaluate(const Z& n,const Json& node){
    Evaluation e;
    auto type=node["tipo"].str();
    if(type=="pinza"){
        if(!e.test("PZ-1","n ≥ 2",n>=2))return e;
        Z root=isqrt(n);
        e.params["raiz_entera"]=dec(root);
        Z d=pinza_exacta(n,root);
        if(d!=0)e.params["divisor"]=dec(d);
        e.test("PZ-3",d==0?"∀ d ∈ [2,⌊√n⌋], d ∤ n":dec(d)+" ∤ n",d==0);
        return e;
    }
    if(type=="multi_pock"){
        std::vector<std::pair<Z,Z>> ancestors;
        Array params;
        for(auto& x:node["ancestros"].list()){
            Z q=entero_estricto(x["q"]),a=entero_estricto(x["a"]);
            ancestors.emplace_back(q,a);e.refs.push_back(q);
            params.push_back(Object{{"q",dec(q)},{"a",dec(a)}});
        }
        e.params["ancestros"]=params;
        if(!e.test("MA-1","n > 2 ∧ n mod 2 = 1",n>2&&n%2==1)||!e.test("MA-2","|q| ≥ 2",ancestors.size()>=2))return e;
        std::set<Z> seen,fermat;
        Z product=1;size_t i=0;
        for(auto& [q,a]:ancestors){
            auto id="MA-anc-"+to_string(++i);
            if(!e.test(id+"a","q mod 2 = 1, qᵢ ≠ qⱼ, 2 < q < n",q>2&&q<n&&q%2==1&&seen.insert(q).second))return e;
            if(!e.test(id+"b","q | n−1",(n-1)%q==0))return e;
            if(!e.test(id+"c","a^(n−1) ≡ 1 mod n",fermat.contains(a)||m::fermat_condition(n,a)))return e;
            fermat.insert(a);
            if(!e.test(id+"d","gcd(a^((n−1)/q)−1,n)=1",m::order_condition(n,a,(n-1)/q)))return e;
            product=product*q;
        }
        e.params["F_producto"]=dec(product);
        e.test("MA-3","(F+1)² > n",m::progression_bound(n,product));return e;
    }
    if(type!="pock"&&type!="lucas")throw std::invalid_argument("Tipo de nodo desconocido");
    Z f=entero_estricto(node["F"]),u=entero_estricto(node["u"]);
    e.refs={f};e.params={{"F",dec(f)},{"u",dec(u)}};
    if(type=="pock"){
        Z a=entero_estricto(node["a"]);e.params["a"]=dec(a);
        if(!e.test("T3-1","n > 2 ∧ n mod 2 = 1",n>2&&n%2==1))return e;
        if(!e.test("T3-3","n−1=uF",m::positive_identity(n,u,f)))return e;
        if(!e.test("T3-4","F²>n ∨ (F mod 2 = 1 ∧ (2F+1)²>n)",m::classical_bound(n,f)||m::odd_progression_bound(n,f)))return e;
        if(!e.test("T3-5","a^(n−1) ≡ 1 mod n",m::fermat_condition(n,a)))return e;
        e.test("T3-6","gcd(a^u−1,n)=1",m::order_condition(n,a,u));return e;
    }
    Z p=entero_estricto(node["P"]),q=node.fields().contains("Q")?entero_estricto(node["Q"]):Z(1);
    Z d=m::general_discriminant(p,q);
    e.params["P"]=dec(p);e.params["Q"]=dec(q);e.params["D"]=dec(d);
    if(!e.test("LU-1","n ≥ 5 ∧ n mod 2 = 1",n>=5&&n%2==1))return e;
    if(!e.test("LU-2","n+1=uF, u≥1, F≥3",u>=1&&f>=3&&m::negative_identity(n,u,f)))return e;
    if(!e.test("LU-3","(D/n)=−1",jacobi(d,n)==-1))return e;
    if(!e.test("LU-4","gcd(n,2PQD)=1",m::lucas_coprime(n,p,q,d)))return e;
    if(!e.test("LU-5","gcd(U_u,n)=1",gcd(lucas_uv(p,q,u,n).first,n)==1))return e;
    if(!e.test("LU-6","U_(n+1) ≡ 0 mod n",lucas_uv(p,q,n+1,n).first==0))return e;
    e.test("LU-7","(F mod 2 = 1 ∧ (2F−1)²>n) ∨ (F−1)²>n",m::lucas_bound(n,f));
    return e;
}
static string theorem(const string& type){
    if(type=="pock")return "TEO-9 (Pocklington)";
    if(type=="multi_pock")return "TEO-12 (T–MA1 Multi-Pocklington)";
    if(type=="lucas")return "TEO-16 / TEO-18 (Lucas T–B2 / T–B5)";
    return "TEO-5 (Pinza / Clamp)";
}
static bool blank(const Json& v){return v.null()||(v.data.index()==3&&trim(v.str()).empty());}
static Json fallback(const Json& v,const Json& d){return blank(v)?d:v;}
static Array split(string s){
    std::replace(s.begin(),s.end(),';',',');
    Array out;std::istringstream in(s);
    while(std::getline(in,s,','))if(!trim(s).empty())out.emplace_back(trim(s));
    return out;
}
static Array factors(const Json& items,const Json& base){
    Array result;
    auto values=items.array()?items.list():split(items.str());
    for(auto& v:values){
        if(v.object()){
            result.push_back(Object{{"q",v["q"]},{"a",v.fields().contains("a")?v["a"]:base}});
        }else{
            auto s=v.data.index()==2?v.dump():v.str();
            auto i=s.find(':');
            result.push_back(Object{{"q",s.substr(0,i)},{"a",i==string::npos?base:Json(s.substr(i+1))}});
        }
    }
    return result;
}
Json verificar_paso_manual(const Json& x){
    Timer timer;
    auto type=x["tipo"].str();
    Z n=entero_estricto(x.fields().contains("N")?x["N"]:x["n"]);
    if(n<2||(type!="pock"&&type!="lucas"&&type!="multi_pock"))throw std::invalid_argument("Paso inválido");
    Object node{{"tipo",type}};
    if(type=="multi_pock"){
        if(!blank(x["a"]))entero_estricto(x["a"]);
        node["ancestros"]=factors(x["factores"],x["a"]);
    }
    else{
        Z p=entero_estricto(fallback(x["p"],x["F"]));
        if(p<2)throw std::invalid_argument("p ≥ 2");
        node["F"]=dec(p);node["u"]=fallback(x["u"],dec(floor_div(type=="pock"?n-1:n+1,p)));
        node["a"]=fallback(x["a"],"2");node["P"]=x["P"];node["Q"]=fallback(x["Q"],"1");
    }
    Evaluation e=evaluate(n,node);
    Array premises;bool all=true,bad=false;
    if(e.ok)for(auto& q:e.refs){
        Json r=verificar_numero_manual(dec(q));
        auto state=r["estado"].str();
        bool proven=state=="PRIMO_DETERMINISTA";
        all&=proven;bad|=state=="COMPUESTO_VERIFICADO"||state=="NO_PRIMO";
        premises.push_back(Object{{"valor_str",dec(q)},{"bits",bits(q)},{"estado",state},{"metodo",r["metodo"]}});
        e.checks.push_back(check("PREM-"+to_string(premises.size()),"p ∈ ℙ",proven));
    }
    Object r=identidad_entero(n);
    r["tipo"]=type;r["teorema"]=theorem(type);r["premisas"]=premises;
    r["nodo_matematicamente_valido"]=e.ok;r["parametros"]=e.params;r["checks"]=e.checks;
    r["estado"]=!e.ok||bad?"PASO_RECHAZADO":all?"PRIMO_DETERMINISTA":"PASO_VALIDO_PREMISA_EXTERNA";
    r["veredicto_es"]=!e.ok?"Falla una condición del teorema":bad?"Ancestro compuesto":all?"Primalidad demostrada":"Falta certificar un ancestro";
    r["veredicto_en"]=!e.ok?"Theorem check failed":bad?"Composite ancestor":all?"Proven prime":"Ancestor proof required";
    r["tiempo_ms"]=timer.ms();return r;
}
static const Json& container(const Json& cert){
    auto& c=cert.fields().contains("certificado")?cert["certificado"]:cert;
    if(c["N"].null()||c["arbol"].list().empty())throw std::invalid_argument("Falta N o árbol vacío");
    return c;
}
static Json first(const Json& x,std::initializer_list<string> keys){
    for(auto& k:keys)if(!x[k].null()&&!(x[k].object()&&x[k].fields().contains("$ref")))return x[k];
    return {};
}
static Json safe(const Json& x){
    if(x.data.index()==2)return x.dump();
    if(x.array()){Array a;for(auto& v:x.list())a.push_back(safe(v));return a;}
    if(x.object()){Object o;for(auto& [k,v]:x.fields())o[k]=safe(v);return o;}
    return x;
}
static bool equalLower(string s,const string& ref){
    for(char& c:s)if(c>='A'&&c<='F')c+=32;
    return s==ref;
}
static void metadata(Object& out,const Json& doc,const Json& c,const Z& n,const string& treeHash){
    auto& id=doc["identidad"];
    auto b=first(id,{"bits_N"});
    if(b.null())b=first(doc,{"bits_N"});
    if(b.null())b=first(c,{"bits_N"});
    auto h=first(id,{"sha256_N"}),t=first(id,{"sha256_arbol","sha256_tree"});
    auto name=first(doc,{"nombre","name"}),file=first(doc,{"archivo","file"});
    auto verdict=first(doc,{"veredicto","verdict","estado","status","primo","prime"});
    if(verdict.null())verdict=first(c,{"veredicto","verdict","estado","status","primo","prime"});
    Object md{{"bits_declarados",b},{"sha256_declarado",h},{"sha256_arbol_declarado",t},
        {"sha256_arbol_calculado",treeHash},{"uis_p",c["p"]},{"uis_d",c["d"]},{"nombre",name},{"archivo",file},
        {"veredicto_declarado",verdict},{"titulo_es",doc["titulo"]},{"title_en",doc["title"]},
        {"emisor_es",doc["emisor"]},{"issuer_en",doc["issuer"]},{"formato",first(doc,{"esquema","schema","formato","format"})},
        {"version",first(doc,{"version","versión"})},{"fecha",first(doc,{"fecha","date"})},{"motor",first(doc,{"motor","engine"})},
        {"mecanismo_es",c["mecanismo"]},{"mechanism_en",first(c,{"mechanism","mecanismo"})},
        {"algoritmo_sha256_N",first(id,{"algoritmo_sha256_N","algorithm_sha256_N"})}};
    Array notes;bool ok=true;
    auto compare=[&](string key,bool present,auto fn){
        md[key]=Json{};if(!present)return;
        bool pass=false;
        try{pass=fn();}catch(const std::invalid_argument&){}
        md[key]=pass;ok&=pass;
        notes.push_back(Object{{"ok",pass},{"es",key+(pass?" coincide":" difiere")},{"en",key+(pass?" matches":" differs")}});
    };
    compare("bits_coinciden",!b.null(),[&]{return entero_estricto(b)==bits(n);});
    compare("sha256_coincide",!h.null(),[&]{return equalLower(h.str(),out["sha256_N"].str());});
    compare("sha256_arbol_coincide",!t.null(),[&]{return equalLower(t.str(),treeHash);});
    compare("uis_coincide",!c["p"].null()&&!c["d"].null(),[&]{return m::uis_identity(entero_estricto(c["p"]),entero_estricto(c["d"]))==n;});
    string s=fallback(name,file).str();
    if(s.ends_with(".json"))s.resize(s.size()-5);
    auto k=s.find("bits_");
    bool pattern=s.starts_with("OM337_prime_")&&k!=string::npos&&k>12&&s.size()==k+21
        &&s.find_first_not_of("0123456789",12)==k&&s.find_first_not_of("0123456789abcdef",k+5)==string::npos;
    compare("nombre_coherente",pattern,[&]{return entero_estricto(s.substr(12,k-12))==bits(n)&&s.substr(k+5)==out["sha256_N"].str().substr(0,16);});
    if(!verdict.null())notes.push_back(Object{{"ok",Json{}},{"es","Veredicto declarado ignorado"},{"en","Declared verdict ignored"}});
    out["estado_metadatos"]=b.null()&&h.null()&&t.null()?"SIN_METADATOS":ok?"COHERENTES":"INCOHERENTES";
    out["notas_metadatos"]=notes;out["metadatos"]=safe(md);
}
Json inspeccionar_certificado(const Json& doc,const string* raw){
    auto& c=container(doc);auto& tree=c["arbol"].list();
    Z n=entero_estricto(c["N"]);
    Object out=identidad_entero(n),counts;
    Array nodes,clean;size_t i=0;
    std::map<string,size_t> types;
    for(auto& x:tree){
        Object row{{"indice",i++},{"tipo",x["tipo"]},{"regla",x["regla"]},{"regla_en",first(x,{"rule","regla"})}};
        ++types[x["tipo"].null()?"None":x["tipo"].str()];
        try{
            auto id=identidad_entero(entero_estricto(x["n"]));
            row["n_str"]=id["N_str"];row["bits"]=id["bits"];row["digitos"]=id["digitos"];row["sha256_n"]=id["sha256_N"];
        }catch(const std::invalid_argument&){row["error_es"]="Entero inválido";row["error_en"]="Invalid integer";}
        if(x.object()){
            auto params=x.fields();
            for(auto key:{"type","rule","ancestors"})params.erase(key);
            clean.emplace_back(params);
            for(auto key:{"n","tipo","regla"})params.erase(key);
            row["parametros"]=safe(params);
        }else clean.push_back(x);
        nodes.emplace_back(std::move(row));
    }
    for(auto& [k,v]:types)counts[k]=v;
    metadata(out,doc,c,n,sha(Json(std::move(clean)).dump()));
    out["resumen_tipos"]=counts;out["num_nodos"]=tree.size();
    out["sha256_json"]=raw?Json(sha(*raw)):Json{};out["nodos_inspeccion"]=std::move(nodes);
    return out;
}
using Index=std::map<Z,size_t>;
static Object nodeReport(const Json& x,size_t i,const Index& prior){
    Timer timer;
    auto n=entero_estricto(x["n"]);auto e=evaluate(n,x);auto id=identidad_entero(n);
    Array refs,checks;bool valid=true;
    for(auto& q:e.refs){
        auto j=prior.find(q);bool found=j!=prior.end()&&j->second<i;valid&=found;
        refs.push_back(Object{{"valor_str",dec(q)},{"bits",bits(q)},{"indice_ancestro",found?Json(j->second):Json{}}});
        checks.push_back(check("DEP-"+to_string(refs.size()),"q ∈ {nⱼ | j < i}",found));
    }
    if(prior.contains(n)){valid=false;checks.push_back(check("DEP-0","n ∉ {nⱼ | j < i}",false));}
    return {{"indice",i},{"tipo",x["tipo"]},{"teorema",theorem(x["tipo"].str())},
        {"regla",x["regla"]},{"regla_en",first(x,{"rule","regla"})},{"n_str",id["N_str"]},
        {"bits",bits(n)},{"digitos",id["digitos"]},{"sha256_n",id["sha256_N"]},
        {"parametros",e.params},{"checks",e.checks},{"nodo_matematicamente_valido",e.ok},
        {"checks_dependencia",checks},{"dependencia_ancestros_valida",valid},
        {"ancestros_referenciados",refs},{"ancestros_ok",valid},{"valido",valid&&e.ok},
        {"verificado",valid&&e.ok},{"tiempo_ms",timer.ms()}};
}
Json verificar_nodo_certificado(const Json& doc,const Json& idx,bool deep){
    Timer timer;
    auto& tree=container(doc)["arbol"].list();
    auto index=entero_estricto(idx);
    if(index<0||index>=tree.size())throw std::invalid_argument("Índice fuera del árbol");
    size_t i=index.native().get_ui();Index prior;
    for(size_t j=0;j<i;++j){
        try{prior.emplace(entero_estricto(tree[j]["n"]),j);}catch(const std::invalid_argument&){}
    }
    Object r=nodeReport(tree[i],i,prior);
    if(deep&&r["dependencia_ancestros_valida"].yes()){
        std::set<size_t> done;
        std::vector<size_t> todo;
        for(auto& x:r["ancestros_referenciados"].list())todo.push_back(entero_estricto(x["indice_ancestro"]).native().get_ui());
        bool ok=true;
        while(!todo.empty()&&ok){
            auto j=todo.back();todo.pop_back();
            if(!done.insert(j).second)continue;
            auto e=evaluate(entero_estricto(tree[j]["n"]),tree[j]);ok=e.ok;
            for(auto& q:e.refs){
                if(!prior.contains(q)||prior.at(q)>=j){ok=false;break;}
                todo.push_back(prior.at(q));
            }
        }
        r["cadena_ancestros_valida"]=ok;r["nodos_ancestros_verificados"]=done.size();
    }
    r["veredicto_es"]=r["valido"].yes()?"Nodo local válido":"Nodo local rechazado";
    r["veredicto_en"]=r["valido"].yes()?"Valid local node":"Local node rejected";
    r["tiempo_ms"]=timer.ms();return r;
}
Json verificar_certificado_tana(const Json& doc,const Z* target,const string* raw){
    Timer timer;Object r;Array details;
    auto reject=[&](string reason)->Json{
        r["primo_certificado"]=false;r["veredicto_matematico"]="CERTIFICADO_INVALIDO";
        r["motivo_es"]=reason;r["motivo_en"]="Certificate rejected ("+reason+")";
        r["detalles"]=std::move(details);r["tiempo_ms"]=timer.ms();return r;
    };
    try{
        r=inspeccionar_certificado(doc,raw).fields();
        Z n=entero_estricto(r["N_str"]);
        if(target&&n!=*target)return reject("Objetivo distinto");
        if(n<=1)return reject("N debe ser mayor que uno");
        auto& tree=container(doc)["arbol"].list();Index prior;
        for(size_t i=0;i<tree.size();++i){
            details.emplace_back(nodeReport(tree[i],i,prior));
            auto& row=details.back();
            if(!row["valido"].yes()){
                for(auto k:{"checks","checks_dependencia"})for(auto& v:row[k].list())
                    if(!v["ok"].yes())return reject("Nodo "+to_string(i)+" "+v["id"].str());
                return reject("Nodo inválido");
            }
            prior.emplace(entero_estricto(row["n_str"]),i);
        }
        if(entero_estricto(details.back()["n_str"])!=n)return reject("Último nodo distinto del objetivo");
        r.erase("nodos_inspeccion");r["detalles"]=std::move(details);r["nodos"]=tree.size();
        r["primo_certificado"]=true;r["veredicto_matematico"]="PRIMO_CERTIFICADO";
        r["tiempo_ms"]=timer.ms();return r;
    }catch(const std::invalid_argument& e){return reject(e.what());}
}

static Evidencia via_divisor(const Z& n,string via,string key,const Array& values){
    for(auto& x:values){
        Z d=entero_estricto(x);
        if(m::proper_divisor(n,d))return {via,dec(d)+" divide a "+dec(n),{{key,dec(d)}},true,"Divisor propio"};
    }
    Object data;
    if(via!="factor")data[via=="modulo"?"modulos":"residuos"]=safe(values);
    return {via,"Sin divisor propio",data,false,""};
}
Evidencia via_factor(const Z& n,const Json& f){
    return via_divisor(n,"factor","factor",f.null()?Array{}:Array{f});
}
Evidencia via_modulo(const Z& n,const Array& a){return via_divisor(n,"modulo","modulo",a);}
Evidencia via_remainder(const Z& n,const Array& a){return via_divisor(n,"remainder","remainder",a);}
Evidencia via_pinza(const Z&){
    return {"pinza","Motor privado no incluido",{{"disponible",false}},false,""};
}
Evidencia via_td(const Z& n,const Json& p,const Json& d){
    if(p.null()||d.null())return {"td","Sin contexto UIS",{},false,""};
    Z a=entero_estricto(p),b=entero_estricto(d);
    bool ok=m::uis_identity(a,b)==n;
    return {"td",ok?"N = 2p+d":"N ≠ 2p+d",{{"p",dec(a)},{"d",dec(b)}},!ok,ok?"Identidad algebraica":"Contradicción"};
}
Evidencia via_certificado_tana(const Z&,const Json& doc){
    if(doc.null())return {"tana","Sin certificado",{},false,""};
    return {"tana","Certificado recibido",{{"certificado",doc}},false,""};
}
ResultadoAuditor combinar(const Z& n,std::vector<Evidencia> ev,string motor){
    using enum EstadoAuditor;
    auto finish=[&](EstadoAuditor state,string message){
        return ResultadoAuditor{n,state,std::move(ev),message,motor};
    };
    for(auto& e:ev)if(e.via=="td"&&e.datos.contains("p")&&e.datos.contains("d"))
        if(m::uis_identity(entero_estricto(e.datos.at("p")),entero_estricto(e.datos.at("d")))!=n)
            return finish(CONTRADICCION_DETECTADA,"N ≠ 2p+d");
    for(auto via:{"factor","modulo","remainder"})for(auto& e:ev)
        if(e.via==via&&e.datos.contains(via)){
            Z d=entero_estricto(e.datos.at(via));
            if(m::proper_divisor(n,d))return finish(COMPUESTO_VERIFICADO,dec(d)+" divide a "+dec(n));
        }
    for(auto& e:ev)if(e.via=="tana"&&e.datos.contains("certificado")){
        auto r=verificar_certificado_tana(e.datos.at("certificado"),&n);
        if(r["primo_certificado"].yes())return finish(PRIMO_POR_DESCARTE,"Certificación TANA exacta: "+r["nodos"].dump()+" nodos, "+r["bits"].dump()+" bits");
    }
    return finish(EVIDENCIA_INSUFICIENTE,"Sin evidencia concluyente");
}
ResultadoAuditor auditar(const Json& x){
    Z n=entero_estricto(x["n"]);
    auto values=[](const Json& v){
        if(v.null())return Array{};
        if(v.array())return v.list();
        if(v.data.index()!=3)throw std::invalid_argument("Se requiere una lista de enteros");
        return split(v.str());
    };
    auto c=first(x,{"certificado_tana","certificado"});
    if(c.data.index()==3)c=wire::Reader(c.str()).parse();
    return combinar(n,{via_factor(n,x["factor"]),via_modulo(n,values(x["modulos"])),
        via_pinza(n),via_td(n,x["p"],x["d"]),via_remainder(n,values(x["residuos"])),
        via_certificado_tana(n,c)},x["motor_estado"].str());
}
Json ResultadoAuditor::json()const{
    static const char* names[]={"COMPUESTO_VERIFICADO","PRIMO_POR_DESCARTE","EVIDENCIA_INSUFICIENTE","CONTRADICCION_DETECTADA"};
    Array a;
    for(auto& e:evidencias)a.push_back(Object{{"via",e.via},{"afirmacion",e.afirmacion},{"datos",safe(e.datos)},
        {"concluyente",e.concluyente},{"descarte",e.descarte}});
    return Object{{"n",dec(n)},{"estado",names[static_cast<unsigned>(estado)]},{"evidencias",a},
                  {"justificacion",justificacion},{"motor",motor}};
}
static Json route(const string& method,const string& input){
    auto x=wire::Reader(input).parse();
    if(method=="identidad_numero"||method=="identidad_entero")return identidad_entero(entero_estricto(x));
    if(method=="FDP")return FDP(entero_estricto(x));
    if(method=="verificar_numero_manual")return verificar_numero_manual(x);
    if(method=="verificar_paso_manual")return verificar_paso_manual(x);
    if(method=="auditar")return auditar(x).json();
    if(method=="auditar_numero"){
        const auto channel=x["channel"].str();
        const std::map<string,string> routes{{"FACTOR","factor"},{"MODULO","modulo"},{"RESTO","remainder"},{"TD","td"},{"TANA","tana"}};
        if(!routes.contains(channel))throw std::invalid_argument("Canal desconocido");
        Object request{{"n",x["n"]}};
        if(channel=="TD"){request["p"]=x["p"];request["d"]=x["d"];}
        else{
            string key=channel=="FACTOR"?"factor":channel=="RESTO"?"residuos":channel=="MODULO"?"modulos":"certificado";
            request[key]=x[key];
        }
        auto result=auditar(request);
        auto reply=identidad_entero(result.n);
        reply["estado"]=result.json()["estado"];
        reply["mensaje"]=result.justificacion;
        for(auto& e:result.evidencias)if(e.via==routes.at(channel)){

            if(channel!="TANA")reply["detalles_es"]=reply["detalles_en"]=Array{e.afirmacion};
        }

        return reply;
    }
    if(method=="inspeccionar_json"||method=="inspeccionar_certificado"){
        try{return inspeccionar_certificado(x,&input);}
        catch(const std::invalid_argument& e){
            return Object{{"estado","CERTIFICADO_INVALIDO"},{"justificacion",e.what()}};
        }
    }
    if(method=="verificar_json"||method=="verificar_certificado_tana")return verificar_certificado_tana(x,nullptr,&input);
    if(method=="verificar_nodo"||method=="verificar_nodo_certificado"){
        Json c=x["contenido"];
        if(c.data.index()==3)c=wire::Reader(c.str()).parse();
        return verificar_nodo_certificado(c,x["indice"],x["profundo"].yes());
    }
    throw std::invalid_argument("Método desconocido");
}
string ejecutar(const string& method,const string& input){
    try{return route(method,input).dump();}
    catch(const Paused& p){
        return Json(Object{{"estado","OPERACION_SUSPENDIDA"},{"operacion","pinza"},
            {"n_str",dec(p.n)},{"siguiente_impar",dec(p.next)},{"raiz_entera",dec(p.root)},
            {"motivo","CORE sin capacidad de tramo o no enlazado"}}).dump();
    }
    catch(const std::invalid_argument& e){
        return Json(Object{{"estado","ENTRADA_INVALIDA"},{"error",e.what()}}).dump();
    }catch(const std::exception& e){
        return Json(Object{{"estado","ERROR_EJECUCION"},{"error",e.what()}}).dump();
    }
}
// Única ruta de ejecución del AUDITOR (WebAssembly, nativo y --bridge). CORE administra
// cómo se ejecuta; no decide qué es matemáticamente válido. Si el acoplamiento con CORE
// no existe, no se ejecuta (falla cerrado): el resultado sería de un sistema desacoplado.
string ejecutar_administrado(const string& metodo,const string& entrada){
    string respuesta;
    bool acoplado=false;
    try{
        respuesta=adapter_request("acoplamiento","{}");
        acoplado=wire::Reader(respuesta).parse()["estado"].str()=="ACOPLADO";
    }catch(const std::exception&){respuesta=R"({"estado":"SIN_RESPUESTA"})";}
    if(acoplado)return ejecutar(metodo,entrada);
    return Json(Object{{"estado","ERROR_ACOPLAMIENTO"},{"operacion",metodo},{"respuesta_core",respuesta}}).dump();
}
}
extern "C" const char* auditor_call(const char* method,const char* input){
    static thread_local std::string result;
    try{
        result=experiment::auditor::ejecutar_administrado(method?method:"",input?input:"");
        return result.c_str();
    }catch(...){return R"({"estado":"ERROR_EJECUCION"})";}
}
