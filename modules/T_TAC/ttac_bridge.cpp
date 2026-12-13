#include "ttac_representation.hpp"
#include <sstream>
#include <iomanip>
#include <locale>
namespace m=spartaco::t_tac::ttac_motor;
namespace r=spartaco::t_tac::representation;
namespace e=spartaco::t_tac::exploration;
using Z=r::Z;
static Z decimal(const char* s){if(!s||!*s||std::string(s).find_first_not_of("0123456789")!=std::string::npos)throw std::invalid_argument("decimal");return Z(s,10);}
extern "C" const char* ttac_scene(const char* l,const char* b,const char* p,unsigned resolution,const char* mode){
 static thread_local std::string result;
 static thread_local m::PrimeDomain<Z> domain;
 try{
 Z L=decimal(l),B=decimal(b),P=decimal(p),G=resolution;
 m::require(B>0&&P>=2&&G>0); if(G>B)G=B;
 std::string kind=mode?mode:"";m::require(kind=="st"||kind=="mult"||kind=="pr");
 bool individual=G==B; unsigned g=G.get_ui();
 std::ostringstream o;o.imbue(std::locale::classic());o<<std::setprecision(17);
 Z volume=B*B*B;
 o<<"{\"ok\":true,\"volume\":\""<<volume<<"\",\"G\":"<<g<<",\"individual\":"<<(individual?"true":"false")<<",\"cells\":[";
 bool first=true;
 for(unsigned z=0;z<g;++z)for(unsigned y=0;y<g;++y)for(unsigned x=0;x<g;++x){
 auto box=e::cell(B,G,{Z(x),Z(y),Z(z)});
 Z n=m::address<Z>(L,B,{box[0].lower,box[1].lower,box[2].lower});
 auto t=r::torus_cell(box,B); double c[3];for(int i=0;i<3;++i)c[i]=2*r::approximate(r::region_fraction(box[i],B))-1;
 int flag=0;
 if(individual&&kind=="pr"){auto v=domain.recognize(n);flag=v.kind==m::PrimeDomain<Z>::Kind::prime?1:v.kind==m::PrimeDomain<Z>::Kind::composite?2:0;}
 if(individual&&kind=="mult")flag=m::multiples<Z>(P,n,n)==1?4:2;
 if(!first)o<<',';first=false;
 o<<"{\"n\":\""<<n<<"\",\"c\":["<<c[0]<<','<<c[1]<<','<<c[2]<<"],\"t\":["<<t[0]<<','<<t[1]<<','<<t[2]<<"],\"flag\":"<<flag<<'}';
 }
 o<<"]}";result=o.str();
 }catch(...){result="{\"ok\":false,\"error\":\"T-TAC: entrada o ejecución rechazada\"}";}
 return result.c_str();
}
