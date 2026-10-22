#include "Server.h"
#include "HttpRequest.h"
#include "HttpResponse.h"
#include "FileServer.h"
#include "FormParser.h"

#include <iostream>

Server::Server(int port, size_t workerThreads)
    : port(port), threadPool(workerThreads), running(false) {
    setupRoutes();
}

Server::~Server() {
    stop();
}

void Server::setupRoutes() {
    router.get("/", [](const HttpRequest&) {
        return FileServer::serve("public/index.html");
    });

    router.get("/about", [](const HttpRequest&) {
        HttpResponse response;
        response.setStatus(200, "OK");
        response.setHeader("Content-Type", "text/plain");
        response.setBody("AetherNet Stage 7: High-Performance Modular C++17 Web Server Engine\n");
        return response;
    });

    router.get("/api/health", [](const HttpRequest&) {
        HttpResponse response;
        response.setStatus(200, "OK");
        response.setHeader("Content-Type", "application/json");
        response.setBody("{\"status\":\"healthy\",\"engine\":\"AetherNet\",\"stage\":7}\n");
        return response;
    });

    router.post("/login", [](const HttpRequest& request) {
        auto form = FormParser::parse(request.getBody());
        HttpResponse response;
        std::string username = form.count("username") ? form.at("username") : "Guest";
        response.setStatus(200, "OK");
        response.setHeader("Content-Type", "text/plain");
        response.setBody("Welcome " + username + "\n");
        return response;
    });
}

int Server::acceptClientFd() {
    return serverSocket.acceptFd();
}

void Server::handleClient(int clientFd) {
    Socket client(clientFd);

    char buffer[4096] = {0};
    ssize_t bytesRead = client.receive(buffer, sizeof(buffer) - 1);

    if (bytesRead > 0) {
        HttpRequest request;
        if (request.parse(buffer)) {
            HttpResponse response = router.route(request);
            std::cout << request.getMethod() << " " << request.getPath() << "\n";
            client.send(response.build());
        } else {
            HttpResponse response;
            response.setStatus(400, "Bad Request");
            response.setHeader("Content-Type", "text/plain");
            response.setBody("400 Bad Request\n");
            client.send(response.build());
        }
    }
}

bool Server::start() {
    if (!serverSocket.create()) {
        return false;
    }

    if (!serverSocket.bind(port)) {
        return false;
    }

    if (!serverSocket.listen(128)) {
        return false;
    }

    if (!epoll.create()) {
        return false;
    }

    if (!epoll.add(serverSocket.getFd(), EPOLLIN)) {
        return false;
    }

    running = true;
    std::cout << "AetherNet listening on http://localhost:" << port
              << " (" << threadPool.getThreadCount() << " worker threads, Ctrl+C to stop)\n";

    while (running) {
        auto events = epoll.wait(500);

        for (const auto& ev : events) {
            if (ev.data.fd == serverSocket.getFd()) {
                int clientFd = acceptClientFd();
                if (clientFd != -1) {
                    epoll.add(clientFd, EPOLLIN);
                }
            } else {
                int clientFd = ev.data.fd;
                epoll.remove(clientFd);

                threadPool.enqueue([this, clientFd]() {
                    handleClient(clientFd);
                });
            }
        }
    }

    std::cout << "\nServer stopped gracefully.\n";
    return true;
}

void Server::stop() {
    running = false;
}

int Server::getPort() const {
    return port;
}

bool Server::isRunning() const {
    return running;
}

Router& Server::getRouter() {
    return router;
}

