#pragma once

#include <string>
#include <cstddef>
#include <sys/types.h>

/**
 * @brief RAII wrapper for POSIX stream sockets (TCP).
 *
 * Manages socket lifecycle, descriptor closure, move-only ownership semantics,
 * and standard socket configuration options including SO_REUSEADDR and non-blocking I/O.
 */
class Socket {
private:
    int socketFd;

public:
    // Constructors & Destructor
    Socket();
    explicit Socket(int fd);
    ~Socket();

    // Sockets own unique operating system handles: non-copyable
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    // Move semantics: transfer descriptor ownership safely
    Socket(Socket&& other) noexcept;
    Socket& operator=(Socket&& other) noexcept;

    // Lifecycle & Configuration
    bool create();
    bool setReuseAddr(bool enable = true);
    bool setNonBlocking(bool enable = true);
    bool bind(int port);
    bool listen(int backlog = 128);

    // Connection handling
    Socket accept();
    int acceptFd();

    // Data transfer
    ssize_t receive(char* buffer, size_t size);
    bool send(const std::string& message);

    // State inspection & explicit teardown
    bool isValid() const;
    int getFd() const;
    void close();
};
