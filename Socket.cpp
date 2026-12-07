//
// Created by Nihad Uddin on 13.11.26.
//
#include <unistd.h>
#include "Socket.h"

#include <iostream>
#include <utility>

Socket::Socket(const int fd) : m_fd{fd} {

}

Socket::Socket(Socket&& other) noexcept : m_fd{std::exchange(other.m_fd, -1)}{
    
}

int Socket::getFD() const {
    return m_fd;
}

Socket::~Socket() {
    if (m_fd != -1) {
        std::cerr << "Closing socket: " << m_fd << '\n';
        close(m_fd);
    }
}
