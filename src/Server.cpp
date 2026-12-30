#include "Server.h"
#include "HttpRequest.h"
#include "HttpResponse.h"
#include "FileServer.h"
#include "FormParser.h"

#include <cctype>
#include <cerrno>
#include <exception>
#include <iostream>
#include <string>
#include <string_view>
#include <unistd.h>

namespace {

constexpr size_t kMaxHeaderBytes = 16 * 1024;
constexpr size_t kMaxBodyBytes = 1024 * 1024;
constexpr int kClientTimeoutMs = 2000;
constexpr int kListenBacklog = 1024;

enum class ReadStatus {
    Ok,
    Empty,
    BadRequest,
    HeadersTooLarge,
    PayloadTooLarge
};

bool equalsIgnoreCase(std::string_view a, std::string_view b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(a[i])) !=
            std::tolower(static_cast<unsigned char>(b[i]))) {
            return false;
        }
    }
    return true;
}

bool parseContentLength(std::string_view headerSection, size_t& outLength) {
    outLength = 0;
    bool found = false;
    size_t pos = 0;

    while (pos < headerSection.size()) {
        const size_t nl = headerSection.find('\n', pos);
        std::string_view line = (nl == std::string_view::npos)
            ? headerSection.substr(pos)
            : headerSection.substr(pos, nl - pos);
        pos = (nl == std::string_view::npos) ? headerSection.size() : nl + 1;

        if (!line.empty() && line.back() == '\r') {
            line.remove_suffix(1);
        }

        const size_t colon = line.find(':');
        if (colon == std::string_view::npos || !equalsIgnoreCase(line.substr(0, colon), "content-length")) {
            continue;
        }

        std::string_view val = line.substr(colon + 1);
        while (!val.empty() && (val.front() == ' ' || val.front() == '\t')) val.remove_prefix(1);
        while (!val.empty() && (val.back() == ' ' || val.back() == '\t')) val.remove_suffix(1);
        if (val.empty()) {
            return false;
        }

        size_t parsed = 0;
        for (unsigned char c : val) {
            if (!std::isdigit(c)) {
                return false;
            }
            if (parsed > (kMaxBodyBytes / 10) + 1) {
                outLength = kMaxBodyBytes + 1;
                return true;
            }
            parsed = parsed * 10 + static_cast<size_t>(c - '0');
        }

        if (found && parsed != outLength) {
            return false;
        }
        outLength = parsed;
        found = true;
    }

    return true;
}

ReadStatus readHttpRequest(Socket& client, std::string& outRaw) {
    outRaw.clear();
    outRaw.reserve(1024);

    char buf[4096];
    size_t headerEnd = std::string::npos;
    size_t bodyStart = 0;
    size_t contentLength = 0;
    bool headersParsed = false;

    while (true) {
        const ssize_t n = client.receive(buf, sizeof(buf));
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            return outRaw.empty() ? ReadStatus::Empty : ReadStatus::BadRequest;
        }
        if (n == 0) {
            if (outRaw.empty()) {
                return ReadStatus::Empty;
            }
            if (!headersParsed) {
                return ReadStatus::BadRequest;
            }
            break;
        }

        outRaw.append(buf, static_cast<size_t>(n));

        if (!headersParsed) {
            headerEnd = outRaw.find("\r\n\r\n");
            if (headerEnd != std::string::npos) {
                bodyStart = headerEnd + 4;
            } else {
                headerEnd = outRaw.find("\n\n");
                if (headerEnd != std::string::npos) {
                    bodyStart = headerEnd + 2;
                }
            }

            if (headerEnd == std::string::npos) {
                if (outRaw.size() > kMaxHeaderBytes) {
                    return ReadStatus::HeadersTooLarge;
                }
                continue;
            }

            if (headerEnd > kMaxHeaderBytes) {
                return ReadStatus::HeadersTooLarge;
            }
            if (!parseContentLength(std::string_view(outRaw.data(), headerEnd), contentLength)) {
                return ReadStatus::BadRequest;
            }
            if (contentLength > kMaxBodyBytes) {
                return ReadStatus::PayloadTooLarge;
            }
            headersParsed = true;
        }

        const size_t bodyBytes = outRaw.size() - bodyStart;
        if (bodyBytes >= contentLength) {
            break;
        }
        if (bodyBytes > kMaxBodyBytes) {
            return ReadStatus::PayloadTooLarge;
        }
    }

    if (outRaw.size() > bodyStart + contentLength) {
        outRaw.resize(bodyStart + contentLength);
    }

    return ReadStatus::Ok;
}

