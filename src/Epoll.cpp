#include "Epoll.h"

#include <iostream>
#include <unistd.h>
#include <cstring>
#include <cerrno>

Epoll::Epoll() : epollFd(-1) {}

Epoll::~Epoll() {
    close();
}

Epoll::Epoll(Epoll&& other) noexcept : epollFd(other.epollFd) {
    other.epollFd = -1;
}

Epoll& Epoll::operator=(Epoll&& other) noexcept {
    if (this != &other) {
        close();
        epollFd = other.epollFd;
        other.epollFd = -1;
    }
    return *this;
}

void Epoll::close() {
    if (epollFd != -1) {
        ::close(epollFd);
        epollFd = -1;
    }
}

bool Epoll::create() {
    close();
    epollFd = ::epoll_create1(0);
    if (epollFd == -1) {
        std::cerr << "epoll_create1 failed: " << std::strerror(errno) << "\n";
        return false;
    }
    return true;
}

bool Epoll::isValid() const {
    return epollFd != -1;
}

int Epoll::getFd() const {
    return epollFd;
}

bool Epoll::add(int fd, uint32_t events) {
    if (!isValid()) {
        std::cerr << "Cannot add fd to invalid epoll instance\n";
        return false;
    }

    epoll_event ev{};
    ev.events = events;
    ev.data.fd = fd;

    if (::epoll_ctl(epollFd, EPOLL_CTL_ADD, fd, &ev) == -1) {
        std::cerr << "epoll_ctl ADD failed for fd " << fd << ": " << std::strerror(errno) << "\n";
        return false;
    }
    return true;
}

bool Epoll::remove(int fd) {
    if (!isValid()) {
        std::cerr << "Cannot remove fd from invalid epoll instance\n";
        return false;
    }

    if (::epoll_ctl(epollFd, EPOLL_CTL_DEL, fd, nullptr) == -1) {
        std::cerr << "epoll_ctl DEL failed for fd " << fd << ": " << std::strerror(errno) << "\n";
        return false;
    }
    return true;
}

std::vector<epoll_event> Epoll::wait(int timeoutMs, int maxEvents) {
    if (!isValid()) {
        std::cerr << "Cannot wait on invalid epoll instance\n";
        return {};
    }

    if (maxEvents <= 0) {
        return {};
    }

    std::vector<epoll_event> events(maxEvents);
    int ready = ::epoll_wait(epollFd, events.data(), maxEvents, timeoutMs);

    if (ready == -1) {
        if (errno != EINTR) {
            std::cerr << "epoll_wait failed: " << std::strerror(errno) << "\n";
        }
        return {};
    }

    events.resize(ready);
    return events;
}
