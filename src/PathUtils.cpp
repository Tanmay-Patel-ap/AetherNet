#include "PathUtils.h"

#include <string_view>

namespace {

int hexDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

bool hasUnsafeChars(std::string_view s) {
    if (s.find("..") != std::string_view::npos || s.find('\\') != std::string_view::npos) {
        return true;
    }
    for (unsigned char c : s) {
        if (c == '\0' || c < 0x20 || c == 0x7f) {
            return true;
        }
    }
    return false;
}

bool decodePercent(std::string_view input, std::string& out) {
    out.clear();
    out.reserve(input.size());

    for (size_t i = 0; i < input.size(); ++i) {
        if (input[i] != '%') {
            out.push_back(input[i]);
            continue;
        }
        if (i + 2 >= input.size()) {
            return false;
        }
        const int hi = hexDigit(input[i + 1]);
        const int lo = hexDigit(input[i + 2]);
        if (hi < 0 || lo < 0) {
            return false;
        }
        out.push_back(static_cast<char>((hi << 4) | lo));
        i += 2;
    }
    return true;
}

}

bool PathUtils::isSafe(const std::string& path) {
    if (path.empty() || hasUnsafeChars(path)) {
        return false;
    }
    if (path.find('%') == std::string::npos) {
        return true;
    }

    std::string current = path;
    std::string decoded;
    for (int pass = 0; pass < 2; ++pass) {
        if (!decodePercent(current, decoded) || hasUnsafeChars(decoded)) {
            return false;
        }
        if (decoded == current) {
            return true;
        }
        current.swap(decoded);
        if (current.find('%') == std::string::npos) {
            return true;
        }
    }
    return true;
}
