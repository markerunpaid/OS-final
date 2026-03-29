#include "serializer.h"
#include "enums.h"
#include <sstream>

// ─────────────────────────────────────────────
//  Wire format reminder:
//  Message: msg_id|from|to|type_int|payload|timestamp
//  Task:    task_id|user_id|svc_id|cmd|args_csv|priority|status_int|retries|created_at
//
//  Use '|' as the top-level separator.
//  Use ',' inside the args field (args_csv).
//  Escape any literal '|' in payload before sending.
// ─────────────────────────────────────────────

std::string Serializer::serialize_message(const Message& msg) {
    // TODO: build and return pipe-delimited string
    // Fields: msg.message_id | msg.from_id | msg.to_id |
    //         (int)msg.type  | msg.payload | msg.timestamp
    return "";
}

Message Serializer::deserialize_message(const std::string& data) {
    // TODO: split data on '|', parse fields back into a Message
    // Cast the integer back to MessageType with static_cast<MessageType>(n)
    Message msg;
    return msg;
}

std::string Serializer::serialize_task(const Task& task) {
    // TODO: build pipe-delimited string for a Task
    // For args, join with ',' using Serializer::join()
    return "";
}

Task Serializer::deserialize_task(const std::string& data) {
    // TODO: split on '|', then split args field on ','
    Task t;
    return t;
}

std::string Serializer::join(const std::vector<std::string>& parts, char sep) {
    // TODO: join parts into a single string separated by sep
    return "";
}

std::vector<std::string> Serializer::split(const std::string& s, char sep) {
    // TODO: tokenise s on sep and return vector of tokens
    return {};
}
