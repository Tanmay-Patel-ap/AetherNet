#pragma once

#include <string>

#include "HttpResponse.h"

class FileServer {
public:
    static HttpResponse serve(const std::string& path);
};

