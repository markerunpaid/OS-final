#pragma once

// ─────────────────────────────────────────────
//  user_node.h
//  One instance runs per user child process.
//
//  The user only ever speaks to the dispatcher —
//  never directly to services.
//
//  Normal flow:
//    1. User types "/factorial 5" into stdin.
//    2. send_command() wraps it in a COMMAND Message
//       and sends it over the pipe to the dispatcher.
//    3. receive_response() blocks until a RESULT or
//       ERROR Message arrives from the dispatcher.
//    4. display_message() prints the result.
//
//  Graph update flow (admin user only):
//    1. User types "/graph add 0 101"
//    2. send_graph_update() wraps it in GRAPH_UPDATE
//       and sends to dispatcher.
// ─────────────────────────────────────────────

#include <string>
#include "../ipc/pipe_channel.h"
#include "../common/message.h"

class UserNode {
private:
    int          user_id;
    PipeChannel* channel;    // Pipe to/from dispatcher
    bool         running;
    bool         is_admin;   // Can send GRAPH_UPDATE messages

    // Build a base Message with common fields pre-filled.
    Message make_message(MessageType type, const std::string& payload) const;

public:
    UserNode(int id, PipeChannel* ch, bool admin = false);

    // ── Entry point ──────────────────────────
    // Blocking loop: read stdin → send → receive → print.
    void start();

    // ── Outgoing ─────────────────────────────
    // Wrap raw input in a COMMAND message and send.
    void send_command(const std::string& input);

    // Send a GRAPH_UPDATE message (admin only).
    // input format: "add 0 101" or "remove 0 102"
    void send_graph_update(const std::string& input);

    // Send a PERMISSION_UPDATE message (admin only).
    // input format: "allow 2 factorial" or "deny 2 prime"
    void send_permission_update(const std::string& input);

    // ── Incoming ─────────────────────────────
    // Block until a message arrives from the dispatcher.
    // Returns false if the channel closes.
    bool receive_response();

    // ── Display ──────────────────────────────
    // Print a result or error to stdout in a user-friendly format.
    void display_message(const std::string& msg);

    // ── Shutdown ─────────────────────────────
    void stop();
};
