#pragma once

// ─────────────────────────────────────────────
//  message.h
//  The universal unit of communication.
//  Every byte that travels between processes
//  must be wrapped in a Message.
// ─────────────────────────────────────────────

#include <string>
#include "enums.h"

struct Message {
    int         message_id;   // Unique monotonic ID (set by sender)
    int         from_id;      // Node ID of sender
    int         to_id;        // Node ID of recipient
    MessageType type;         // What kind of message this is
    std::string payload;      // Serialized content (Task, result string, etc.)
    long long   timestamp;    // Unix epoch ms at time of creation

    // ── Helpers ──────────────────────────────
    // Returns a human-readable one-liner for logging.
    // e.g. "[MSG 7] user1→dispatcher COMMAND @ 1712000000"
    std::string to_log_string() const;
};

// ── Node ID constants ────────────────────────
// Reserve well-known IDs so every module agrees.
// Services and users get IDs assigned at startup.
namespace NodeID {
    constexpr int DISPATCHER = 0;

    // Users:   1 – 99
    // Services: 100 – 199
    // Add more ranges here as needed.
    constexpr int USER_BASE    = 1;
    constexpr int SERVICE_BASE = 100;
}
