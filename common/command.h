#pragma once

// ─────────────────────────────────────────────
//  command.h
//  Sits between raw user input and Task creation.
//  parse() converts a raw string into a Command.
//  The Dispatcher uses Command to drive routing.
// ─────────────────────────────────────────────

#include <string>
#include <vector>

struct Command {
    std::string              raw_text;  // Original input, e.g. "/factorial 5"
    std::string              name;      // Lowercase command, e.g. "factorial"
    std::vector<std::string> args;      // Tokenised arguments, e.g. {"5"}
    bool                     valid;     // False if parsing failed

    // ── Factory ──────────────────────────────
    // Parses "/command arg1 arg2" into a Command.
    // Sets valid=false if input is empty or malformed.
    // Leading slash is stripped from name.
    static Command parse(const std::string& input);

    // ── Helpers ──────────────────────────────
    // Returns "factorial(5)" style string for logging.
    std::string to_log_string() const;
};
