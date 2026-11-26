//
// Created by Nihad Uddin on 13.11.26.
//
#include <unistd.h>
#include "Socket.h"

#include <iostream>

Socket::Socket(const int fd) : m_fd{fd} {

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
