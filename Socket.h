//
// Created by Nihad Uddin on 13.11.26.
//

#pragma once

class Socket {
private:
    int m_fd{};
public:
    explicit Socket(int fd);
    Socket(Socket&& other) noexcept;
    [[nodiscard]] int getFD() const;
    ~Socket();
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
};
