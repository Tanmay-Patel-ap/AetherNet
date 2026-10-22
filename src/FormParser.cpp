#include "FormParser.h"

#include <sstream>

std::unordered_map<std::string, std::string> FormParser::parse(const std::string& body) {
    std::unordered_map<std::string, std::string> form;

    std::stringstream ss(body);
    std::string pair;

    while (std::getline(ss, pair, '&')) {
        size_t pos = pair.find('=');

        if (pos == std::string::npos) {
            continue;
        }

        std::string key = pair.substr(0, pos);
        std::string value = pair.substr(pos + 1);

        form[key] = value;
    }

    return form;
}

