#include <string>
#include <iostream>
#include <nlohmann/json.hpp>
#include <fstream>

class MainBalancer{
    public:
        MainBalancer(std::string t) : typeBalancer(t){}

        using json = nlohmann::json;

        void initializationBalancer(){
            std::fstream f("");
            json nodes = json::parse(f);

            if (typeBalancer == "round_robin"){
                std::cout << "Balancer selecionado: round robin" << std::endl;

                
            }
        }
        
    private:
        std::string typeBalancer;
};
/*
#include <fstream>
#include <nlohmann/json.hpp>
using json = nlohmann::json;

int main() {
    std::ifstream f("outro_arquivo.json");
    if (!f.is_open()) {
        throw std::runtime_error("Arquivo não encontrado");
    }

    json j = json::parse(f);

    // Agora acessa os dados normalmente
    std::cout << j["name"] << std::endl;
    std::cout << j["age"] << std::endl;
    return 0;
}   
*/