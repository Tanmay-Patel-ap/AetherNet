#include "Socket.h"

#include <iostream>
#include <csignal>
#include <atomic>
#include <string>
#include <unistd.h>
#include <sys/socket.h>

static std::atomic<bool> g_running{true};
static std::atomic<int> g_serverFd{-1};

void signalHandler(int /*signum*/) {
    g_running = false;
    std::cout << "\n[INFO] Shutdown signal received. Closing server socket..." << std::endl;
    int fd = g_serverFd.exchange(-1);
    if (fd != -1) {
        ::shutdown(fd, SHUT_RDWR);
        ::close(fd);
    }
}

int main() {
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    const int PORT = 8080;

    std::cout << "====================================================" << std::endl;
    std::cout << "       AetherNet Server Engine - Stage 2 Demo       " << std::endl;
    std::cout << "====================================================" << std::endl;
    std::cout << "[INFO] Initializing RAII Socket abstraction..." << std::endl;

    Socket server;
    if (!server.create()) {
        std::cerr << "[FATAL] Failed to create master server socket." << std::endl;
        return 1;
    }

    if (!server.bind(PORT)) {
        std::cerr << "[FATAL] Failed to bind to port " << PORT << "." << std::endl;
        return 1;
    }

    if (!server.listen(16)) {
        std::cerr << "[FATAL] Failed to listen on port " << PORT << "." << std::endl;
        return 1;
    }

    g_serverFd = server.getFd();

    std::cout << "[INFO] Server active and listening on http://127.0.0.1:" << PORT << std::endl;
    std::cout << "[INFO] Connect via browser: http://localhost:" << PORT << std::endl;
    std::cout << "[INFO] Or via terminal:    curl http://localhost:" << PORT << std::endl;
    std::cout << "[INFO] Press Ctrl+C to terminate cleanly." << std::endl;
    std::cout << "----------------------------------------------------" << std::endl;

    size_t connectionCount = 0;

    while (g_running) {
        Socket client = server.accept();
        if (!client.isValid()) {
            if (!g_running) break;
            continue;
        }

        connectionCount++;
        std::cout << "\n[CONNECTION #" << connectionCount << "] Incoming connection accepted (fd=" 
                  << client.getFd() << ")" << std::endl;

        char buffer[2048] = {0};
        ssize_t bytesRead = client.receive(buffer, sizeof(buffer) - 1);

        if (bytesRead > 0) {
            std::cout << "[RECEIVED DATA]:\n" << buffer << std::endl;

            // Send back a minimal valid HTTP/1.1 response demonstrating socket data transmission
            const std::string body = 
                "=========================================\n"
                " Hello from AetherNet Engine (Stage 2)!\n"
                " RAII Socket & SO_REUSEADDR operational.\n"
                " Connection count: " + std::to_string(connectionCount) + "\n"
                "=========================================\n";

            std::string response = 
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/plain\r\n"
                "Content-Length: " + std::to_string(body.size()) + "\r\n"
                "Connection: close\r\n"
                "\r\n" + body;

            client.send(response);
            std::cout << "[RESPONSE SENT] 200 OK (" << response.size() << " bytes transmitted)" << std::endl;
        }

        // client goes out of scope here; RAII destructor closes the socket descriptor automatically
        std::cout << "[CONNECTION CLOSED] Descriptor released via RAII." << std::endl;
    }

    g_serverFd = -1;
    server.close();
    std::cout << "[INFO] Server stopped gracefully. Total connections served: " << connectionCount << std::endl;
    return 0;
}
