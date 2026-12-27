#include "../util/SocketAuxiliar.cpp"
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

class SocketsComunication{
    public:
        static void request(int client_fd, int backend_fd){
            char bufferRequest[1024];
            char bufferResponse[1024];

            ssize_t bytes_read_request = read(client_fd, bufferRequest, sizeof(bufferRequest) -1);

            if (bytes_read_request < 0){
                std::cout << "[ERRO] Erro ao ler request" << std::endl;
                return;
            }

            bufferRequest[bytes_read_request] = '\0';

            std::cout << "Request recebido do client: " << std::endl << "-=-=-=-=-=-=-=-=-=-=-" << std::endl << bufferRequest << "-=-=-=-=-=-=-=-=-=-=-" << std::endl << std::endl << "fd do back: "  << backend_fd << std::endl;

            
            
            SocketAuxiliar::write_all(backend_fd, bufferRequest, static_cast<size_t>(bytes_read_request));

            ssize_t bytes_read_response = read(backend_fd, bufferResponse, sizeof(bufferResponse) -1);

            std::cout << "Response recebido do servidor: " << std::endl << "-=-=-=-=-=-=-=-=-=-=-" << std::endl << bufferResponse << std::endl << "-=-=-=-=-=-=-=-=-=-=-" << std::endl << " fd do back: "  << backend_fd << std::endl;

            bufferResponse[bytes_read_response] = '\0';

            if (bytes_read_response < 0){
                std::cout << "[ERRO] Erro ao ler response" << std::endl;
                return;
            }

            SocketAuxiliar::write_all(client_fd, bufferResponse, static_cast<size_t>(bytes_read_response));

            memset(bufferRequest, 0x00, sizeof(bufferRequest));
            memset(bufferResponse, 0x00, sizeof(bufferResponse));

            close(client_fd);
        }
};