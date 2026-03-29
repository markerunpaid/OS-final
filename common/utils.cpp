#include "utils.h"
#include <algorithm>
#include <atomic>
#include <cctype>

namespace Utils {

long long now_ms() {
    // TODO: return current time as Unix epoch milliseconds
    // Hint: use std::chrono::system_clock::now()
    return 0;
}

int next_id() {
    // TODO: increment and return a static atomic counter
    static std::atomic<int> counter{1};
    return 0;
}

std::string trim(const std::string& s) {
    // TODO: remove leading and trailing whitespace
    return s;
}

std::string to_lower(const std::string& s) {
    // TODO: return lowercase copy of s
    return s;
}

bool starts_with(const std::string& s, const std::string& prefix) {
    // TODO: return true if s begins with prefix
    return false;
}

} // namespace Utils
