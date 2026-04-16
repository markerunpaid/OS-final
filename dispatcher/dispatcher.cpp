#include "dispatcher.h"
#include "../common/serializer.h"
#include "../common/utils.h"
#include <sys/select.h>
#include <algorithm>
#include <cerrno>
#include <iostream>
#include <sstream>
#include <vector>

// ─────────────────────────────────────────────
//  dispatcher.cpp  —  implementation stubs
// ─────────────────────────────────────────────

// ── Setup ────────────────────────────────────

void Dispatcher::add_user_channel(int user_id, PipeChannel* ch) {
    user_channels[user_id] = ch;
}

void Dispatcher::add_service_channel(int service_id, PipeChannel* ch) {
    service_channels[service_id] = ch;
}

void Dispatcher::init_graph(const std::vector<std::pair<int,int>>& edges) {
    for (const auto& edge : edges) {
        graph.add_edge(edge.first, edge.second);
    }
}

void Dispatcher::init_permissions(int user_id,
                                  const std::vector<std::string>& commands) {
    permissions.allow_many(user_id, commands);
}

void Dispatcher::register_service(
        int service_id,
        const std::unordered_set<std::string>& commands) {
    registry.register_service(service_id, commands);
}

// ── Internal ─────────────────────────────────

int Dispatcher::next_task_id() {
    return Utils::next_id();
}

void Dispatcher::send_error_to_user(int user_id, const std::string& error_msg) {
    auto it = user_channels.find(user_id);
    if (it == user_channels.end() || it->second == nullptr || !it->second->is_open()) {
        Logger::log_error("Cannot send error to user " + std::to_string(user_id) + ": channel unavailable");
        return;
    }

    Message msg;
    msg.message_id = Utils::next_id();
    msg.from_id = NodeID::DISPATCHER;
    msg.to_id = user_id;
    msg.type = MessageType::ERROR;
    msg.payload = error_msg;
    msg.timestamp = Utils::now_ms();

    if (!it->second->send_message(msg)) {
        Logger::log_error("Failed to send error to user " + std::to_string(user_id));
        return;
    }
    Logger::log_error("user=" + std::to_string(user_id) + " " + error_msg);
}

// ── Main loop ────────────────────────────────

void Dispatcher::start() {
    while (true) {
        fd_set readfds;
        FD_ZERO(&readfds);  //intitialize empty set

        //dipatcher takes all the read file descriptors from user and services (to see if anyone has any message)
        int maxfd = -1;
        for (const auto& [_, ch] : user_channels) {
            if (ch != nullptr && ch->is_open()) {
                const int fd = ch->get_read_fd();
                if (fd >= 0) {
                    FD_SET(fd, &readfds);   //put fd into set
                    maxfd = std::max(maxfd, fd);
                }
            }
        }
        for (const auto& [_, ch] : service_channels) {
            if (ch != nullptr && ch->is_open()) {
                const int fd = ch->get_read_fd();
                if (fd >= 0) {
                    FD_SET(fd, &readfds);
                    maxfd = std::max(maxfd, fd);
                }
            }
        }

        if (maxfd < 0) {
            Logger::log_event("No active channels. Dispatcher loop exiting.");
            break;
        }

        //select(nfds, read fd, write fd, except fd, timeout)
        const int rc = select(maxfd + 1, &readfds, nullptr, nullptr, nullptr);
        if (rc < 0) {
            if (errno == EINTR) {
                continue;
            }
            Logger::log_error("select() failed");
            continue;
        }

        std::vector<int> disconnected_users;
        for (const auto& [user_id, ch] : user_channels) {
            if (ch == nullptr || !ch->is_open()) {
                continue;
            }
            const int fd = ch->get_read_fd();
            if (fd < 0 || !FD_ISSET(fd, &readfds)) {
                continue;
            }

            //open till here, got closed here, or error,EOF
            Message msg;
            if (!ch->receive_message(msg)) {
                disconnected_users.push_back(user_id);
                continue;
            }
            receive_message(msg);
        }

        for (int user_id : disconnected_users) {
            Logger::log_event("User " + std::to_string(user_id) + " disconnected");
            auto it = user_channels.find(user_id);
            if (it != user_channels.end() && it->second != nullptr) {
                it->second->close_channel();
            }
            user_channels.erase(user_id);
        }

        std::vector<int> failed_services;
        for (const auto& [service_id, ch] : service_channels) {
            if (ch == nullptr || !ch->is_open()) {
                continue;
            }
            const int fd = ch->get_read_fd();
            if (fd < 0 || !FD_ISSET(fd, &readfds)) {
                continue;
            }

            Message msg;
            if (!ch->receive_message(msg)) {
                failed_services.push_back(service_id);
                continue;
            }
            receive_message(msg);
        }

        for (int service_id : failed_services) {
            handle_service_failure(service_id);
        }

        while (dispatch_next_task()) {
        }
    }
}

