
#pragma once

// ─────────────────────────────────────────────
//  utils.h
//  Small free functions used everywhere.
//  Keep this file lean — one logical group only.
// ─────────────────────────────────────────────

#include <string>
#include <chrono>

namespace Utils {

    // Returns current Unix epoch time in milliseconds.
    long long now_ms();

    // Generates a monotonically increasing ID.
    // Not thread-safe — call only from dispatcher process.
    int next_id();

    // Trims leading and trailing whitespace from a string.
    std::string trim(const std::string& s);

    // Converts a string to lowercase.
    std::string to_lower(const std::string& s);

    // Returns true if a string starts with a given prefix.
    bool starts_with(const std::string& s, const std::string& prefix);

}
