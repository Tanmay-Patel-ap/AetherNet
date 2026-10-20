#include "HttpResponse.h"

HttpResponse::HttpResponse()
    : statusCode(200), statusMessage("OK") {
    headers["Server"] = "AetherNet";
    headers["Connection"] = "close";
    headers["Content-Type"] = "text/plain";
}

void HttpResponse::setStatus(int code, const std::string& message) {
    statusCode = code;
    statusMessage = message;
}

void HttpResponse::setHeader(const std::string& key, const std::string& value) {
    headers[key] = value;
}

void HttpResponse::setBody(const std::string& content) {
    body = content;
}

std::string HttpResponse::build() const {
    std::string response;

    response += "HTTP/1.1 ";
    response += std::to_string(statusCode);
    response += " ";
    response += statusMessage;
    response += "\r\n";

    for (const auto& [key, value] : headers) {
        if (key == "Content-Length" || key == "content-length") {
            continue;
        }
        response += key + ": " + value + "\r\n";
    }

    response += "Content-Length: " + std::to_string(body.size()) + "\r\n";
    response += "\r\n";
    response += body;

    return response;
}
