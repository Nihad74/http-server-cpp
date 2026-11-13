#include <cstdint>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <array>
#include <iostream>
#include <cstdio>

int main() {

    const int fd{socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)};
    if (fd == -1 ) {
        std::cerr << "socket creation did not work";
        return 1;
    }

    std::uint16_t port{8089};

    sockaddr_in address{.sin_family = AF_INET, .sin_port = htons(port), .sin_zero={} };
    if (const int status = (inet_pton(AF_INET, "127.0.0.1", &(address.sin_addr))); status == 0 || status == -1 ) {
        std::cout << "Address conversion failed";
        close(fd);
        return 1;
    }


    std::cout << "File descriptor is: " << fd << '\n';

    if (const int bindReturn{bind(fd, reinterpret_cast<sockaddr*> (&address), sizeof(address))}; bindReturn == -1) {
        std::cerr << "Binding didnt work\n";
        close(fd);
        return 1;
    }

    if (const int listening{listen(fd, 20)}; listening == -1 ) {
        std::cerr << "Listening failed\n";
        close(fd);
        return 1;
    }


    std::array<char, INET_ADDRSTRLEN> buffer{};

    if (inet_ntop(AF_INET, &address.sin_addr, buffer.data(), buffer.size()) == nullptr) {
        std::cerr << "Address conversion failed\n";
        close(fd);
        return 1;
    }

    std::cout << "Listening on: " << buffer.data() << ":" << ntohs(address.sin_port) << '\n';


    sockaddr_storage their_addr{};
    socklen_t addr_size = sizeof(their_addr);
    const int new_fd{accept(fd, reinterpret_cast<struct sockaddr *>(&their_addr), &addr_size)};

    if (new_fd == -1 ) {
        std::cout << "Accept didn't work";
        close(fd);
        return 1;

    }

    std::cout << "Client connected!";

    std::array<char,255> received_bytes{};
    const auto received_status{recv(new_fd, received_bytes.data(), received_bytes.size(), 0)};

    if(received_status == -1){
        std::cout << "Error in receiving";
        close(new_fd);
        close(fd);
        return 1;   
    } else if(received_status == 0) {
        std::cout << "Remote side has closed the connection";
        close(new_fd);
        close(fd);
        return 0; 
    }

    std::cout << "The client sent " << received_status << " bytes! With the following data: ";
    std::cout.write(received_bytes.data(), received_status);


    close(new_fd);
    close(fd);
    return 0;
}