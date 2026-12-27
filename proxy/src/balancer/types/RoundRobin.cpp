#include <nlohmann/json.hpp>
#include <vector>
#include <iostream>

class RoundRobin{
    public:
        using json = nlohmann::json;

        RoundRobin(json a, int b) : nodes(a), node_actual(b){}

        int* getValue(){
            if (node_actual >= static_cast<int>(nodes.size())){
                node_actual = 0;
            } else {
                node_actual += 1;
            }

            std::cout << "node_actual: " << node_actual << std::endl;

            std::cout << "fd do node atual: " << nodes[node_actual];
            

            rtn[0] = nodes[node_actual];
            rtn[1] = node_actual;

            

            return rtn;
        }

    private:
        int rtn[2];
        
        json nodes;
        int node_actual;
};