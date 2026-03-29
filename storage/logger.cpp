#include "logger.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <chrono>

std::string Logger::log_file_path = "";

void Logger::set_log_file(const std::string& filename) {
    // TODO: store filename in log_file_path.
    // Optionally open and write a header line to confirm the file is writable.
}

std::string Logger::timestamp() {
    // TODO: return a string like "[2024-04-02 14:05:01.342]"
    // Hint: use std::chrono::system_clock + std::localtime + strftime,
    //       then append milliseconds manually.
    return "[0000-00-00 00:00:00.000]";
}

void Logger::write(const std::string& level, const std::string& msg) {
    // TODO:
    // 1. Build line: timestamp() + " [" + level + "] " + msg + "\n"
    // 2. Print to std::cout.
    // 3. If log_file_path is not empty, append to the file.
    //    Open in append mode (std::ios::app) each time OR
    //    keep a static std::ofstream open after set_log_file().
}

void Logger::log_event(const std::string& msg) {
    write("EVENT", msg);
}

void Logger::log_error(const std::string& msg) {
    write("ERROR", msg);
}

void Logger::log_task(const Task& task, const std::string& status_label) {
    // TODO: build a message like:
    // "task_id=7 user=1 svc=100 cmd=factorial status=QUEUED"
    // then call write("TASK ", message)
}

void Logger::log_graph(const std::string& action, int from, int to) {
    // TODO: e.g. write("GRAPH", "ADD edge 0->100") or "REMOVE edge 0->101"
}

void Logger::log_auth(int user_id, const std::string& command, bool allowed) {
    // TODO: e.g. write("AUTH ", "user=1 cmd=factorial ALLOWED")
    //       or   write("AUTH ", "user=2 cmd=factorial DENIED")
}

void Logger::close() {
    // TODO: if a static ofstream is kept open, flush and close it here.
}
