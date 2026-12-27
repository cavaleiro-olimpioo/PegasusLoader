#include <nlohmann/json.hpp>
#include <vector>
#include <iostream>

class RoundRobin{
    public:
        using json = nlohmann::json;

        RoundRobin(std::vector<int> a, json b, int c) : backend_fds(a), nodes(b), node_actual(c){}

        int* getValue(){
            if (node_actual >= static_cast<int>(nodes.size()) || node_actual < 0){
                node_actual = 0;
            } else {
                node_actual += 1;
            }

            std::cout << "node_actual: " << node_actual << std::endl;

            std::cout << "fd do node atual: " << backend_fds[node_actual] << std::endl;
            

            rtn[0] = backend_fds[node_actual];
            rtn[1] = node_actual;

            

            return rtn;
        }

    private:
        int rtn[2];
        
        json nodes;
        int node_actual;
        std::vector<int> backend_fds;

};