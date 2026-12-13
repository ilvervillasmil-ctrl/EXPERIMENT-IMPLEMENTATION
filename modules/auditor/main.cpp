#include "mathematics.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
int main(int argc,char** argv){
    if(argc!=2&&argc!=3){
        std::cerr<<"auditor certificado.json | auditor --metodo nombre < entrada.json\n";return 2;
    }
    std::ifstream file;
    if(argc==2){file.open(argv[1],std::ios::binary);if(!file){std::cerr<<"Error de lectura\n";return 2;}}
    else if(std::string(argv[1])!="--metodo")return 2;
    std::istream& in=argc==2?file:std::cin;
    std::string request(std::istreambuf_iterator<char>(in),{});
    auto result=experiment::auditor::ejecutar(argc==2?"verificar_json":argv[2],request);
    std::cout<<result<<'\n';
    auto j=experiment::auditor::wire::Reader(result).parse();
    if(j["estado"].str()=="OPERACION_SUSPENDIDA")return 3;
    if(j["estado"].str()=="ERROR_EJECUCION"||j["estado"].str()=="ENTRADA_INVALIDA")return 2;
    return !j["primo_certificado"].null()&&!j["primo_certificado"].yes();
}
