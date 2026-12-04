#include <nlohmann/json.hpp>

class RoundRobin{
    public:
        using json = nlohmann::json;

        RoundRobin(json a) : nodes(a){
            
        }

    private:
        json nodes;
};