#include "logger.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <sstream>

std::string Logger::log_file_path = "";

void Logger::set_log_file(const std::string& filename) {
    log_file_path = filename;

    if (log_file_path.empty()) {
        return;
    }

    std::ofstream ofs(log_file_path, std::ios::app);
    if (!ofs.is_open()) {
        std::cerr << "[LOGGER] Failed to open log file: " << log_file_path << "\n";
        return;
    }
    ofs << timestamp() << " [EVENT] Logger initialized" << "\n";
}

std::string Logger::timestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                    now.time_since_epoch()) % 1000;

    std::tm local_tm{};
#if defined(_WIN32)
    localtime_s(&local_tm, &now_c);
#else
    local_tm = *std::localtime(&now_c);
#endif

    std::ostringstream oss;
    oss << "[" << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S")
        << "." << std::setw(3) << std::setfill('0') << ms.count() << "]";
    return oss.str();
}

void Logger::write(const std::string& level, const std::string& msg) {
    const std::string line = timestamp() + " [" + level + "] " + msg;
    std::cout << line << "\n";

    if (log_file_path.empty()) {
        return;
    }

    std::ofstream ofs(log_file_path, std::ios::app);
    if (ofs.is_open()) {
        ofs << line << "\n";
    } else {
        std::cerr << "[LOGGER] Failed to append to log file: " << log_file_path << "\n";
    }
}

void Logger::log_event(const std::string& msg) {
    write("EVENT", msg);
}

void Logger::log_error(const std::string& msg) {
    write("ERROR", msg);
}

void Logger::log_task(const Task& task, const std::string& status_label) {
    const std::string msg = "task_id=" + std::to_string(task.task_id)
                          + " user=" + std::to_string(task.sender_user_id)
                          + " svc=" + std::to_string(task.target_service_id)
                          + " cmd=" + task.command_name
                          + " status=" + status_label;
    write("TASK", msg);
}

void Logger::log_graph(const std::string& action, int from, int to) {
    write("GRAPH", action + " edge " + std::to_string(from) + "->" + std::to_string(to));
}

void Logger::log_auth(int user_id, const std::string& command, bool allowed) {
    write("AUTH", "user=" + std::to_string(user_id)
                 + " cmd=" + command
                 + " " + (allowed ? "ALLOWED" : "DENIED"));
}

void Logger::close() {
    // File streams are opened per write in append mode, so nothing to close.
}