// ── Message routing ──────────────────────────

void Dispatcher::receive_message(const Message& msg) {
    switch (msg.type) {
        case MessageType::COMMAND: {
            const Command cmd = parse_command(msg);
            std::string error;

            /*user allowed this command, user to graph edge, service serving this command alive, service to graph exist*/
            if (!validate_command(msg.from_id, cmd, error)) {
                send_error_to_user(msg.from_id, error);
                return;
            }

            const int service_id = resolve_service(cmd.name);
            if (service_id == -1) {
                send_error_to_user(msg.from_id, "Unknown command: " + cmd.name);
                return;
            }

            Task task = create_task(msg.from_id, service_id, cmd);
            submit_task(task);
            break;
        }
        case MessageType::RESULT:
            handle_result(msg);
            break;
        case MessageType::ERROR:    //this is never reached in case of msg from user
            handle_error(msg);
            break;
        case MessageType::GRAPH_UPDATE:
            handle_graph_update(msg);
            break;
        case MessageType::PERMISSION_UPDATE:
            handle_permission_update(msg);
            break;
        case MessageType::HEARTBEAT:    //only for services (whether a service is alive or not)
            registry.set_alive(msg.from_id, true);
            break;
        default:
            Logger::log_error("Unknown message type from node " + std::to_string(msg.from_id));
            break;
    }
}

// ── Command pipeline ─────────────────────────

Command Dispatcher::parse_command(const Message& msg) {
    return Command::parse(msg.payload);
}

bool Dispatcher::validate_command(int user_id, const Command& cmd,
                                  std::string& error_out) {
    if (!cmd.valid) {
        error_out = "Malformed command: " + cmd.raw_text;
        Logger::log_auth(user_id, cmd.name, false);
        return false;
    }

    if (!graph.can_send(user_id, NodeID::DISPATCHER)) {
        error_out = "No graph edge from user";
        Logger::log_auth(user_id, cmd.name, false);
        return false;
    }

    //whether the user can access this command
    if (!permissions.can_execute(user_id, cmd.name)) {
        error_out = "Permission denied: " + cmd.name;
        Logger::log_auth(user_id, cmd.name, false);
        return false;
    }

    const int svc = registry.find_service_for_command(cmd.name);
    //no service
    if (svc == -1) {
        error_out = "Unknown command: " + cmd.name;
        Logger::log_auth(user_id, cmd.name, false);
        return false;
    }

    //service present but not alive
    if (!registry.is_service_alive(svc)) {
        error_out = "Service unavailable: " + cmd.name;
        Logger::log_auth(user_id, cmd.name, false);
        return false;
    }

    //no edge from dispatcher to service
    if (!graph.can_send(NodeID::DISPATCHER, svc)) {
        error_out = "No graph edge to service";
        Logger::log_auth(user_id, cmd.name, false);
        return false;
    }

    Logger::log_auth(user_id, cmd.name, true);
    return true;
}

