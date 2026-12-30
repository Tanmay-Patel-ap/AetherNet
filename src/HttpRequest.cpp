#include "HttpRequest.h"

#include <algorithm>
#include <cctype>
#include <string_view>

namespace {

std::string_view trimLine(std::string_view line) {
    if (!line.empty() && line.back() == '\r') {
        line.remove_suffix(1);
    }
    return line;
}

std::string_view trimOws(std::string_view s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) {
        s.remove_prefix(1);
    }
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) {
        s.remove_suffix(1);
    }
    return s;
}

bool nextToken(std::string_view& line, std::string_view& out) {
    while (!line.empty() && (line.front() == ' ' || line.front() == '\t')) {
        line.remove_prefix(1);
    }
    if (line.empty()) {
        return false;
    }
    size_t end = line.find_first_of(" \t");
    if (end == std::string_view::npos) {
        out = line;
        line = {};
    } else {
        out = line.substr(0, end);
        line.remove_prefix(end);
    }
    return true;
}

}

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

    const std::string_view raw(rawRequest);
    size_t headerEnd = raw.find("\r\n\r\n");
    size_t bodyStart = 0;

    if (headerEnd != std::string_view::npos) {
        bodyStart = headerEnd + 4;
    } else {
        headerEnd = raw.find("\n\n");
        if (headerEnd != std::string_view::npos) {
            bodyStart = headerEnd + 2;
        } else {
            headerEnd = raw.size();
            bodyStart = raw.size();
        }
    }

    const std::string_view headerSection = raw.substr(0, headerEnd);
    if (headerSection.find('\0') != std::string_view::npos) {
        return false;
    }

    if (bodyStart < raw.size()) {
        body.assign(raw.substr(bodyStart));
    }

    size_t pos = 0;
    size_t nl = headerSection.find('\n', pos);
    std::string_view requestLine = trimLine(
        nl == std::string_view::npos ? headerSection : headerSection.substr(0, nl)
    );
    pos = (nl == std::string_view::npos) ? headerSection.size() : nl + 1;

    std::string_view m, rp, v, extra;
    if (!nextToken(requestLine, m) || !nextToken(requestLine, rp) ||
        !nextToken(requestLine, v) || nextToken(requestLine, extra)) {
        return false;
    }

    if (v != "HTTP/1.0" && v != "HTTP/1.1") {
        return false;
    }

    for (unsigned char c : m) {
        if (!std::isalpha(c)) {
            return false;
        }
    }

    method.assign(m);
    rawPath.assign(rp);
    version.assign(v);

    const size_t queryPos = rp.find('?');
    if (queryPos != std::string_view::npos) {
        path.assign(rp.substr(0, queryPos));
        std::string_view query = rp.substr(queryPos + 1);
        while (!query.empty()) {
            const size_t amp = query.find('&');
            const std::string_view pair = (amp == std::string_view::npos) ? query : query.substr(0, amp);
            if (!pair.empty()) {
                const size_t eq = pair.find('=');
                if (eq != std::string_view::npos) {
                    queryParams.emplace(std::string(pair.substr(0, eq)), std::string(pair.substr(eq + 1)));
                } else {
                    queryParams.emplace(std::string(pair), std::string{});
                }
            }
            if (amp == std::string_view::npos) {
                break;
            }
            query.remove_prefix(amp + 1);
        }
    } else {
        path.assign(rp);
    }

    while (pos < headerSection.size()) {
        nl = headerSection.find('\n', pos);
        const std::string_view line = trimLine(
            nl == std::string_view::npos ? headerSection.substr(pos) : headerSection.substr(pos, nl - pos)
        );
        pos = (nl == std::string_view::npos) ? headerSection.size() : nl + 1;

        if (line.empty()) {
            continue;
        }

        const size_t colon = line.find(':');
        if (colon == std::string_view::npos || colon == 0) {
            return false;
        }

        const std::string_view keyView = line.substr(0, colon);
        for (unsigned char c : keyView) {
            if (std::isspace(c)) {
                return false;
            }
        }

        std::string key(keyView);
        std::transform(key.begin(), key.end(), key.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        headers[std::move(key)] = std::string(trimOws(line.substr(colon + 1)));
    }

    if (version == "HTTP/1.1" && (!hasHeader("host") || getHeader("host").empty())) {
        return false;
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
    return (it != headers.end()) ? it->second : std::string{};
}

bool HttpRequest::hasHeader(const std::string& key) const {
    return headers.find(toLower(key)) != headers.end();
}

const std::unordered_map<std::string, std::string>& HttpRequest::getHeaders() const {
    return headers;
}

std::string HttpRequest::getQueryParam(const std::string& key) const {
    auto it = queryParams.find(key);
    return (it != queryParams.end()) ? it->second : std::string{};
}

bool HttpRequest::hasQueryParam(const std::string& key) const {
    return queryParams.find(key) != queryParams.end();
}

const std::unordered_map<std::string, std::string>& HttpRequest::getQueryParams() const {
    return queryParams;
}
