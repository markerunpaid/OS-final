#pragma once

// ─────────────────────────────────────────────
//  service_node.h
//  Base class for all service processes.
//
//  Each concrete service (FactorialService, etc.)
//  inherits from ServiceNode and implements only
//  execute_task().  All IPC boilerplate lives here.
//
//  Lifecycle:
//    1. main.cpp forks a child process.
//    2. Child constructs ConcreteService(id, channel).
//    3. Child calls service.start() — blocks forever.
//    4. start() calls listen_for_tasks() in a loop.
//    5. On each task, execute_task() is called.
//    6. Result is sent back via send_result().
// ─────────────────────────────────────────────

#include <string>
#include "../ipc/pipe_channel.h"
#include "../common/task.h"
#include "../common/message.h"

class ServiceNode {
protected:
    int         service_id;
    PipeChannel* channel;    // Channel back to dispatcher
    bool        running;

    // ── Internal helpers ─────────────────────
    // Build and send a RESULT message to the dispatcher.
    void send_result(const Task& task, const std::string& result);

    // Build and send an ERROR message to the dispatcher.
    // error_msg will be forwarded to the originating user.
    void send_error(const Task& task, const std::string& error_msg);

public:
    ServiceNode(int id, PipeChannel* ch);
    virtual ~ServiceNode() = default;

    // ── Entry point ──────────────────────────
    // Blocking loop — call from child process main.
    virtual void start();

    // ── Task reception ───────────────────────
    // Reads one Task message from the channel.
    // Returns false if the channel closes.
    bool listen_for_tasks(Task& out_task);

    // ── Business logic ───────────────────────
    // Implemented by each concrete service.
    // Receives a fully validated Task.
    // Returns a result string (e.g. "120") or throws on failure.
    virtual std::string execute_task(const Task& task) = 0;

    // ── Shutdown ─────────────────────────────
    void stop();
};
