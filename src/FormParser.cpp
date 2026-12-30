#include "FormParser.h"

#include <string_view>

namespace {

int hexDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

std::string urlDecode(std::string_view input) {
    std::string out;
    out.reserve(input.size());

    for (size_t i = 0; i < input.size(); ++i) {
        if (input[i] == '+') {
            out.push_back(' ');
        } else if (input[i] == '%' && i + 2 < input.size()) {
            const int hi = hexDigit(input[i + 1]);
            const int lo = hexDigit(input[i + 2]);
            if (hi >= 0 && lo >= 0) {
                out.push_back(static_cast<char>((hi << 4) | lo));
                i += 2;
            } else {
                out.push_back(input[i]);
            }
        } else {
            out.push_back(input[i]);
        }
    }

    return out;
}

}

std::unordered_map<std::string, std::string> FormParser::parse(const std::string& body) {
    std::unordered_map<std::string, std::string> form;
    std::string_view remaining(body);

    while (!remaining.empty()) {
        const size_t amp = remaining.find('&');
        const std::string_view pair = (amp == std::string_view::npos) ? remaining : remaining.substr(0, amp);
        const size_t eq = pair.find('=');

        if (eq != std::string_view::npos) {
            form.insert_or_assign(urlDecode(pair.substr(0, eq)), urlDecode(pair.substr(eq + 1)));
        }

        if (amp == std::string_view::npos) {
            break;
        }
        remaining.remove_prefix(amp + 1);
    }

    return form;
}
