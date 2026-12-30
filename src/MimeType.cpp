#include "MimeType.h"

#include <algorithm>
#include <cctype>
#include <string_view>
#include <unordered_map>

std::string MimeType::get(const std::string& path) {
    static const std::unordered_map<std::string_view, const char*> kTypes = {
        {".html", "text/html"},
        {".css", "text/css"},
        {".js", "application/javascript"},
        {".png", "image/png"},
        {".jpg", "image/jpeg"},
        {".jpeg", "image/jpeg"},
        {".svg", "image/svg+xml"},
        {".ico", "image/x-icon"},
        {".json", "application/json"},
        {".txt", "text/plain"}
    };

    const size_t dot = path.find_last_of('.');
    if (dot == std::string::npos) {
        return "application/octet-stream";
    }

    std::string ext = path.substr(dot);
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });

    const auto it = kTypes.find(ext);
    return (it != kTypes.end()) ? it->second : "application/octet-stream";
}
