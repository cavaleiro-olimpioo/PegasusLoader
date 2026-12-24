#include <nlohmann/json.hpp>
#include <vector>
#include <iostream>

class RoundRobin{
    public:
        using json = nlohmann::json;

        RoundRobin(std::vector<int> b, json a, int c) : nodes_fds(b), nodes(a), node_actual(c){}

        int* getValue(){
            if (node_actual >= static_cast<int>(nodes.size())){
                node_actual = 0;
            } else {
                node_actual += 1;
            }

            std::cout << "node_actual: " << node_actual << std::endl;

            std::cout << "fd do node atual: " << nodes_fds[node_actual];
            

            rtn[0] = nodes_fds[node_actual];
            rtn[1] = node_actual;

            

            return rtn;
        }

    private:
        int rtn[2];
        std::vector<int> nodes_fds;
        json nodes;
        int node_actual;
};