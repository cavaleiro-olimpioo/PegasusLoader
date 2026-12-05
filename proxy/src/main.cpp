#include "net/sockets/MainSocket.cpp"
#include "net/sockets/ClientSocket.cpp"
#include "net/sockets/BackendSocket.cpp"
#include "net/SocketsComunication.cpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <vector>
#include "./util/Keypressed.hpp"


using json = nlohmann::json;



int main(){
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
        client_fd = clientSocket->connect();
        SocketsComunication::request(client_fd, backend_fds[0]);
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