#include "command.h"
#include "utils.h"
#include <sstream>

Command Command::parse(const std::string& input) {
    Command cmd;
    cmd.raw_text = input;
    cmd.valid    = false;

    // TODO:
    // 1. Trim whitespace from input.
    // 2. Check input starts with '/'. If not, set valid=false and return.
    // 3. Strip the leading '/'.
    // 4. Tokenise on spaces: first token → cmd.name (lowercase),
    //    remaining tokens → cmd.args.
    // 5. If cmd.name is empty after stripping, set valid=false and return.
    // 6. Otherwise set valid=true.

    return cmd;
}

std::string Command::to_log_string() const {
    // TODO: return e.g. "factorial(5)" or "INVALID(raw_text)"
    return "";
}
