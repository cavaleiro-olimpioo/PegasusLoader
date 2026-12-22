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
    int rtn[2] = {0, 0};


    BackendSocket* backendSocket = new BackendSocket();

    std::ifstream f("/app/config/ip_nodes.json");
    json nodes = json::parse(f);

    MainSocket* mainSocket = new MainSocket;
    int server_fd = mainSocket->connect();

    ClientSocket* clientSocket = new ClientSocket(server_fd);
    int client_fd;

    std::vector<int> backend_fds;

    for(const auto& [node_name, node_config] : nodes.items()){
        std::string node_ip = node_config["ip"];

        int backend_fd = backendSocket->connect(node_ip.c_str());
        backend_fds.push_back(backend_fd);
    }

    while(true){
        if(typeBalancer == "round_robin"){
            RoundRobin* roundRobin = new RoundRobin(nodes, backend_fds, rtn[1]);

            int* addr_rtn = roundRobin->getValue();

            rtn[0] = addr_rtn[0];
            rtn[1] = addr_rtn[1];

            delete(roundRobin);
        }

        SocketsComunication::request(client_fd, rtn[0]);
        if (keyPressed()){
            break;
        }
    }

    for(int backend_fd : backend_fds){
        close(backend_fd);
        
    }
    close(server_fd);
    close(client_fd);

    delete backendSocket;
    delete mainSocket;
    delete clientSocket;
    return 0;
}