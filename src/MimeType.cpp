#include "MimeType.h"

std::string MimeType::get(const std::string& path) {
    size_t pos = path.find_last_of('.');

    if (pos == std::string::npos) {
        return "application/octet-stream";
    }

    std::string extension = path.substr(pos);

    if (extension == ".html") {
        return "text/html";
    }

    if (extension == ".css") {
        return "text/css";
    }

    if (extension == ".js") {
        return "application/javascript";
    }

    if (extension == ".png") {
        return "image/png";
    }

    if (extension == ".jpg" || extension == ".jpeg") {
        return "image/jpeg";
    }

    if (extension == ".svg") {
        return "image/svg+xml";
    }

    if (extension == ".json") {
        return "application/json";
    }

    if (extension == ".txt") {
        return "text/plain";
    }

    return "application/octet-stream";
}

