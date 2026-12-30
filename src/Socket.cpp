#include "Socket.h"

#include <iostream>
#include <cstring>
#include <cerrno>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

Socket::Socket() : socketFd(-1) {}

Socket::Socket(int fd) : socketFd(fd) {}

Socket::Socket(Socket&& other) noexcept : socketFd(other.socketFd) {
    other.socketFd = -1;
}

Socket& Socket::operator=(Socket&& other) noexcept {
    if (this != &other) {
        close();
        socketFd = other.socketFd;
        other.socketFd = -1;
    }
    return *this;
}

Socket::~Socket() {
    close();
}

void Socket::close() {
    if (socketFd != -1) {
        ::close(socketFd);
        socketFd = -1;
    }
}

bool Socket::create() {
    close();
    socketFd = ::socket(AF_INET, SOCK_STREAM, 0);

    if (socketFd == -1) {
        std::cerr << "[Socket Error] Socket creation failed: " << std::strerror(errno) << "\n";
        return false;
    }

    return true;
}

bool Socket::isValid() const {
    return socketFd != -1;
}

int Socket::getFd() const {
    return socketFd;
}

bool Socket::setReuseAddr(bool enable) {
    if (!isValid()) {
        std::cerr << "[Socket Error] Cannot set SO_REUSEADDR on invalid socket.\n";
        return false;
    }

    int opt = enable ? 1 : 0;
    if (::setsockopt(socketFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "[Socket Error] Failed to set SO_REUSEADDR: " << std::strerror(errno) << "\n";
        return false;
    }

    return true;
}

bool Socket::setNonBlocking(bool enable) {
    if (!isValid()) {
        std::cerr << "[Socket Error] Cannot set non-blocking on invalid socket.\n";
        return false;
    }

    int flags = ::fcntl(socketFd, F_GETFL, 0);
    if (flags == -1) {
        std::cerr << "[Socket Error] fcntl F_GETFL failed: " << std::strerror(errno) << "\n";
        return false;
    }

    flags = enable ? (flags | O_NONBLOCK) : (flags & ~O_NONBLOCK);
    if (::fcntl(socketFd, F_SETFL, flags) == -1) {
        std::cerr << "[Socket Error] fcntl F_SETFL failed: " << std::strerror(errno) << "\n";
        return false;
    }

    return true;
}

bool Socket::setReceiveTimeout(int timeoutMs) {
    if (!isValid()) {
        std::cerr << "[Socket Error] Cannot set SO_RCVTIMEO on invalid socket.\n";
        return false;
    }

    timeval tv{};
    tv.tv_sec = timeoutMs / 1000;
    tv.tv_usec = (timeoutMs % 1000) * 1000;
    if (::setsockopt(socketFd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
        std::cerr << "[Socket Error] Failed to set SO_RCVTIMEO: " << std::strerror(errno) << "\n";
        return false;
    }
    return true;
}

bool Socket::setSendTimeout(int timeoutMs) {
    if (!isValid()) {
        std::cerr << "[Socket Error] Cannot set SO_SNDTIMEO on invalid socket.\n";
        return false;
    }

    timeval tv{};
    tv.tv_sec = timeoutMs / 1000;
    tv.tv_usec = (timeoutMs % 1000) * 1000;
    if (::setsockopt(socketFd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv)) < 0) {
        std::cerr << "[Socket Error] Failed to set SO_SNDTIMEO: " << std::strerror(errno) << "\n";
        return false;
    }
    return true;
}

bool Socket::bind(int port) {
    if (!isValid()) {
        std::cerr << "[Socket Error] Cannot bind on invalid socket descriptor.\n";
        return false;
    }

    if (!setReuseAddr(true)) {
        return false;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(static_cast<uint16_t>(port));
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (::bind(socketFd, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) < 0) {
        std::cerr << "[Socket Error] Bind failed on port " << port << ": " << std::strerror(errno) << "\n";
        return false;
    }

    return true;
}

bool Socket::listen(int backlog) {
    if (!isValid()) {
        std::cerr << "[Socket Error] Cannot listen on invalid socket descriptor.\n";
        return false;
    }

    if (::listen(socketFd, backlog) < 0) {
        std::cerr << "[Socket Error] Listen failed: " << std::strerror(errno) << "\n";
        return false;
    }

    return true;
}

Socket Socket::accept() {
    int clientFd = acceptFd();
    if (clientFd == -1) {
        return Socket();
    }
    return Socket(clientFd);
}

int Socket::acceptFd() {
    if (!isValid()) {
        std::cerr << "[Socket Error] Cannot accept on invalid socket descriptor.\n";
        return -1;
    }

    int clientFd = ::accept(socketFd, nullptr, nullptr);

    if (clientFd == -1) {
        if (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
            std::cerr << "[Socket Error] Accept failed: " << std::strerror(errno) << "\n";
        }
        return -1;
    }

    return clientFd;
}

ssize_t Socket::receive(char* buffer, size_t size) {
    if (!isValid()) {
        std::cerr << "[Socket Error] Cannot receive from invalid socket.\n";
        return -1;
    }

    ssize_t bytes = ::recv(socketFd, buffer, size, 0);
    if (bytes < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
        std::cerr << "[Socket Error] Receive failed: " << std::strerror(errno) << "\n";
    }

    return bytes;
}

bool Socket::send(const std::string& message) {
    if (!isValid()) {
        std::cerr << "[Socket Error] Cannot send on invalid socket.\n";
        return false;
    }

    size_t totalSent = 0;
    const size_t messageLength = message.size();

    while (totalSent < messageLength) {
        ssize_t sent = ::send(socketFd, message.data() + totalSent, messageLength - totalSent, MSG_NOSIGNAL);
        if (sent < 0) {
            if (errno == EINTR) {
                continue;
            }
            std::cerr << "[Socket Error] Send failed: " << std::strerror(errno) << "\n";
            return false;
        }
        if (sent == 0) {
            return false;
        }
        totalSent += static_cast<size_t>(sent);
    }

    return true;
}

void Socket::shutdownWrite() {
    if (isValid()) {
        ::shutdown(socketFd, SHUT_WR);
    }
}
