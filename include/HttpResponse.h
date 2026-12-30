#pragma once

#include <string>
#include <unordered_map>

class HttpResponse {
private:
    int statusCode;
    std::string statusMessage;
    std::string body;
    std::unordered_map<std::string, std::string> headers;

public:
    HttpResponse();

    void setStatus(int code, const std::string& message);
    void setHeader(const std::string& key, const std::string& value);
    void setBody(const std::string& content);

    std::string build(bool includeBody = true) const;
};
