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

        // TODO:
        // 1. Log receipt: "[Service X] Got task Y: command(args)"
        // 2. Call execute_task(task) inside a try/catch.
        // 3. On success: send_result(task, result_string)
        // 4. On std::exception: send_error(task, e.what())
    }
}

bool ServiceNode::listen_for_tasks(Task& out_task) {
    // TODO:
    // 1. Call channel->receive_message(msg). Return false on failure.
    // 2. Deserialize the task: out_task = Serializer::deserialize_task(msg.payload)
    // 3. Return true.
    return false;
}

void ServiceNode::send_result(const Task& task, const std::string& result) {
    // TODO:
    // Build a RESULT Message:
    //   from_id  = service_id
    //   to_id    = NodeID::DISPATCHER (0)
    //   type     = MessageType::RESULT
    //   payload  = std::to_string(task.task_id) + "|"
    //            + std::to_string(task.sender_user_id) + "|"
    //            + result
    //   timestamp = Utils::now_ms()
    // Then: channel->send_message(msg)
}

void ServiceNode::send_error(const Task& task, const std::string& error_msg) {
    // TODO: same structure as send_result but:
    //   type    = MessageType::ERROR
    //   payload = task_id|user_id|error_msg
}

void ServiceNode::stop() {
    running = false;
}
