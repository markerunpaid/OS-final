#include "utils.h"
#include <algorithm>
#include <atomic>
#include <cctype>

namespace Utils {

long long now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::system_clock::now().time_since_epoch())
        .count();
}

int next_id() {
    static std::atomic<int> counter{1};
    return counter.fetch_add(1, std::memory_order_relaxed);
}

std::string trim(const std::string& s) {
    const auto is_not_space = [](unsigned char ch) {
        return !std::isspace(ch);
    };

    const auto begin = std::find_if(s.begin(), s.end(), is_not_space);
    if (begin == s.end()) {
        return "";
    }

    const auto rbegin = std::find_if(s.rbegin(), s.rend(), is_not_space);
    const auto end = rbegin.base();
    return std::string(begin, end);
}

std::string to_lower(const std::string& s) {
    std::string lowered = s;
    std::transform(lowered.begin(), lowered.end(), lowered.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return lowered;
}

bool starts_with(const std::string& s, const std::string& prefix) {
    if (prefix.size() > s.size()) {
        return false;
    }
    return std::equal(prefix.begin(), prefix.end(), s.begin());
}

} // namespace Utils
