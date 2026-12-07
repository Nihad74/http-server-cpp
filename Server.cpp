#include "Server.h"
#include <netinet/in.h>
#include <arpa/inet.h>
#include <iostream>
#include <array>

#include "Socket.h"
#include "HttpRequest.h"
#include "RequestHandler.h"

Server::Server(int socketFileDescriptor, std::uint16_t port, std::string_view address):
m_socketFileDescriptor{socketFileDescriptor}, m_port{port}, m_address{address}
{

}

// sets up a server and returns the status code of the port and address the server listens to
int Server::setup() const{
    sockaddr_in address{.sin_family = AF_INET, .sin_port = htons(m_port), .sin_zero={} };
    if (const int status = (inet_pton(AF_INET, m_address.c_str(), &(address.sin_addr))); status == 0 || status == -1 ) {
        std::cout << "Address conversion failed\n";
        return -1;
    }


    std::cout << "Server: File descriptor is: " << m_socketFileDescriptor << '\n';

    constexpr int opt{1};
    
    if(const int sockOptReturn{setsockopt(m_socketFileDescriptor, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))}; sockOptReturn == -1){
        std::cout << "setSockOptions failed.\n";
        return -1; 
    }

    if (const int bindReturn{bind(m_socketFileDescriptor, reinterpret_cast<sockaddr*> (&address), sizeof(address))}; bindReturn == -1) {
        std::perror("bind");
        std::cerr << "Binding didnt work\n";
        return -1;
    }

    const int listeningStatus{listen(m_socketFileDescriptor, 20)};
    if (listeningStatus == -1 ) {
        std::cerr << "Listening failed\n";
        return -1;
    }


    std::array<char, INET_ADDRSTRLEN> buffer{};

    if (inet_ntop(AF_INET, &address.sin_addr, buffer.data(), buffer.size()) == nullptr) {
        std::cerr << "Address conversion failed\n";
        return -1;
    }

    std::cout << "Listening on: " << buffer.data() << ":" << ntohs(address.sin_port) << '\n';
    return listeningStatus;
}
// accept a Connection and return status
Socket Server::acceptConnection() const {
    sockaddr_storage their_addr{};
    socklen_t addr_size = sizeof(their_addr);
    const int fd{accept(m_socketFileDescriptor, reinterpret_cast<struct sockaddr *>(&their_addr), &addr_size)};

    if (fd == -1 ) {
        std::cout << "Accept didn't work\n";
        return Socket{fd};
    }

    constexpr timeval timeout{.tv_sec = 5, .tv_usec = 0};
    if (const int setSockOptReturn{setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout))}; setSockOptReturn == -1) {
        std::cout << "Error in setsockopt\n";
        close(fd);
        return Socket{-1};
    }

    std::cout << "Client connected!\n";
    return Socket{fd};
}

void Server::handleClient(const Socket& acceptedConnection, std::string requestBytes) const{
    std::string http_request_header{std::move(requestBytes)};
    constexpr std::string_view headerEnd{"\r\n\r\n"};
    constexpr std::size_t maxHeaderSize{8 * 1024};

    const auto headerEndPos = http_request_header.find(headerEnd);
    const bool headerTooLarge = headerEndPos == std::string::npos
        ? http_request_header.size() >= maxHeaderSize
        : headerEndPos + headerEnd.size() > maxHeaderSize;

    if (headerTooLarge) {
        const auto response = RequestHandler::buildResponseFromRequest(std::nullopt);
        sendMessage(acceptedConnection, response);
        return;
    }

    while (http_request_header.find(headerEnd) == std::string::npos) {
        std::array<char, 255> received_bytes{};
        const int received_status = receiveMessage(acceptedConnection, received_bytes);

        if (received_status == -1) {
            break;
        }

        http_request_header.append(received_bytes.data(), received_status);
    }

    if (http_request_header.find(headerEnd) == std::string::npos) {
        std::cout << "Failed header extraction. Continue to next client...\n";
        if (!http_request_header.empty()) {
            const std::string response_message{RequestHandler::buildResponseFromRequest(std::nullopt)};
            Server::sendMessage(acceptedConnection, response_message);
        }
        return; 
    }

    const auto request = HttpRequest::parseHttpRequest(http_request_header);
    std::string response_message{RequestHandler::buildResponseFromRequest(request)};
    const ssize_t bytes_send{Server::sendMessage(acceptedConnection, response_message)};

    if (bytes_send == -1) {
        return; 
    }
    std::cout << "Sent " << bytes_send << "bytes.\n";
}



std::uint16_t Server::getPort() const{
    return m_port; 
}

int Server::getSocketFileDescriptor() const{
    return m_socketFileDescriptor; 
}

std::string_view Server::getAddress() const{
    return m_address; 
}