#include <fstream>
#include <string>
#include <unistd.h>
#include <regex>

class Util{
    private:
        static std::string campo(const std::string& caminho, const std::string& chave, char sep){
            std::ifstream arquivo(caminho);
            std::string linha;
            while (std::getline(arquivo, linha)){
                if (linha.rfind(chave, 0) != 0) continue;
                auto inicio = linha.find_first_not_of(" \t", linha.find(sep) + 1);
                if (inicio != std::string::npos) return linha.substr(inicio);
            }
            return "";
        }

        static std::string nomeCurto(const std::string& s){
            auto abre = s.rfind('[');
            if (abre == std::string::npos) return s;
            auto fecha = s.find(']', abre);
            if (fecha == std::string::npos) return s;

            std::string modelo = s.substr(abre + 1, fecha - abre - 1);
            if (modelo == "AMD/ATI") return s;
            return modelo.substr(0, modelo.find('/'));
        }

    public:
        static std::string distro(){
            std::string v = campo("/etc/os-release", "PRETTY_NAME=", '=');
            if (v.empty()) v = campo("/usr/lib/os-release", "PRETTY_NAME=", '=');
            if (v.size() >= 2 && (v.front() == '"' || v.front() == '\''))
                v = v.substr(1, v.size() - 2);
            return v.empty() ? "Linux" : v;
        }

        static std::string cpu(){
            std::string modelo = campo("/proc/cpuinfo", "model name", ':');
            if (modelo.empty()) modelo = "desconhecida";

            // tira marca e textos que sobram
            static const std::regex lixo(R"(\(R\)|\(TM\)|\d+th Gen|Intel|AMD|\d+-Core Processor|Core|CPU| with Radeon.*)");
            modelo = std::regex_replace(modelo, lixo, "");

            // arruma os espaços
            modelo = std::regex_replace(modelo, std::regex(" +"), " ");
            if (!modelo.empty() && modelo.front() == ' ') modelo.erase(0, 1);
            if (!modelo.empty() && modelo.back() == ' ') modelo.pop_back();

            return modelo + " (" + std::to_string(sysconf(_SC_NPROCESSORS_ONLN)) + " threads)";
        }

        
        static std::string ram(){
            std::string kb = campo("/proc/meminfo", "MemTotal", ':');
            if (kb.empty()) return "desconhecida";
            return std::to_string((std::stoll(kb) + 524288) / 1048576) + " GiB";
        }

        static std::string gpu(){
            FILE* saida = popen("lspci 2>/dev/null | grep -Ei 'vga|3d|display'", "r");
            if (!saida) return "desconhecida";

            char buffer[256];
            std::string nomes;
            while (fgets(buffer, sizeof(buffer), saida)){
                std::string linha = buffer;
                auto pos = linha.find(": ");
                if (pos == std::string::npos) continue;
                if (!nomes.empty()) nomes += " | ";
                nomes += nomeCurto(linha.substr(pos + 2, linha.find('\n') - pos - 2));
            }
            pclose(saida);
            return nomes.empty() ? "desconhecida" : nomes;
        }
};