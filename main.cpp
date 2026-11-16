#include <cstdint>
#include <sys/socket.h>
#include <netinet/in.h>
#include <array>
#include <iostream>
#include <set>

#include "Server.h"
#include "Socket.h"

int main() {

    const Socket socket1{socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)};
    const std::uint16_t port{8089};
    const std::string address{"127.0.0.1"};

    Server server{socket1.getFD(), port, address};
    const int setupStatus = server.setup();

    if (setupStatus == -1) {
        std::cout << "Setup failed";
        return 1;
    }

    while(true){
        Socket accepted_connection{server.acceptConnection()};

        if (accepted_connection.getFD() == -1) {
            return 1;
        }

        while(true){
            std::array<char,255> received_bytes{};
            // const int received_status = server.receiveMessage(accepted_connection, received_bytes);
            //
            // if(received_status == -1) {
            //     break;
            // }
            //
            // Server::printReceivedMessage(received_status, received_bytes);

            std::string response_message{"HTTP/1.1  200 OK\r\n"
            "Content-Type:text/plain\r\n"
            "Content-Length:13\r\n"
            "Connection:close\r\n"
            "\r\n"
            "Hello, World!"};

            const size_t bytes_send{server.sendMessage(accepted_connection, response_message)};

            if (bytes_send == -1) {
                break;
            }
            std::cout << "Sent " << bytes_send << "bytes.\n";
        }

    }
    
    return 0;
}
