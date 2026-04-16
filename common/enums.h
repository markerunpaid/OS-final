#pragma once

// ─────────────────────────────────────────────
//  enums.h
//  Shared enumerations used across all modules.
//  Do NOT add logic here — only enums.
// ─────────────────────────────────────────────

enum class MessageType {
    COMMAND,        // Raw text command from user → dispatcher
    TASK,           // Structured task from dispatcher → service
    RESULT,         // Result from service → dispatcher → user
    ERROR,          // Error from any node
    CONTROL,        // System-level control (shutdown, status, etc.)
    GRAPH_UPDATE,   // Add/remove edge request
    PERMISSION_UPDATE, // Admin allow/deny command permissions for a user
    HEARTBEAT       // Liveness ping
};

enum class TaskStatus {
    QUEUED,         // Waiting in scheduler queue
    DISPATCHED,     // Sent to service, awaiting acknowledgment
    RUNNING,        // Service confirmed it is executing
    COMPLETED,      // Service returned a result
    FAILED,         // Service returned an error
    REJECTED,       // Dispatcher denied the task (auth/graph fail)
    RETRIED         // Was re-enqueued after a transient failure
};

enum class NodeType {
    USER,
    SERVICE,
    DISPATCHER
};
