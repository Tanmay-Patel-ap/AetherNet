#include "FileServer.h"
#include "MimeType.h"

#include <filesystem>
#include <fstream>

namespace {

bool readBinaryFile(const std::filesystem::path& path, std::string& out) {
    std::error_code ec;
    if (!std::filesystem::is_regular_file(path, ec)) {
        return false;
    }

    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return false;
    }

    const std::streampos size = file.tellg();
    if (size < 0) {
        return false;
    }

    out.resize(static_cast<size_t>(size));
    file.seekg(0, std::ios::beg);
    if (size > 0 && !file.read(out.data(), size)) {
        out.clear();
        return false;
    }
    return true;
}

HttpResponse buildNotFound() {
    HttpResponse response;
    response.setStatus(404, "Not Found");

    std::string body;
    if (readBinaryFile("public/404.html", body)) {
        response.setHeader("Content-Type", "text/html");
        response.setBody(body);
        return response;
    }

    response.setHeader("Content-Type", "text/plain");
    response.setBody("404 Not Found");
    return response;
}

}

HttpResponse FileServer::serve(const std::string& path) {
    std::string body;
    if (!readBinaryFile(path, body)) {
        return buildNotFound();
    }

    HttpResponse response;
    response.setStatus(200, "OK");
    response.setHeader("Content-Type", MimeType::get(path));
    response.setBody(body);
    return response;
}
