#pragma once

// ─────────────────────────────────────────────
//  dispatcher.h
//  The central process.  Owns all policy objects
//  and routes every message in the system.
//
//  IMPORTANT DESIGN RULES:
//  - Dispatcher never executes business logic.
//  - Dispatcher never contacts a user directly
//    for any reason other than delivering a result
//    or an error.
//  - All routing decisions go through GraphManager.
//  - All permission decisions go through PermissionManager.
// ─────────────────────────────────────────────

#include <unordered_map>
#include <string>

#include "../graph/graph_manager.h"
#include "../auth/permission_manager.h"
#include "../registry/service_registry.h"
#include "../scheduler/scheduler.h"
#include "../ipc/pipe_channel.h"
#include "../common/command.h"  //parsing
#include "../common/task.h"
#include "../common/message.h"
#include "../storage/logger.h"

class Dispatcher {
private:
    // ── Policy objects ───────────────────────
    GraphManager      graph;
    PermissionManager permissions;
    ServiceRegistry   registry;
    Scheduler         scheduler;

    // ── IPC channels ─────────────────────────
    // One channel per user process.
    // Key: user_id, Value: channel to that user.   (user & dispatcher)
    std::unordered_map<int, PipeChannel*> user_channels;

    // One channel per service process.
    // Key: service_id, Value: channel to that service. (service & dispatcher)
    std::unordered_map<int, PipeChannel*> service_channels;

    // ── Internal helpers ─────────────────────
    // Assign a new unique task ID (monotonic counter).
    int next_task_id();

    // Send a plain text error string back to a user.
    void send_error_to_user(int user_id, const std::string& error_msg);

public:
    // ── Setup ────────────────────────────────
    // Register a user channel after forking.
    void add_user_channel(int user_id, PipeChannel* ch);

    // Register a service channel after forking.
    void add_service_channel(int service_id, PipeChannel* ch);

    // Seed the graph and permissions before start().
    // Call these from main.cpp with your initial config.
    void init_graph(const std::vector<std::pair<int,int>>& edges);
    void init_permissions(int user_id,
                          const std::vector<std::string>& commands);
    void register_service(int service_id,
                          const std::unordered_set<std::string>& commands);

    // ── Main loop ────────────────────────────
    // Blocking loop: reads from all channels, dispatches messages.
    // Uses select() or a round-robin poll over all fds.
    void start();

    // ── Message entry point ──────────────────
    // Classifies a message by type and calls the right handler.
    void receive_message(const Message& msg);

    // ── Command pipeline ─────────────────────
    // Step 1: parse raw text from msg.payload into a Command.
    Command parse_command(const Message& msg);

    // Step 2: check auth + graph + service availability.
    // Writes a descriptive error into `error_out` on failure.
    bool validate_command(int user_id, const Command& cmd,
                          std::string& error_out);

    // Step 3: look up which service handles this command.
    // Returns -1 on failure.
    int resolve_service(const std::string& command_name);

    // Step 4: build a Task from a validated Command.
    Task create_task(int user_id, int service_id, const Command& cmd);

    // Step 5: push Task into the scheduler.
    void submit_task(const Task& task);

    // Step 6: pop from scheduler and send to service.
    // With per-service queues, automatically picks a service that has pending tasks
    // and sends it the next task. Returns true if a task was dispatched, false if
    // no service has pending work.
    bool dispatch_next_task();

    // ── Result handling ──────────────────────
    // Called when a service sends back a RESULT message.
    void handle_result(const Message& msg);

    // Send the result string back to the originating user.
    void forward_result(int user_id, int task_id,
                        const std::string& result);

    // ── Graph updates ────────────────────────
    // Called when a user with admin rights sends GRAPH_UPDATE.
    // payload format: "ADD from to" or "REMOVE from to"
    void handle_graph_update(const Message& msg);

    // Called when a user with admin rights sends PERMISSION_UPDATE.
    // payload format: "ALLOW user_id command" or "DENY user_id command"
    void handle_permission_update(const Message& msg);

    // ── Error handling ───────────────────────
    // Called when a service reports an error.
    void handle_error(const Message& msg);

    // Called when a service channel goes silent / broken pipe.
    void handle_service_failure(int service_id);
};
