#include "Server.h"

#include <csignal>

static Server* g_server = nullptr;

void handleSignal(int) {
    if (g_server) {
        g_server->stop();
    }
}

int main() {
    std::signal(SIGINT, handleSignal);
    std::signal(SIGTERM, handleSignal);

    Server server(8080);
    g_server = &server;

    if (!server.start()) {
        return 1;
    }

    return 0;
}
