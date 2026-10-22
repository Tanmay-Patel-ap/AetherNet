#include "Socket.h"
#include "Epoll.h"
#include "ThreadPool.h"
#include "HttpRequest.h"
#include "HttpResponse.h"
#include "Router.h"
#include "FormParser.h"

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

    Router router;
    router.get("/api/health", [](const HttpRequest&) {
        HttpResponse response;
        response.setStatus(200, "OK");
        response.setHeader("Content-Type", "application/json");
        response.setBody("{\"status\":\"healthy\",\"stage\":6}\n");
        return response;
    });

    router.get("/about", [](const HttpRequest&) {
        HttpResponse response;
        response.setStatus(200, "OK");
        response.setHeader("Content-Type", "text/plain");
        response.setBody("AetherNet Stage 6: Modern C++17 Web Server Engine\n");
        return response;
    });

    router.post("/api/echo", [](const HttpRequest& request) {
        HttpResponse response;
        response.setStatus(200, "OK");
        response.setHeader("Content-Type", "text/plain");
        response.setBody(request.getBody() + "\n");
        return response;
    });

    router.post("/login", [](const HttpRequest& request) {
        auto form = FormParser::parse(request.getBody());
        HttpResponse response;
        std::string body = "Welcome " + form["username"] + "\n";
        response.setBody(body);
        return response;
    });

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

                pool.enqueue([clientFd, &router]() {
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
                });
            }
        }
    }

    std::cout << "\nServer stopped gracefully.\n";
    return 0;
}
