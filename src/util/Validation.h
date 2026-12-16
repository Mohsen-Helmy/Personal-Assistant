#pragma once
#include <cctype>
#include <string>

// Shared input rules, used by both registration and profile editing.
namespace validation {
inline bool isEnglishAscii(const std::string& s) {
    for (unsigned char c : s) if (c > 0x7F) return false;
    return true;
}
inline std::string trim(const std::string& s) {
    const char* ws = " \t\r\n\f\v";
    const auto first = s.find_first_not_of(ws);
    if (first == std::string::npos) return "";
    return s.substr(first, s.find_last_not_of(ws) - first + 1);
}
inline std::string normalizeEmail(const std::string& email) {
    std::string e = trim(email);
    for (char& c : e) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return e;
}
inline bool validEmail(const std::string& e) {
    if (!isEnglishAscii(e)) return false;
    const auto at = e.find('@');
    if (at == std::string::npos || at == 0 || e.find('@', at + 1) != std::string::npos) return false;
    for (unsigned char c : e) if (std::isspace(c)) return false;
    const std::string domain = e.substr(at + 1);
    return domain.find('.') != std::string::npos && domain.front() != '.' &&
           domain.back() != '.' && domain.find("..") == std::string::npos;
}
inline bool validPassword(const std::string& p) {
    if (!isEnglishAscii(p)) return false;
    bool letter = false, digit = false;
    for (unsigned char c : p) {
        letter = letter || std::isalpha(c);
        digit = digit || std::isdigit(c);
    }
    return p.size() >= 8 && letter && digit;
}
inline bool validCurrency(const std::string& c) {
    if (!isEnglishAscii(c)) return false;
    if (c.size() != 3) return false;
    for (unsigned char ch : c) if (!std::isalpha(ch)) return false;
    return true;
}
}
