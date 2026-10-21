#pragma once

#include <vector>
#include <cstdint>
#include <sys/epoll.h>

class Epoll {
private:
    int epollFd;

public:
    Epoll();
    ~Epoll();

    Epoll(const Epoll&) = delete;
    Epoll& operator=(const Epoll&) = delete;

    Epoll(Epoll&& other) noexcept;
    Epoll& operator=(Epoll&& other) noexcept;

    bool create();
    bool add(int fd, uint32_t events = EPOLLIN);
    bool remove(int fd);

    std::vector<epoll_event> wait(int timeoutMs = -1, int maxEvents = 64);

    bool isValid() const;
    int getFd() const;
    void close();
};
