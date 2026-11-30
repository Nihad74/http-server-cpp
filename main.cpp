#include <cstdint>
#include <sys/socket.h>
#include <netinet/in.h>
#include <array>
#include <iostream>

#include "HttpRequest.h"
#include "RequestHandler.h"
#include "Server.h"
#include "Socket.h"

int main() {
    const Socket socket1{socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)};
    constexpr std::uint16_t port{8089};
    const std::string address{"127.0.0.1"};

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
        constexpr std::string_view headerEnd{"\r\n\r\n"};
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
            if (!http_request_header.empty()) {
                const std::string response_message{RequestHandler::buildResponseFromRequest(std::nullopt)};
                Server::sendMessage(accepted_connection, response_message);
            }
            continue;
        }

        const auto request = HttpRequest::parseHttpRequest(http_request_header);
        std::string response_message{RequestHandler::buildResponseFromRequest(request)};
        const ssize_t bytes_send{Server::sendMessage(accepted_connection, response_message)};

        if (bytes_send == -1) {
            continue;
        }
        std::cout << "Sent " << bytes_send << "bytes.\n";

    }
    
    return 0;
}
