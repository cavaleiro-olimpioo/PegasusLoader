#include <nlohmann/json.hpp>
#include <vector>


class RoundRobin{
    public:
        using json = nlohmann::json;

        RoundRobin(json a, std::vector<int> b, int c) : nodes(a), nodes_fds(b), node_actual(c){
            if (node_actual >= nodes.size()){
                node_actual = 0;
            }
            rtn[0] = nodes_fds[node_actual];
            rtn[1] = node_actual;
        }

        int* getValue(){
            return rtn;
        }

    private:
        int rtn[2];
        std::vector<int> nodes_fds;
        json nodes;
        int node_actual;
};