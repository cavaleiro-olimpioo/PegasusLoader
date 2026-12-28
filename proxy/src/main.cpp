#include "net/sockets/MainSocket.cpp"
#include "net/sockets/ClientSocket.cpp"
#include "net/sockets/BackendSocket.cpp"
#include "net/SocketsComunication.cpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <vector>
#include "./util/Keypressed.hpp"
#include "balancer/types/RoundRobin.cpp"

using json = nlohmann::json;

std::string typeBalancer = "round_robin";

int main(){
    int rtn[2] = {0, -1};


    BackendSocket* backendSocket = new BackendSocket();

    std::ifstream f("/app/config/ip_nodes.json");
    json nodes = json::parse(f);

    MainSocket* mainSocket = new MainSocket;
    int server_fd = mainSocket->connect();

    ClientSocket* clientSocket = new ClientSocket(server_fd);
    int client_fd = -1;

    std::vector<int> backend_fds;

    
    std::cout << "Fds de nodes e do main definidos" << std::endl;

    for(const auto& [node_name, node_config] : nodes.items()){
        std::string node_host = node_config["host"];
        int node_port = node_config["port"];

        int backend_fd = backendSocket->connect(node_host.c_str(), node_port);

        std::cout << "fd do node: " << backend_fd << std::endl;

        backend_fds.push_back(backend_fd);
    }

    while(true){
        client_fd = clientSocket->connect();
        if(client_fd == -1){
            std::cout << "Nenhum client detectado" << std::endl;
            if (keyPressed()){
                break;
            }
        } else {
            std::cout << "==================== Client detectado!! ====================" << std::endl;
            if(typeBalancer == "round_robin"){
                RoundRobin* roundRobin = new RoundRobin(rtn[1], backend_fds, nodes);

                
                int* addr_rtn = roundRobin->getValue();

                rtn[0] = addr_rtn[0];
                rtn[1] = addr_rtn[1];

                std::cout << "valores recebidos do roundrobin" << rtn[0] << rtn[1] << std::endl;

            
                delete(roundRobin);
            }

            SocketsComunication::request(client_fd, rtn[0]);

            std::cout << "request feito" << std::endl;

            close(client_fd);
            client_fd = -1;
            

            if (keyPressed()){
                break;
            }
        }
    }
    for(int backend_fd : backend_fds){
        close(backend_fd);
    }
    close(server_fd);

    delete backendSocket;
    delete mainSocket;
    delete clientSocket;
    return 0;
}