#pragma once

// ─────────────────────────────────────────────
//  serializer.h
//  Converts Message and Task structs to/from
//  plain strings suitable for pipe transport.
//
//  Wire format (pipe-delimited):
//    Message: "msg_id|from|to|type_int|payload|timestamp"
//    Task:    "task_id|user_id|svc_id|cmd|args_csv|priority|status_int|retries|created_at"
//
//  The payload field in a TASK message contains
//  a serialized Task string.
// ─────────────────────────────────────────────

#include <string>
#include "message.h"
#include "task.h"

class Serializer {
public:
    // ── Message ──────────────────────────────
    static std::string serialize_message(const Message& msg);
    static Message     deserialize_message(const std::string& data);

    // ── Task ─────────────────────────────────
    static std::string serialize_task(const Task& task);
    static Task        deserialize_task(const std::string& data);

    // ── Utilities ────────────────────────────
    // Join a vector of strings with a separator.
    // Used internally; exposed for testing.
    static std::string join(const std::vector<std::string>& parts,
                            char sep = ',');

    // Split a string by separator.
    static std::vector<std::string> split(const std::string& s,
                                          char sep = ',');
};
