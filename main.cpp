#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {

    int fd{socket(PF_INET, SOCK_STREAM, 6)};
    std::uint16_t port{8080};

    sockaddr_in address{.sin_family = AF_INET, .sin_port = htons(port), .sin_zero={} };
    inet_pton(AF_INET, "127.0.0.1", &(address.sin_addr));


    if (fd == -1 ) {
        std::cerr << "socket creation did not work";
        return 1;
    }

    std::cout << "File descriptor is: " << fd << '\n';
    int bindReturn{bind(fd, reinterpret_cast<sockaddr*> (&address), sizeof(address))};

    if (bindReturn == -1) {
        std::cerr << "Binding didnt work\n";
        close(fd);
        return 1;
    }

    int listening{listen(fd, 20)};
    if (listening == -1 ) {
        std::cerr << "Listening failed\n";
        close(fd);
        return 1;
    }

    const char* address_in_dotted_notation;
    inet_ntop(AF_INET, &(address.sin_addr.s_addr), reinterpret_cast<char *>(&address_in_dotted_notation), INET_ADDRSTRLEN);
    std::cout << "Listening on: " << *address_in_dotted_notation << ":" << ntohs(address.sin_port);
    close(fd);
    return 0;
}