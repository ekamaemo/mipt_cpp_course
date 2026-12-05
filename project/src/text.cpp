#include "text.h"
#include <algorithm>
#include <string>

namespace nano_edr {
namespace {

// Понижение одного символа (безопасно для любых char).
inline unsigned char LowerAscii(unsigned char c) noexcept {
    return (c >= 'A' && c <= 'Z') ? static_cast<unsigned char>(c + 32) : c;
}

// Сравнение двух символов без учёта регистра.
inline bool CharEqIgnoreCase(char a, char b) noexcept {
    return LowerAscii(static_cast<unsigned char>(a)) ==
           LowerAscii(static_cast<unsigned char>(b));
}
}  // namespace

bool EqualsIgnoreCase(const std::string& line_a, const std::string& line_b) {
    return std::ranges::equal(line_a, line_b,
                              [](char a, char b) { return CharEqIgnoreCase(a, b); });
}

bool EndsWithIgnoreCase(const std::string& line, const std::string& suffix) {
    if (suffix.size() > line.size()) {
        return false;
    }
    return std::equal(suffix.rbegin(), suffix.rend(), line.rbegin(),
                      [](char a, char b) { return CharEqIgnoreCase(a, b); });
}

bool ContainsIgnoreCase(const std::string& line, const std::string& needle) {
    if (needle.empty()) {
        return true;
    }
    if (needle.size() > line.size()) {
        return false;
    }
    return !std::ranges::search(line, needle, [](char a, char b) { return CharEqIgnoreCase(a, b); }).empty();
}

bool StartsWithIgnoreCase(const std::string &line, const std::string &prefix){
    if (line.size() < prefix.size()){
        return false;
    }
    const std::string pref_line = line.substr(0, prefix.size());
    return EqualsIgnoreCase(pref_line, prefix);
}

}  // namespace nano_edr