int Dispatcher::resolve_service(const std::string& command_name) {
    return registry.find_service_for_command(command_name);
}

Task Dispatcher::create_task(int user_id, int service_id,
                             const Command& cmd) {
    Task t;
    t.task_id = next_task_id();
    t.sender_user_id = user_id;
    t.target_service_id = service_id;
    t.command_name = cmd.name;
    t.args = cmd.args;
    t.priority = 0;
    t.status = TaskStatus::QUEUED;
    t.retry_count = 0;
    t.created_at = Utils::now_ms();
    return t;
}

void Dispatcher::submit_task(const Task& task) {
    scheduler.push(task);
    Logger::log_task(task, "QUEUED");
}

bool Dispatcher::dispatch_next_task() {
    const int service_id = scheduler.next_service_with_tasks();
    if (service_id == -1) {
        return false;
    }

    if (scheduler.empty(service_id)) {
        return false;
    }

    Task task = scheduler.pop(service_id);

    if (!graph.can_send(NodeID::DISPATCHER, service_id)) {
        send_error_to_user(task.sender_user_id, "No graph edge to service");
        return true;
    }

    auto it = service_channels.find(service_id);
    if (it == service_channels.end() || it->second == nullptr || !it->second->is_open()) {
        send_error_to_user(task.sender_user_id,
                           "Service unavailable: " + task.command_name);
        return true;
    }

    task.status = TaskStatus::DISPATCHED;
    Message msg;
    msg.message_id = Utils::next_id();
    msg.from_id = NodeID::DISPATCHER;
    msg.to_id = service_id;
    msg.type = MessageType::TASK;
    msg.payload = Serializer::serialize_task(task);
    msg.timestamp = Utils::now_ms();

    if (!it->second->send_message(msg)) {
        handle_service_failure(service_id);
        send_error_to_user(task.sender_user_id,
                           "Service unavailable: " + task.command_name);
        return true;
    }

    Logger::log_task(task, "DISPATCHED");
    return true;
}

// ── Result handling ──────────────────────────

void Dispatcher::handle_result(const Message& msg) {
    const auto parts = Serializer::split(msg.payload, '|');
    if (parts.size() < 3) {
        Logger::log_error("Malformed RESULT payload");
        return;
    }

    const int task_id = std::stoi(parts[0]);
    const int user_id = std::stoi(parts[1]);
    const std::string result = parts[2];

    forward_result(user_id, task_id, result);
    Logger::log_event("Task " + std::to_string(task_id) + " completed by service "
                      + std::to_string(msg.from_id));
}

void Dispatcher::forward_result(int user_id, int task_id,
                                const std::string& result) {
    auto it = user_channels.find(user_id);
    if (it == user_channels.end() || it->second == nullptr || !it->second->is_open()) {
        Logger::log_error("Cannot forward result to user " + std::to_string(user_id));
        return;
    }

    Message out;
    out.message_id = Utils::next_id();
    out.from_id = NodeID::DISPATCHER;
    out.to_id = user_id;
    out.type = MessageType::RESULT;
    out.payload = std::to_string(task_id) + "|" + result;
    out.timestamp = Utils::now_ms();

    if (!it->second->send_message(out)) {
        Logger::log_error("Failed forwarding result for task " + std::to_string(task_id));
    }
}

// ── Graph updates ────────────────────────────

