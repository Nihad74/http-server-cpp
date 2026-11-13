//
// Created by Nihad Uddin on 13.11.26.
//
#include <unistd.h>
#include "Socket.h"

Socket::Socket(int fd) : m_fd{fd} {

}

int Socket::getFD() const {
    return m_fd;
}

Socket::~Socket() {
    close(m_fd);
}
