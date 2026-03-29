#include "dispatcher.h"
#include "../common/serializer.h"
#include "../common/utils.h"
#include <sys/select.h>
#include <algorithm>
#include <iostream>

// ─────────────────────────────────────────────
//  dispatcher.cpp  —  implementation stubs
// ─────────────────────────────────────────────

// ── Setup ────────────────────────────────────

void Dispatcher::add_user_channel(int user_id, PipeChannel* ch) {
    // TODO: user_channels[user_id] = ch
}

void Dispatcher::add_service_channel(int service_id, PipeChannel* ch) {
    // TODO: service_channels[service_id] = ch
}

void Dispatcher::init_graph(const std::vector<std::pair<int,int>>& edges) {
    // TODO: for each (from, to) pair, call graph.add_edge(from, to)
}

void Dispatcher::init_permissions(int user_id,
                                  const std::vector<std::string>& commands) {
    // TODO: call permissions.allow_many(user_id, commands)
}

void Dispatcher::register_service(
        int service_id,
        const std::unordered_set<std::string>& commands) {
    // TODO: call registry.register_service(service_id, commands)
}

// ── Internal ─────────────────────────────────

int Dispatcher::next_task_id() {
    // TODO: return Utils::next_id() or a local static counter
    return 0;
}

void Dispatcher::send_error_to_user(int user_id, const std::string& error_msg) {
    // TODO:
    // 1. Build an ERROR Message (from_id=0, to_id=user_id, payload=error_msg).
    // 2. Look up user_channels[user_id] and call send_message().
    // 3. Logger::log_error(...)
}

// ── Main loop ────────────────────────────────

void Dispatcher::start() {
    // TODO: event loop using select() over all channel fds.
    //
    // Outline:
    //   while (true) {
    //     Build fd_set from user_channels + service_channels read fds.
    //     Call select().
    //     For each fd that is ready:
    //       Call ch->receive_message(msg).
    //       Call receive_message(msg).
    //     After processing incoming messages, call dispatch_next_task()
    //     to drain the scheduler queue.
    //   }
    //
    // Tip: keep a map<int, int> fd_to_node_id so you know which node
    // each ready fd belongs to.
}

// ── Message routing ──────────────────────────

void Dispatcher::receive_message(const Message& msg) {
    // TODO: switch on msg.type
    //   COMMAND     → parse_command → validate → create_task → submit_task
    //   RESULT      → handle_result
    //   ERROR       → handle_error
    //   GRAPH_UPDATE→ handle_graph_update
    //   HEARTBEAT   → registry.set_alive(msg.from_id, true)
    //   default     → Logger::log_error("Unknown message type")
}

// ── Command pipeline ─────────────────────────

Command Dispatcher::parse_command(const Message& msg) {
    // TODO: return Command::parse(msg.payload)
    return Command::parse("");
}

bool Dispatcher::validate_command(int user_id, const Command& cmd,
                                  std::string& error_out) {
    // TODO (in order — short-circuit on first failure):
    // 1. If !cmd.valid           → error_out = "Malformed command: " + cmd.raw_text
    // 2. If !graph.can_send(user_id, NodeID::DISPATCHER)
    //                            → error_out = "No graph edge from user"
    // 3. If !permissions.can_execute(user_id, cmd.name)
    //                            → error_out = "Permission denied: " + cmd.name
    // 4. int svc = registry.find_service_for_command(cmd.name)
    //    If svc == -1            → error_out = "Unknown command: " + cmd.name
    // 5. If !registry.is_service_alive(svc)
    //                            → error_out = "Service unavailable: " + cmd.name
    // 6. If !graph.can_send(NodeID::DISPATCHER, svc)
    //                            → error_out = "No graph edge to service"
    // 7. Return true (all checks passed).
    Logger::log_auth(user_id, cmd.name, false);
    error_out = "Not implemented";
    return false;
}

int Dispatcher::resolve_service(const std::string& command_name) {
    // TODO: return registry.find_service_for_command(command_name)
    return -1;
}

Task Dispatcher::create_task(int user_id, int service_id,
                             const Command& cmd) {
    // TODO: fill every field of a Task struct and return it.
    // status = TaskStatus::QUEUED
    // task_id = next_task_id()
    // created_at = Utils::now_ms()
    Task t;
    return t;
}

void Dispatcher::submit_task(const Task& task) {
    // TODO:
    // 1. scheduler.push(task)
    // 2. Logger::log_task(task, "QUEUED")
}

void Dispatcher::dispatch_next_task(int service_id) {
    // TODO: while (!scheduler.empty())
    //   Task t = scheduler.pop()
    //   t.status = TaskStatus::DISPATCHED
    //   Build a TASK Message: payload = Serializer::serialize_task(t)
    //   service_channels[t.target_service_id]->send_message(msg)
    //   Logger::log_task(t, "DISPATCHED")
}

// ── Result handling ──────────────────────────

void Dispatcher::handle_result(const Message& msg) {
    // TODO:
    // The payload of a RESULT message is:
    //   "task_id|user_id|result_string"
    // 1. Split msg.payload on '|' to extract task_id, user_id, result_string.
    // 2. Call forward_result(user_id, task_id, result_string).
    // 3. Logger::log_event(...)
}

void Dispatcher::forward_result(int user_id, int task_id,
                                const std::string& result) {
    // TODO:
    // 1. Build a RESULT Message (from_id=0, to_id=user_id).
    //    payload = std::to_string(task_id) + "|" + result
    // 2. user_channels[user_id]->send_message(msg)
}

// ── Graph updates ────────────────────────────

void Dispatcher::handle_graph_update(const Message& msg) {
    // TODO:
    // payload format: "ADD from to" or "REMOVE from to"
    // 1. Parse the payload.
    // 2. Call graph.add_edge() or graph.remove_edge().
    // 3. Logger::log_graph(action, from, to).
    // 4. Send a CONTROL reply to the requesting user confirming the change.
    //
    // Security: only honour this if msg.from_id is a known admin user.
    // For now, user with ID 1 is the admin. Harden later.
}

// ── Error / failure handling ─────────────────

void Dispatcher::handle_error(const Message& msg) {
    // TODO:
    // payload format: "task_id|user_id|error_message"
    // 1. Parse payload.
    // 2. Forward the error string to the user via send_error_to_user().
    // 3. Logger::log_error(...)
}

void Dispatcher::handle_service_failure(int service_id) {
    // TODO:
    // 1. registry.set_alive(service_id, false)
    // 2. Logger::log_error("Service " + std::to_string(service_id) + " failed")
    // 3. For every DISPATCHED task that targeted service_id,
    //    send an error back to its originating user.
    //    (You'll need a map<task_id, Task> of in-flight tasks for this.)
}
