#include "HttpResponse.h"

#include <cctype>
#include <string_view>

namespace {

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

}

HttpResponse::HttpResponse() : statusCode(200), statusMessage("OK") {
    headers.reserve(6);
    headers.emplace("Server", "AetherNet");
    headers.emplace("Connection", "close");
    headers.emplace("Content-Type", "text/plain");
}

void HttpResponse::setStatus(int code, const std::string& message) {
    statusCode = code;
    statusMessage = message;
}

void HttpResponse::setHeader(const std::string& key, const std::string& value) {
    for (auto it = headers.begin(); it != headers.end();) {
        if (equalsIgnoreCase(it->first, key) && it->first != key) {
            it = headers.erase(it);
        } else {
            ++it;
        }
    }
    headers[key] = value;
}

void HttpResponse::setBody(const std::string& content) {
    body = content;
}

std::string HttpResponse::build(bool includeBody) const {
    std::string status = std::to_string(statusCode);
    std::string contentLength = std::to_string(body.size());

    size_t estimated = 16 + status.size() + statusMessage.size() + contentLength.size() + (includeBody ? body.size() : 0);
    for (const auto& [key, value] : headers) {
        estimated += key.size() + value.size() + 4;
    }

    std::string response;
    response.reserve(estimated);
    response.append("HTTP/1.1 ");
    response.append(status);
    response.push_back(' ');
    response.append(statusMessage);
    response.append("\r\n");

    for (const auto& [key, value] : headers) {
        if (equalsIgnoreCase(key, "content-length")) {
            continue;
        }
        response.append(key);
        response.append(": ");
        response.append(value);
        response.append("\r\n");
    }

    response.append("Content-Length: ");
    response.append(contentLength);
    response.append("\r\n\r\n");
    if (includeBody) {
        response.append(body);
    }

    return response;
}
