#pragma once

// ─────────────────────────────────────────────
//  task.h
//  A Task is created by the Dispatcher after
//  a Command passes validation.
//  It lives in the Scheduler queue until it
//  is sent to a Service.
// ─────────────────────────────────────────────

#include <string>
#include <vector>
#include "enums.h"

struct Task {
    int         task_id;           // Unique ID assigned by Dispatcher
    int         sender_user_id;    // Which user submitted this task
    int         target_service_id; // Which service will execute it

    std::string command_name;      // e.g. "factorial", "fibonacci"
    std::vector<std::string> args; // Parsed arguments, e.g. {"5"}

    int         priority;          // Higher = more urgent (default 0)
    TaskStatus  status;            // Current lifecycle state
    int         retry_count;       // How many times re-enqueued

    long long   created_at;        // Unix epoch ms
};
