#include "PathUtils.h"

bool PathUtils::isSafe(const std::string& path) {
    if (path.find("..") != std::string::npos) {
        return false;
    }

    if (path.find('\\') != std::string::npos) {
        return false;
    }

    return true;
}

