#include <string>
#include <unistd.h>
#include <cstdint>
#include <iostream>
#include <sys/socket.h>
#include <sys/time.h>
#include "Socket.h"

class Server {
private:
    int m_socketFileDescriptor; 
    std::uint16_t m_port{};
    std::string m_address{};

public:
    Server(int socketFileDescriptor, std::uint16_t port, std::string_view address);
    [[nodiscard]] int setup() const;
    [[nodiscard]] int getSocketFileDescriptor() const;
    [[nodiscard]] std::uint16_t getPort() const;
    [[nodiscard]] std::string_view getAddress() const;
    [[nodiscard]] Socket acceptConnection() const;


    template <std::size_t N>
    [[nodiscard]] int receiveMessage(const Socket& acceptedConnection, std::array<char,N> &received_bytes) const {
        std::cout << "Waiting for data..." << std::endl;
        const auto received_status{recv(acceptedConnection.getFD(), received_bytes.data(), received_bytes.size(), 0)};
        std::cout << "recv returned: " << received_status << std::endl;

        if(received_status == -1){
            std::cout << "Error in receiving\n";
            return -1;
        }

        if (received_status == 0) {
            std::cout << "Remote has closed the connection\n";
            return -1;
        }
        return received_status;
    }

    template <std::size_t N>
    static void printReceivedMessage(int receivedStatus, const std::array<char, N> &received_bytes) {
        std::cout << "The client sent " << receivedStatus << " bytes! With the following data: ";
        std::cout.write(received_bytes.data(), receivedStatus);
        std::cout << std::endl;
    }

    static ssize_t sendMessage(const Socket& acceptedConnection, const std::string_view message) {
        size_t bytes_send{0};
        const size_t message_size = message.size();
        while (bytes_send < message_size) {
            const ssize_t send_status = send(acceptedConnection.getFD(), message.data() + bytes_send, message_size-bytes_send, MSG_NOSIGNAL);
            if (send_status <= 0) {
                std::cout << "Sending failed\n";
                return -1;
            }
            bytes_send += send_status;
        }
        return static_cast<ssize_t>(bytes_send);
    }
    
    void handleClient(const Socket& acceptedConnection, std::string requestBytes) const;
};
