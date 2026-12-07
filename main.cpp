#include <cstdint>
#include <sys/socket.h>
#include <netinet/in.h>
#include <array>
#include <iostream>

#include "HttpRequest.h"
#include "RequestHandler.h"
#include "Server.h"
#include "Socket.h"
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <poll.h>
#include <vector>
#include <string>
#include <utility>
#include <unordered_map>
#include <cerrno>

int main() {
    const Socket socket1{socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)};
    constexpr std::uint16_t port{8089};
    const std::string address{"127.0.0.1"};
    const Server server{socket1.getFD(), port, address};
    const int maxHeaderSize{8*1024};

    const int setupStatus = server.setup();
    if (setupStatus == -1) {
        std::cout << "Setup failed\n";
        return 1;
    }


    struct WaitingClient {
        Socket socket;
        std::string requestBytes;
    };
    std::queue<WaitingClient> clients{};
    std::mutex queueMutex{};
    std::condition_variable queueReady{};
    bool stopping = false;
    
    auto workerLoop = [&]{
        while(true){
            std::unique_lock lock{queueMutex};
            queueReady.wait(lock, [&]{return stopping || !clients.empty();});
            if(stopping && clients.empty()){
                break;
            }
            WaitingClient nextClient{std::move(clients.front())};
            clients.pop();
            lock.unlock();
            server.handleClient(nextClient.socket, std::move(nextClient.requestBytes));
        }
    };
    std::thread firstWorker{workerLoop};
    std::thread secondWorker{workerLoop};

    std::vector<pollfd> pollFds{
        {.fd = socket1.getFD(), .events = POLLIN, .revents = 0},
    };

    
    
    std::unordered_map<int, WaitingClient> waitingClients;
    while (true) {
        const int pollStatus{poll(pollFds.data(), pollFds.size(), -1)};

        const short listenerEvents = pollFds.front().revents;

        if (pollStatus < 0 ||
            (listenerEvents & (POLLERR | POLLHUP | POLLNVAL)) != 0) {
            break;
        }

        for (auto entry = pollFds.begin() + 1; entry != pollFds.end();) {
            if (entry->revents == 0) {
                ++entry;
                continue;
            }
        
            if ((entry->revents & POLLIN) != 0) {
                auto& client = waitingClients.at(entry->fd);
                std::array<char, 4096> buffer;

                const auto bytesRead = recv(entry->fd, buffer.data(), buffer.size(), MSG_DONTWAIT);

                if (bytesRead < 0 &&
                    (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) {
                    ++entry;
                    continue;
                }

                if (bytesRead > 0) {
                    client.requestBytes.append(buffer.data(), static_cast<std::size_t>(bytesRead));

                    const bool headersComplete = client.requestBytes.find("\r\n\r\n") != std::string::npos;

                    if (!headersComplete && client.requestBytes.size() < maxHeaderSize) {
                        ++entry;
                        continue;
                    }

                    {
                        std::lock_guard lock{queueMutex};
                        clients.push(std::move(client));
                    }
                    queueReady.notify_one();
                }
            }
        
            waitingClients.erase(entry->fd);
            entry = pollFds.erase(entry);
        }
        
        if(listenerEvents & POLLIN){
            std::cout << "Connection waits for accept\n";
            Socket client{server.acceptConnection()};
        
            if (client.getFD() == -1) {
                break;
            }

            const int clientFD = client.getFD();
            waitingClients.emplace(clientFD, WaitingClient{std::move(client), {}});
            pollFds.push_back({.fd = clientFD, .events = POLLIN, .revents = 0});
        }
    }

    {
        std::lock_guard lock{queueMutex};
        stopping = true;
    }
    
    queueReady.notify_all();
    firstWorker.join();
    secondWorker.join();

    return 1;
}