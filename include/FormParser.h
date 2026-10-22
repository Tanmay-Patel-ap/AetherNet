#pragma once

#include <string>
#include <unordered_map>

class FormParser {
public:
    static std::unordered_map<std::string, std::string> parse(const std::string& body);
};

