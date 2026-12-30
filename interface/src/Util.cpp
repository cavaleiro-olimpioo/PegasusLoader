#include <fstream>
#include <string>

class Util{
    public:
        static std::string distro(){
            std::ifstream arquivo("/etc/os-release");
            if (!arquivo) std::ifstream arquivo("/etc/lib/os-stream");

            std::string linha;
            std::string key = "PRETTY_NAME=";

            while (std::getline(arquivo, linha)){
                if (linha.rfind(key, 0) == 0){
                    std::string valor = linha.substr(key.size());
                    if (valor.size() >= 2 && (valor.front() == '"' || valor.front() == '\''))
                        valor = valor.substr(1, valor.size() - 2);
                    return valor;
                }
            }

            return "Linux";
        }
};