void Dispatcher::handle_graph_update(const Message& msg) {
    if (msg.from_id != 1) {
        send_error_to_user(msg.from_id, "Only admin can update graph");
        return;
    }

    std::istringstream iss(msg.payload);
    std::string action;
    int from = 0;
    int to = 0;
    if (!(iss >> action >> from >> to)) {
        send_error_to_user(msg.from_id, "Malformed graph update payload");
        return;
    }

    action = Utils::to_lower(action);
    bool changed = false;
    std::string action_label;
    if (action == "add") {
        changed = graph.add_edge(from, to);
        action_label = "ADD";
    } else if (action == "remove") {
        changed = graph.remove_edge(from, to);
        action_label = "REMOVE";
    } else {
        send_error_to_user(msg.from_id, "Unknown graph action: " + action);
        return;
    }

    if (changed) {
        Logger::log_graph(action_label, from, to);
    }

    Message reply;
    reply.message_id = Utils::next_id();
    reply.from_id = NodeID::DISPATCHER;
    reply.to_id = msg.from_id;
    reply.type = MessageType::CONTROL;
    reply.payload = action_label + " " + std::to_string(from) + " " + std::to_string(to)
                  + (changed ? " OK" : " NO_CHANGE");
    reply.timestamp = Utils::now_ms();

    auto it = user_channels.find(msg.from_id);
    if (it != user_channels.end() && it->second != nullptr) {
        it->second->send_message(reply);
    }
}

void Dispatcher::handle_permission_update(const Message& msg) {
    if (msg.from_id != 1) {
        send_error_to_user(msg.from_id, "Only admin can update permissions");
        return;
    }

    std::istringstream iss(msg.payload);
    std::string action;
    int target_user_id = 0;
    std::string command;
    if (!(iss >> action >> target_user_id >> command)) {
        send_error_to_user(msg.from_id, "Malformed permission update payload");
        return;
    }

    action = Utils::to_lower(action);
    command = Utils::to_lower(command);

    if (target_user_id <= 0) {
        send_error_to_user(msg.from_id, "Invalid target user id");
        return;
    }

    if (registry.find_service_for_command(command) == -1) {
        send_error_to_user(msg.from_id, "Unknown command for permission update: " + command);
        return;
    }

    std::string action_label;
    if (action == "allow") {
        permissions.allow(target_user_id, command);
        action_label = "ALLOW";
    } else if (action == "deny") {
        permissions.deny(target_user_id, command);
        action_label = "DENY";
    } else {
        send_error_to_user(msg.from_id, "Unknown permission action: " + action);
        return;
    }

    Message reply;
    reply.message_id = Utils::next_id();
    reply.from_id = NodeID::DISPATCHER;
    reply.to_id = msg.from_id;
    reply.type = MessageType::CONTROL;
    reply.payload = "PERM " + action_label + " " + std::to_string(target_user_id)
                  + " " + command + " OK";
    reply.timestamp = Utils::now_ms();

    auto it = user_channels.find(msg.from_id);
    if (it != user_channels.end() && it->second != nullptr && it->second->is_open()) {
        it->second->send_message(reply);
    }

    Logger::log_event("Permission update: admin user=" + std::to_string(msg.from_id)
                      + " action=" + action_label
                      + " target_user=" + std::to_string(target_user_id)
                      + " cmd=" + command);
}

// ── Error / failure handling ─────────────────

void Dispatcher::handle_error(const Message& msg) {
    const auto parts = Serializer::split(msg.payload, '|');
    if (parts.size() < 3) {
        Logger::log_error("Malformed ERROR payload");
        return;
    }

    const int task_id = std::stoi(parts[0]);
    const int user_id = std::stoi(parts[1]);
    const std::string error = parts[2];

    //report this error to user
    send_error_to_user(user_id, "task=" + std::to_string(task_id) + " " + error);
    Logger::log_error("Service " + std::to_string(msg.from_id)
                      + " failed task " + std::to_string(task_id)
                      + ": " + error);
}

void Dispatcher::handle_service_failure(int service_id) {
    //this service is false
    registry.set_alive(service_id, false);
    Logger::log_error("Service " + std::to_string(service_id) + " failed");

    //close channel of failed service
    auto it = service_channels.find(service_id);
    if (it != service_channels.end() && it->second != nullptr) {
        it->second->close_channel();
    }
}
