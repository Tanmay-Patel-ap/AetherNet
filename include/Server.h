#pragma once

#include "Socket.h"
#include "Epoll.h"
#include "ThreadPool.h"
#include "Router.h"

#include <atomic>

class Server {
private:
    int port;
    Socket serverSocket;
    Epoll epoll;
    ThreadPool threadPool;
    Router router;
    std::atomic<bool> running;

    int acceptClientFd();
    void handleClient(int clientFd);
    void setupRoutes();

public:
    explicit Server(int port, size_t workerThreads = 4);
    ~Server();

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    bool start();
    void stop();

    int getPort() const;
    bool isRunning() const;
    Router& getRouter();
};

