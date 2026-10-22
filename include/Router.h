#pragma once

#include <unordered_map>
#include <functional>
#include <string>

#include "HttpRequest.h"
#include "HttpResponse.h"

class Router {
private:
    std::unordered_map<std::string,
        std::unordered_map<std::string,
            std::function<HttpResponse(const HttpRequest&)>>> routes;

public:
    void get(const std::string& path, std::function<HttpResponse(const HttpRequest&)> handler);
    void post(const std::string& path, std::function<HttpResponse(const HttpRequest&)> handler);
    HttpResponse route(const HttpRequest& request);
};

