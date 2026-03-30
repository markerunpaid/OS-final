#include "serializer.h"
#include "enums.h"
#include <sstream>

namespace {

std::string escape_field(const std::string& input, char sep) {
    std::string escaped;
    escaped.reserve(input.size());

    for (char ch : input) {
        if (ch == '\\' || ch == sep) {
            escaped.push_back('\\');
        }
        escaped.push_back(ch);
    }

    return escaped;
}

std::string unescape_field(const std::string& input) {
    std::string unescaped;
    unescaped.reserve(input.size());

    bool escaped = false;
    for (char ch : input) {
        if (escaped) {
            unescaped.push_back(ch);
            escaped = false;
            continue;
        }
        if (ch == '\\') {
            escaped = true;
            continue;
        }
        unescaped.push_back(ch);
    }

    if (escaped) {
        unescaped.push_back('\\');
    }

    return unescaped;
}

} // namespace

std::string Serializer::serialize_message(const Message& msg) {
    std::ostringstream out;
    out << msg.message_id << '|'
        << msg.from_id << '|'
        << msg.to_id << '|'
        << static_cast<int>(msg.type) << '|'
        << escape_field(msg.payload, '|') << '|'
        << msg.timestamp;
    return out.str();
}

Message Serializer::deserialize_message(const std::string& data) {
    Message msg{};
    const auto parts = split(data, '|');
    if (parts.size() != 6) {
        return msg;
    }

    msg.message_id = std::stoi(parts[0]);
    msg.from_id = std::stoi(parts[1]);
    msg.to_id = std::stoi(parts[2]);
    msg.type = static_cast<MessageType>(std::stoi(parts[3]));
    msg.payload = parts[4];
    msg.timestamp = std::stoll(parts[5]);
    return msg;
}

std::string Serializer::serialize_task(const Task& task) {
    std::ostringstream out;
    out << task.task_id << '|'
        << task.sender_user_id << '|'
        << task.target_service_id << '|'
        << escape_field(task.command_name, '|') << '|'
        << join(task.args, ',') << '|'
        << task.priority << '|'
        << static_cast<int>(task.status) << '|'
        << task.retry_count << '|'
        << task.created_at;
    return out.str();
}

Task Serializer::deserialize_task(const std::string& data) {
    Task task{};
    const auto parts = split(data, '|');
    if (parts.size() != 9) {
        return task;
    }

    task.task_id = std::stoi(parts[0]);
    task.sender_user_id = std::stoi(parts[1]);
    task.target_service_id = std::stoi(parts[2]);
    task.command_name = parts[3];
    task.args = split(parts[4], ',');
    task.priority = std::stoi(parts[5]);
    task.status = static_cast<TaskStatus>(std::stoi(parts[6]));
    task.retry_count = std::stoi(parts[7]);
    task.created_at = std::stoll(parts[8]);
    return task;
}

std::string Serializer::join(const std::vector<std::string>& parts, char sep) {
    std::ostringstream out;
    for (size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) {
            out << sep;
        }
        out << escape_field(parts[i], sep);
    }
    return out.str();
}

std::vector<std::string> Serializer::split(const std::string& s, char sep) {
    std::vector<std::string> tokens;
    std::string current;
    bool escaped = false;

    for (char ch : s) {
        if (escaped) {
            current.push_back(ch);
            escaped = false;
            continue;
        }

        if (ch == '\\') {
            escaped = true;
            continue;
        }

        if (ch == sep) {
            tokens.push_back(unescape_field(current));
            current.clear();
            continue;
        }

        current.push_back(ch);
    }

    if (escaped) {
        current.push_back('\\');
    }
    tokens.push_back(unescape_field(current));

    return tokens;
}
