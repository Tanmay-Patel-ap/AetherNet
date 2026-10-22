#include "FileServer.h"
#include "MimeType.h"

#include <fstream>
#include <sstream>

HttpResponse FileServer::serve(const std::string& path) {
    HttpResponse response;

    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
        std::ifstream notFound("public/404.html", std::ios::binary);

        if (notFound.is_open()) {
            std::ostringstream buffer;
            buffer << notFound.rdbuf();

            response.setStatus(404, "Not Found");
            response.setHeader("Content-Type", "text/html");
            response.setBody(buffer.str());

            return response;
        }

        response.setStatus(404, "Not Found");
        response.setHeader("Content-Type", "text/plain");
        response.setBody("404 Not Found");

        return response;
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();

    response.setStatus(200, "OK");
    response.setHeader("Content-Type", MimeType::get(path));
    response.setBody(buffer.str());

    return response;
}

