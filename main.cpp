#include <cstdint>
#include <sys/socket.h>
#include <netinet/in.h>
#include <array>
#include <iostream>
#include <set>

#include "HttpRequest.h"
#include "Server.h"
#include "Socket.h"

int main() {
    const Socket socket1{socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)};
    constexpr std::uint16_t port{8089};
    constexpr std::string address{"127.0.0.1"};

    const Server server{socket1.getFD(), port, address};
    const int setupStatus = server.setup();

    if (setupStatus == -1) {
        std::cout << "Setup failed\n";
        return 1;
    }

    while (true) {
        Socket accepted_connection{server.acceptConnection()};

        if (accepted_connection.getFD() == -1) {
            return 1;
        }

        std::string http_request_header{};
        constexpr std::string headerEnd{"\r\n\r\n"};
        constexpr std::size_t maxHeaderSize{8 * 1024};

        while (http_request_header.find(headerEnd) == std::string::npos) {
            std::array<char, 255> received_bytes{};
            const int received_status = server.receiveMessage(accepted_connection, received_bytes);

            if (received_status == -1) {
                break;
            }

            if (http_request_header.size() + received_status > maxHeaderSize) {
                std::cout << "Client sends too much data. Surpasses max header size.\n";
                break;
            }

            http_request_header.append(received_bytes.data(), received_status);
        }

        if (http_request_header.find(headerEnd) == std::string::npos) {
            std::cout << "Failed header extraction. Continue to next client...\n";
            continue;
        }

        const auto request = HttpRequest::parseHttpRequest(http_request_header);
        std::string response_message{};
        if (!request.has_value()) {
            response_message =
                "HTTP/1.1 400 BAD REQUEST\r\n"
                "Content-Type:text/plain\r\n"
                "Content-Length:12\r\n"
                "Connection:close\r\n"
                "\r\n"
                "Bad Request!";

        } else {
            //Server::printReceivedMessage(received_status, received_bytes);
            response_message =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type:text/plain\r\n"
                "Content-Length:13\r\n"
                "Connection:close\r\n"
                "\r\n"
                "Hello, World!";
        }
        const ssize_t bytes_send{Server::sendMessage(accepted_connection, response_message)};

        if (bytes_send == -1) {
            continue;
        }
        std::cout << "Sent " << bytes_send << "bytes.\n";

    }
    
    return 0;
}
