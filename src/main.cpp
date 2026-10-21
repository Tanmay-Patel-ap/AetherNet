#include "Socket.h"
#include "Epoll.h"
#include "ThreadPool.h"
#include "HttpRequest.h"
#include "HttpResponse.h"

#include <iostream>
#include <csignal>

static volatile sig_atomic_t g_running = 1;

void handleSignal(int) {
    g_running = 0;
}

int main() {
    std::signal(SIGINT, handleSignal);
    std::signal(SIGTERM, handleSignal);

    Socket server;
    if (!server.create() || !server.bind(8080) || !server.listen(128)) {
        std::cerr << "Failed to start server on port 8080\n";
        return 1;
    }

    Epoll epoll;
    if (!epoll.create() || !epoll.add(server.getFd(), EPOLLIN)) {
        std::cerr << "Failed to initialize epoll instance\n";
        return 1;
    }

    ThreadPool pool(4);
    std::cout << "AetherNet listening on http://localhost:8080 ("
              << pool.getThreadCount() << " worker threads, Ctrl+C to stop)\n";

    while (g_running) {
        auto events = epoll.wait(500);

        for (const auto& ev : events) {
            if (ev.data.fd == server.getFd()) {
                int clientFd = server.acceptFd();
                if (clientFd != -1) {
                    epoll.add(clientFd, EPOLLIN);
                }
            } else {
                int clientFd = ev.data.fd;
                epoll.remove(clientFd);

                pool.enqueue([clientFd]() {
                    Socket client(clientFd);

                    char buffer[4096] = {0};
                    ssize_t bytesRead = client.receive(buffer, sizeof(buffer) - 1);

                    if (bytesRead > 0) {
                        HttpRequest request;
                        HttpResponse response;

                        if (request.parse(buffer)) {
                            std::cout << request.getMethod() << " " << request.getPath() << " 200 OK\n";
                            response.setStatus(200, "OK");
                            response.setHeader("Content-Type", "text/plain");
                            response.setBody("Hello from AetherNet Stage 5! Path: " + request.getPath() + "\n");
                        } else {
                            std::cout << "Malformed HTTP Request 400 Bad Request\n";
                            response.setStatus(400, "Bad Request");
                            response.setHeader("Content-Type", "text/plain");
                            response.setBody("400 Bad Request\n");
                        }

                        client.send(response.build());
                    }
                });
            }
        }
    }

    std::cout << "\nServer stopped gracefully.\n";
    return 0;
}
