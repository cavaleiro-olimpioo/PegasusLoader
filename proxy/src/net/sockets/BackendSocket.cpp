#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <cerrno>
#include <cstring>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

class BackendSocket{
    public:
        int connect(const std::string& host, const int port){
            
            addrinfo hints{}, *res = nullptr;
            hints.ai_family = AF_INET;
            hints.ai_socktype = SOCK_STREAM;

            std::string porta = std::to_string(port);

            int err = getaddrinfo(host.c_str(), porta.c_str(), &hints, &res);

            if (err != 0){
                std::cerr << gai_strerror(err) << std::endl;
                return -1;
            }

            int backend_fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);

            if (backend_fd < 0 || ::connect(backend_fd, res->ai_addr, res->ai_addrlen) < 0) {
                perror("connect");
                if (backend_fd >= 0) close(backend_fd);
                backend_fd = -1;
            }
            freeaddrinfo(res);
            return backend_fd;
        }
};