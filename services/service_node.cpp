#include "service_node.h"
#include "../common/serializer.h"
#include "../common/utils.h"
#include <iostream>
#include <stdexcept>

ServiceNode::ServiceNode(int id, PipeChannel* ch)
    : service_id(id), channel(ch), running(false) {}

void ServiceNode::start() {
    running = true;
    std::cout << "[Service " << service_id << "] Started, waiting for tasks.\n";

    while (running) {
        Task task;
        if (!listen_for_tasks(task)) {
            // Channel closed — dispatcher went away
            std::cerr << "[Service " << service_id
                      << "] Channel closed. Exiting.\n";
            break;
        }

        std::cout << "[Service " << service_id << "] Got task "
                  << task.task_id << " cmd=" << task.command_name << "\n";

        try {
            const std::string result = execute_task(task);
            send_result(task, result);
        } catch (const std::exception& ex) {
            send_error(task, ex.what());
        }
    }
}

bool ServiceNode::listen_for_tasks(Task& out_task) {
    Message msg;
    if (!channel->receive_message(msg)) {
        return false;
    }

    if (msg.type != MessageType::TASK) {
        return false;
    }

    out_task = Serializer::deserialize_task(msg.payload);
    return true;
}

void ServiceNode::send_result(const Task& task, const std::string& result) {
    Message msg;
    msg.message_id = Utils::next_id();
    msg.from_id = service_id;
    msg.to_id = NodeID::DISPATCHER;
    msg.type = MessageType::RESULT;
    msg.payload = std::to_string(task.task_id) + "|"
                + std::to_string(task.sender_user_id) + "|"
                + result;
    msg.timestamp = Utils::now_ms();
    channel->send_message(msg);
}

void ServiceNode::send_error(const Task& task, const std::string& error_msg) {
    Message msg;
    msg.message_id = Utils::next_id();
    msg.from_id = service_id;
    msg.to_id = NodeID::DISPATCHER;
    msg.type = MessageType::ERROR;
    msg.payload = std::to_string(task.task_id) + "|"
                + std::to_string(task.sender_user_id) + "|"
                + error_msg;
    msg.timestamp = Utils::now_ms();
    channel->send_message(msg);
}

void ServiceNode::stop() {
    running = false;
}
