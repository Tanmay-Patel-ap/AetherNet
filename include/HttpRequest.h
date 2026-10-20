#pragma once

#include <string>
#include <unordered_map>

class HttpRequest {
private:
    std::string method;
    std::string path;
    std::string rawPath;
    std::string version;
    std::string body;
    std::unordered_map<std::string, std::string> headers;
    std::unordered_map<std::string, std::string> queryParams;

    static std::string toLower(const std::string& str);

public:
    HttpRequest() = default;

    bool parse(const std::string& rawRequest);

    const std::string& getMethod() const;
    const std::string& getPath() const;
    const std::string& getRawPath() const;
    const std::string& getVersion() const;
    const std::string& getBody() const;

    std::string getHeader(const std::string& key) const;
    bool hasHeader(const std::string& key) const;
    const std::unordered_map<std::string, std::string>& getHeaders() const;

    std::string getQueryParam(const std::string& key) const;
    bool hasQueryParam(const std::string& key) const;
    const std::unordered_map<std::string, std::string>& getQueryParams() const;
};
