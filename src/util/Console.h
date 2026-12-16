#pragma once
#include <stdexcept>
#include <string>

// Thrown when standard input is closed, so the program can exit cleanly.
struct InputClosed : std::runtime_error {
    InputClosed() : std::runtime_error("input closed") {}
};

namespace console {
void init();
std::string readLine(const std::string& prompt);
std::string readPassword(const std::string& prompt); // input is not echoed
}