void sendError(Socket& client, int code, const std::string& status, const std::string& body, bool closeWrite) {
    HttpResponse response;
    response.setStatus(code, status);
    response.setHeader("Content-Type", "text/plain");
    response.setBody(body);
    client.send(response.build());
    if (closeWrite) {
        client.shutdownWrite();
    }
}

}

Server::Server(int port, size_t workerThreads)
    : port(port), running(false), threadPool(workerThreads) {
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
        response.setBody("AetherNet Stage 8 (v1.0.0): Modular C++17 HTTP/1.1 Web Server Engine\n");
        return response;
    });

    router.get("/api/health", [](const HttpRequest&) {
        HttpResponse response;
        response.setStatus(200, "OK");
        response.setHeader("Content-Type", "application/json");
        response.setBody("{\"status\":\"healthy\",\"engine\":\"AetherNet\",\"version\":\"1.0.0\",\"stage\":8}\n");
        return response;
    });

    router.post("/login", [](const HttpRequest& request) {
        auto form = FormParser::parse(request.getBody());
        const auto it = form.find("username");
        HttpResponse response;
        response.setStatus(200, "OK");
        response.setHeader("Content-Type", "text/plain");
        response.setBody("Welcome " + (it != form.end() ? it->second : std::string("Guest")) + "\n");
        return response;
    });
}

int Server::acceptClientFd() {
    return serverSocket.acceptFd();
}

void Server::handleClient(int clientFd) {
    Socket client(clientFd);
    client.setReceiveTimeout(kClientTimeoutMs);
    client.setSendTimeout(kClientTimeoutMs);

    std::string rawRequest;
    const ReadStatus status = readHttpRequest(client, rawRequest);

    switch (status) {
        case ReadStatus::Empty:
            return;
        case ReadStatus::HeadersTooLarge:
            sendError(client, 431, "Request Header Fields Too Large", "431 Request Header Fields Too Large\n", true);
            return;
        case ReadStatus::PayloadTooLarge:
            sendError(client, 413, "Payload Too Large", "413 Payload Too Large\n", true);
            return;
        case ReadStatus::BadRequest:
            sendError(client, 400, "Bad Request", "400 Bad Request\n", true);
            return;
        case ReadStatus::Ok:
            break;
    }

    HttpRequest request;
    if (!request.parse(rawRequest)) {
        sendError(client, 400, "Bad Request", "400 Bad Request\n", false);
        return;
    }

    try {
        const HttpResponse response = router.route(request);
        {
            std::lock_guard<std::mutex> lock(logMutex);
            std::cout << request.getMethod() << " " << request.getPath() << "\n";
        }
        client.send(response.build(request.getMethod() != "HEAD"));
    } catch (const std::exception&) {
        sendError(client, 500, "Internal Server Error", "500 Internal Server Error\n", false);
    }
}

bool Server::start() {
    if (!serverSocket.create()) {
        return false;
    }
    if (!serverSocket.bind(port) || !serverSocket.setNonBlocking(true) || !serverSocket.listen(kListenBacklog)) {
        serverSocket.close();
        return false;
    }
    if (!epoll.create() || !epoll.add(serverSocket.getFd(), EPOLLIN)) {
        epoll.close();
        serverSocket.close();
        return false;
    }

    running = true;
    {
        std::lock_guard<std::mutex> lock(logMutex);
        std::cout << "AetherNet listening on http://localhost:" << port
                  << " (" << threadPool.getThreadCount() << " worker threads, Ctrl+C to stop)\n";
    }

    while (running) {
        const auto events = epoll.wait(500);
        for (const auto& ev : events) {
            if (ev.data.fd == serverSocket.getFd()) {
                while (running) {
                    const int clientFd = acceptClientFd();
                    if (clientFd == -1) {
                        break;
                    }
                    if (!epoll.add(clientFd, EPOLLIN)) {
                        ::close(clientFd);
                    }
                }
                continue;
            }

            const int clientFd = ev.data.fd;
            epoll.remove(clientFd);

            if ((ev.events & (EPOLLERR | EPOLLHUP)) && !(ev.events & EPOLLIN)) {
                ::close(clientFd);
                continue;
            }

            threadPool.enqueue([this, clientFd]() {
                handleClient(clientFd);
            });
        }
    }

    running = false;
    {
        std::lock_guard<std::mutex> lock(logMutex);
        std::cout << "\nServer stopped gracefully.\n";
    }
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
