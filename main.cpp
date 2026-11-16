#include <cstdint>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <array>
#include <iostream>
#include <cstdio>
#include "Socket.h"

int main() {

    const Socket socket1{socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)};
    if (socket1.getFD() == -1 ) {
        std::cerr << "socket creation did not work";
        return 1;
    }

    std::uint16_t port{8089};

    sockaddr_in address{.sin_family = AF_INET, .sin_port = htons(port), .sin_zero={} };
    if (const int status = (inet_pton(AF_INET, "127.0.0.1", &(address.sin_addr))); status == 0 || status == -1 ) {
        std::cout << "Address conversion failed";
        return 1;
    }


    std::cout << "File descriptor is: " << socket1.getFD() << '\n';

    if (const int bindReturn{bind(socket1.getFD(), reinterpret_cast<sockaddr*> (&address), sizeof(address))}; bindReturn == -1) {
        std::perror("bind");
        std::cerr << "Binding didnt work\n";
        return 1;
    }

    if (const int listening{listen(socket1.getFD(), 20)}; listening == -1 ) {
        std::cerr << "Listening failed\n";
        return 1;
    }


    std::array<char, INET_ADDRSTRLEN> buffer{};

    if (inet_ntop(AF_INET, &address.sin_addr, buffer.data(), buffer.size()) == nullptr) {
        std::cerr << "Address conversion failed\n";
        return 1;
    }

    std::cout << "Listening on: " << buffer.data() << ":" << ntohs(address.sin_port) << '\n';

    while(true){
        sockaddr_storage their_addr{};
        socklen_t addr_size = sizeof(their_addr);
        const Socket accepted_connection{accept(socket1.getFD(), reinterpret_cast<struct sockaddr *>(&their_addr), &addr_size)};

        if (accepted_connection.getFD() == -1 ) {
            std::cout << "Accept didn't work";
            return 1;

        }

        std::cout << "Client connected!\n";

        while(true){
            std::cout << "Waiting for data..." << std::endl; 
            std::array<char,255> received_bytes{};
            const auto received_status{recv(accepted_connection.getFD(), received_bytes.data(), received_bytes.size(), 0)};
            std::cout << "recv returned: " << received_status << std::endl; 
            if(received_status == -1){
                std::cout << "Error in receiving";
                return 1;   
            }

            if(received_status == 0) {
                std::cout << "Remote side has closed the connection";
                break; 
            }

            std::cout << "The client sent " << received_status << " bytes! With the following data: ";
            std::cout.write(received_bytes.data(), received_status);
            std::cout << std::endl; 

            ssize_t bytes_send{0};
            while (bytes_send < received_status) {
                const ssize_t send_status = send(accepted_connection.getFD(), received_bytes.data() + bytes_send, received_status-bytes_send,0);
                if (send_status <= 0) {
                    std::cout << "Sending failed";
                    return 1;
                }
                bytes_send += send_status;
            }
        }

    }
    
    return 0;
}
