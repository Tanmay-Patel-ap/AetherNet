#pragma once

#include <string>
#include <cstddef>
#include <sys/types.h>

class Socket {
private:
    int socketFd;

public:
    Socket();
    explicit Socket(int fd);
    ~Socket();

    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    Socket(Socket&& other) noexcept;
    Socket& operator=(Socket&& other) noexcept;

    bool create();
    bool setReuseAddr(bool enable = true);
    bool setNonBlocking(bool enable = true);
    bool setReceiveTimeout(int timeoutMs);
    bool setSendTimeout(int timeoutMs);
    bool bind(int port);
    bool listen(int backlog = 128);

    Socket accept();
    int acceptFd();

    ssize_t receive(char* buffer, size_t size);
    bool send(const std::string& message);
    void shutdownWrite();

    bool isValid() const;
    int getFd() const;
    void close();
};
