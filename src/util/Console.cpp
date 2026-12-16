#include "Console.h"
#include <iostream>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {
std::string readStream() {
    std::string value;
    if (!std::getline(std::cin, value)) throw InputClosed();
    if (!value.empty() && value.back() == '\r') value.pop_back();
    return value;
}

std::string read(bool hidden) {
    std::cout.flush();
    HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    if (!GetConsoleMode(in, &mode)) return readStream(); // redirected input
    if (hidden) SetConsoleMode(in, mode & ~ENABLE_ECHO_INPUT);
    // Read console input as UTF-16 and convert it to UTF-8.
    std::wstring wide;
    wchar_t ch = 0;
    DWORD count = 0;
    bool ok = true;
    while ((ok = ReadConsoleW(in, &ch, 1, &count, nullptr) && count == 1) && ch != L'\n') {
        if (ch != L'\r') wide += ch;
    }
    if (hidden) { SetConsoleMode(in, mode); std::cout << '\n'; }
    if (!ok || (!wide.empty() && wide.front() == 26)) throw InputClosed(); // Ctrl+Z
    if (wide.empty()) return "";
    const int size = WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(), nullptr, 0, nullptr, nullptr);
    std::string out(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(), &out[0], size, nullptr, nullptr);
    return out;
}
}

namespace console {
void init() { SetConsoleOutputCP(CP_UTF8); }
std::string readLine(const std::string& prompt) { std::cout << prompt; return read(false); }
std::string readPassword(const std::string& prompt) { std::cout << prompt; return read(true); }
}
