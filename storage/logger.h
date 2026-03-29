#pragma once

// ─────────────────────────────────────────────
//  logger.h
//  Append-only event log shared across all modules.
//
//  Usage:
//    Logger::log_event("Task 7 dispatched to service 100");
//    Logger::log_error("Pipe broken to service 101");
//    Logger::log_task(task, "QUEUED");
//
//  Output format:
//    [2024-04-02 14:05:01.342] [EVENT] Task 7 dispatched to service 100
//    [2024-04-02 14:05:01.350] [ERROR] Pipe broken to service 101
//    [2024-04-02 14:05:01.351] [TASK ] task_id=7 status=QUEUED cmd=factorial
//
//  Writes to both stdout and a log file if set_log_file() was called.
// ─────────────────────────────────────────────

#include <string>
#include "../common/task.h"

class Logger {
private:
    static std::string log_file_path;

    // Internal: write a formatted line to stdout + file.
    static void write(const std::string& level, const std::string& msg);

    // Returns "[YYYY-MM-DD HH:MM:SS.mmm]" string.
    static std::string timestamp();

public:
    // Set once at startup — subsequent calls append to the file.
    static void set_log_file(const std::string& filename);

    // General informational event.
    static void log_event(const std::string& msg);

    // Error or warning condition.
    static void log_error(const std::string& msg);

    // Task lifecycle change (QUEUED, DISPATCHED, COMPLETED, etc.)
    static void log_task(const Task& task, const std::string& status_label);

    // Graph mutation (edge added / removed).
    static void log_graph(const std::string& action, int from, int to);

    // Permission decision (allowed / denied).
    static void log_auth(int user_id, const std::string& command,
                         bool allowed);

    // Flush and close the log file (call on shutdown).
    static void close();
};
