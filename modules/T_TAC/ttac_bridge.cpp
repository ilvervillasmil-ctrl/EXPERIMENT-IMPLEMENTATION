#include "ttac_gmp.hpp"
#include <sstream>
#include <iomanip>
#include <locale>
#include <cmath>
#include <numbers>
namespace m=spartaco::t_tac::ttac_motor;
using Z=mpz_class;
static Z decimal(const char* s){if(!s||!*s||std::string(s).find_first_not_of("0123456789")!=std::string::npos)throw std::invalid_argument("decimal");return Z(s,10);}
static double ratio(const Z& a,const Z& b){return mpq_class(a,b).get_d();}
extern "C" const char* ttac_scene(const char* l,const char* b,const char* p,unsigned resolution,const char* mode){
 static thread_local std::string result;
 try {
 Z L=decimal(l),B=decimal(b),P=decimal(p),G=resolution;
 m::require(B>0&&P>=2&&G>0);if(G>B)G=B;
 std::string kind=mode?mode:"";m::require(kind=="st"||kind=="mult");
 bool individual=G==B;unsigned g=G.get_ui();
 std::ostringstream o;o.imbue(std::locale::classic());o<<std::setprecision(17);
 Z volume=B*B*B;
 o<<"{\"ok\":true,\"volume\":\""<<volume<<"\",\"G\":"<<g<<",\"individual\":"<<(individual?"true":"false")<<",\"cells\":[";
 bool first=true;
 for(unsigned z=0;z<g;++z)for(unsigned y=0;y<g;++y)for(unsigned x=0;x<g;++x){
 auto X=m::partition<Z>(0,B,G,Z(x)),Y=m::partition<Z>(0,B,G,Z(y)),Zr=m::partition<Z>(0,B,G,Z(z));
 Z n=m::address<Z>(L,B,{X.lower,Y.lower,Zr.lower});
 auto lo=m::cube_to_torus<Z>(B,{X.lower,Y.lower,Zr.lower});
 auto hi=m::cube_to_torus<Z>(B,{X.upper-1,Y.upper-1,Zr.upper-1});
 // Convert exact interval endpoints to display coordinates only.
 double u=ratio(lo.u+hi.u+1,2*B),v=ratio(lo.v+hi.v+1,2*B*B);
 double t=2*std::numbers::pi*u,f=2*std::numbers::pi*v,w=2.1+.55*std::cos(f);
 int flag=0;if(individual&&kind=="mult")flag=m::multiples<Z>(P,n,n)==1?4:2;
 if(!first)o<<',';first=false;
 o<<"{\"n\":\""<<n<<"\",\"c\":["<<2*ratio(X.lower+X.upper,2*B)-1<<','<<2*ratio(Y.lower+Y.upper,2*B)-1<<','<<2*ratio(Zr.lower+Zr.upper,2*B)-1<<"],\"t\":["<<w*std::cos(t)<<','<<.55*std::sin(f)<<','<<w*std::sin(t)<<"],\"flag\":"<<flag<<'}';
 }
 o<<"]}";result=o.str();
 }catch(...){result="{\"ok\":false,\"error\":\"T-TAC: entrada o ejecución rechazada\"}";}
 return result.c_str();
}
