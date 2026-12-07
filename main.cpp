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

    std::queue<Socket> clients{};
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
            Socket nextClient{std::move(clients.front())};
            clients.pop();
            lock.unlock();
            server.handleClient(nextClient);
        }
    };
    std::thread firstWorker{workerLoop};
    std::thread secondWorker{workerLoop};
    while (true) {
        Socket client{server.acceptConnection()};
    
        if (client.getFD() == -1) {
            break;
        }
    
        {
            std::lock_guard lock{queueMutex};
            clients.push(std::move(client));
        }
        queueReady.notify_one();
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