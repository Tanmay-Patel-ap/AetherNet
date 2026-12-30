#include "Server.h"

#include <atomic>
#include <csignal>

static std::atomic<Server*> g_server{nullptr};

void handleSignal(int) {
    if (Server* server = g_server.load(std::memory_order_relaxed)) {
        server->stop();
    }
}

int main() {
    struct sigaction sa{};
    sa.sa_handler = handleSignal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, nullptr);
    sigaction(SIGTERM, &sa, nullptr);

    Server server(8080);
    g_server.store(&server, std::memory_order_relaxed);
    const bool ok = server.start();
    g_server.store(nullptr, std::memory_order_relaxed);
    return ok ? 0 : 1;
}
