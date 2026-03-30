#include "command.h"
#include "utils.h"
#include <sstream>

Command Command::parse(const std::string& input) {
    Command cmd;
    cmd.raw_text = input;
    cmd.valid    = false;

    const std::string trimmed = Utils::trim(input);
    if (trimmed.empty() || trimmed[0] != '/') {
        return cmd;  //false command
    }

    const std::string body = Utils::trim(trimmed.substr(1));
    if (body.empty()) {
        return cmd; //false
    }

    //iss is just like cin, it the input is replaced by a value that we pass to it
    std::istringstream iss(body);
    std::string token;
    if (!(iss >> token)) {
        return cmd;
    }

    cmd.name = Utils::to_lower(token);

    //word by word into args(vector of strings)
    while (iss >> token) {
        cmd.args.push_back(token);
    }

    cmd.valid = !cmd.name.empty();

    return cmd;
}

std::string Command::to_log_string() const {
    if (!valid) {
        return "INVALID(" + raw_text + ")";
    }

    std::string out = name + "(";
    for (size_t i = 0; i < args.size(); ++i) {
        if (i > 0) {
            out += ",";
        }
        out += args[i];
    }
    out += ")";
    return out;
}
