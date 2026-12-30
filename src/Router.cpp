#include "Router.h"
#include "FileServer.h"
#include "PathUtils.h"

#include <algorithm>
#include <filesystem>
#include <vector>

namespace {

bool isWithinPublicDir(const std::string& relativePath) {
    std::error_code ec;
    const std::filesystem::path base = std::filesystem::weakly_canonical("public", ec);
    if (ec) {
        return false;
    }
    const std::filesystem::path target = std::filesystem::weakly_canonical(relativePath, ec);
    if (ec) {
        return false;
    }

    auto baseIt = base.begin();
    auto targetIt = target.begin();
    for (; baseIt != base.end(); ++baseIt, ++targetIt) {
        if (targetIt == target.end() || *targetIt != *baseIt) {
            return false;
        }
    }
    return true;
}

std::string joinMethods(const std::vector<std::string>& methods) {
    std::string out;
    for (size_t i = 0; i < methods.size(); ++i) {
        if (i > 0) {
            out.append(", ");
        }
        out.append(methods[i]);
    }
    return out;
}

HttpResponse plainResponse(int code, const std::string& status, const std::string& body) {
    HttpResponse response;
    response.setStatus(code, status);
    response.setHeader("Content-Type", "text/plain");
    response.setBody(body);
    return response;
}

}

void Router::get(const std::string& path,
                 std::function<HttpResponse(const HttpRequest&)> handler) {
    routes["GET"][path] = std::move(handler);
}

void Router::post(const std::string& path,
                  std::function<HttpResponse(const HttpRequest&)> handler) {
    routes["POST"][path] = std::move(handler);
}

HttpResponse Router::route(const HttpRequest& request) {
    const std::string& path = request.getPath();
    const std::string& method = request.getMethod();

    if (!PathUtils::isSafe(path)) {
        return plainResponse(403, "Forbidden", "403 Forbidden");
    }

    if (const auto methodIt = routes.find(method); methodIt != routes.end()) {
        if (const auto pathIt = methodIt->second.find(path); pathIt != methodIt->second.end()) {
            return pathIt->second(request);
        }
    }

    if (method == "HEAD") {
        if (const auto getIt = routes.find("GET"); getIt != routes.end()) {
            if (const auto pathIt = getIt->second.find(path); pathIt != getIt->second.end()) {
                return pathIt->second(request);
            }
        }
    }

    std::vector<std::string> allowed;
    for (const auto& [m, table] : routes) {
        if (table.find(path) != table.end()) {
            allowed.push_back(m);
            if (m == "GET") {
                allowed.push_back("HEAD");
            }
        }
    }

    if (!allowed.empty()) {
        std::sort(allowed.begin(), allowed.end());
        allowed.erase(std::unique(allowed.begin(), allowed.end()), allowed.end());
        const std::string allowHeader = joinMethods(allowed);

        if (method == "OPTIONS") {
            HttpResponse response;
            response.setStatus(204, "No Content");
            response.setHeader("Allow", allowHeader + ", OPTIONS");
            return response;
        }

        HttpResponse response = plainResponse(405, "Method Not Allowed", "405 Method Not Allowed\n");
        response.setHeader("Allow", allowHeader);
        return response;
    }

    if (method != "GET" && method != "HEAD") {
        HttpResponse response = plainResponse(405, "Method Not Allowed", "405 Method Not Allowed\n");
        response.setHeader("Allow", "GET, HEAD");
        return response;
    }

    std::string filePath = "public";
    if (path == "/") {
        filePath.append("/index.html");
    } else if (path.front() == '/') {
        filePath.append(path);
    } else {
        filePath.push_back('/');
        filePath.append(path);
    }

    if (!isWithinPublicDir(filePath)) {
        return plainResponse(403, "Forbidden", "403 Forbidden");
    }

    return FileServer::serve(filePath);
}
