#include "HttpRequest.h"

#include <sstream>
#include <algorithm>
#include <cctype>

std::string HttpRequest::toLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return result;
}

bool HttpRequest::parse(const std::string& rawRequest) {
    method.clear();
    path.clear();
    rawPath.clear();
    version.clear();
    body.clear();
    headers.clear();
    queryParams.clear();

    if (rawRequest.empty()) {
        return false;
    }

    size_t headerEnd = rawRequest.find("\r\n\r\n");
    size_t bodyStart = 0;

    if (headerEnd != std::string::npos) {
        bodyStart = headerEnd + 4;
    } else {
        headerEnd = rawRequest.find("\n\n");
        if (headerEnd != std::string::npos) {
            bodyStart = headerEnd + 2;
        } else {
            headerEnd = rawRequest.size();
            bodyStart = rawRequest.size();
        }
    }

    std::string headerSection = rawRequest.substr(0, headerEnd);
    if (bodyStart < rawRequest.size()) {
        body = rawRequest.substr(bodyStart);
    }

    std::stringstream ss(headerSection);
    std::string line;

    if (!std::getline(ss, line)) {
        return false;
    }

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    std::stringstream lineStream(line);
    if (!(lineStream >> method >> rawPath >> version)) {
        return false;
    }

    if (method.empty() || rawPath.empty() || version.rfind("HTTP/", 0) != 0) {
        return false;
    }

    size_t queryPos = rawPath.find('?');
    if (queryPos != std::string::npos) {
        path = rawPath.substr(0, queryPos);
        std::string queryStr = rawPath.substr(queryPos + 1);
        std::stringstream queryStream(queryStr);
        std::string pair;
        while (std::getline(queryStream, pair, '&')) {
            if (pair.empty()) continue;
            size_t eqPos = pair.find('=');
            if (eqPos != std::string::npos) {
                queryParams[pair.substr(0, eqPos)] = pair.substr(eqPos + 1);
            } else {
                queryParams[pair] = "";
            }
        }
    } else {
        path = rawPath;
    }

    while (std::getline(ss, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        size_t colonPos = line.find(':');
        if (colonPos == std::string::npos) {
            continue;
        }

        std::string key = line.substr(0, colonPos);
        std::string val = line.substr(colonPos + 1);

        size_t firstNotSpace = val.find_first_not_of(" \t");
        if (firstNotSpace != std::string::npos) {
            val = val.substr(firstNotSpace);
        } else {
            val.clear();
        }

        size_t lastNotSpace = val.find_last_not_of(" \t");
        if (lastNotSpace != std::string::npos) {
            val = val.substr(0, lastNotSpace + 1);
        }

        headers[toLower(key)] = val;
    }

    return true;
}

const std::string& HttpRequest::getMethod() const {
    return method;
}

const std::string& HttpRequest::getPath() const {
    return path;
}

const std::string& HttpRequest::getRawPath() const {
    return rawPath;
}

const std::string& HttpRequest::getVersion() const {
    return version;
}

const std::string& HttpRequest::getBody() const {
    return body;
}

std::string HttpRequest::getHeader(const std::string& key) const {
    auto it = headers.find(toLower(key));
    if (it != headers.end()) {
        return it->second;
    }
    return "";
}

bool HttpRequest::hasHeader(const std::string& key) const {
    return headers.find(toLower(key)) != headers.end();
}

const std::unordered_map<std::string, std::string>& HttpRequest::getHeaders() const {
    return headers;
}

std::string HttpRequest::getQueryParam(const std::string& key) const {
    auto it = queryParams.find(key);
    if (it != queryParams.end()) {
        return it->second;
    }
    return "";
}

bool HttpRequest::hasQueryParam(const std::string& key) const {
    return queryParams.find(key) != queryParams.end();
}

const std::unordered_map<std::string, std::string>& HttpRequest::getQueryParams() const {
    return queryParams;
}
