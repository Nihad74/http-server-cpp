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

    std::cout << "File descriptor is: " << fd;
    int bindReturn{bind(fd, reinterpret_cast<sockaddr*> (&address), sizeof(address))};

    if (bindReturn == -1) {
        std::cerr << "Binding didnt work";
        return 1;
    }

    close(fd);
    return 0;
}