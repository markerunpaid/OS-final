#include "user_node.h"
#include "../common/serializer.h"
#include "../common/utils.h"
#include <iostream>
#include <string>

UserNode::UserNode(int id, PipeChannel* ch, bool admin)
    : user_id(id), channel(ch), running(false), is_admin(admin) {}

Message UserNode::make_message(MessageType type,
                               const std::string& payload) const {
    // TODO: fill Message fields:
    //   message_id = Utils::next_id()
    //   from_id    = user_id
    //   to_id      = NodeID::DISPATCHER (0)
    //   type       = type
    //   payload    = payload
    //   timestamp  = Utils::now_ms()
    Message msg;
    return msg;
}

void UserNode::start() {
    running = true;
    std::cout << "[User " << user_id << "] Ready. Type commands like: /factorial 5\n";
    if (is_admin)
        std::cout << "[User " << user_id
                  << "] Admin mode. Graph commands: /graph add 0 101\n";

    // TODO: event loop —
    //   while (running) {
    //     Print a prompt: "user1> "
    //     Read a line from std::cin into `line`.
    //     If cin fails (EOF), break.
    //     Trim line.
    //     If line starts with "/graph" and is_admin:
    //       send_graph_update(line.substr(7))
    //     Else:
    //       send_command(line)
    //     receive_response()
    //   }
}

void UserNode::send_command(const std::string& input) {
    // TODO:
    // 1. Message msg = make_message(MessageType::COMMAND, input)
    // 2. channel->send_message(msg)
    // 3. Print: "[User X] Sent: <input>"
}

void UserNode::send_graph_update(const std::string& input) {
    // TODO:
    // Only send if is_admin is true.
    // 1. Message msg = make_message(MessageType::GRAPH_UPDATE, input)
    // 2. channel->send_message(msg)
    // 3. Print: "[User X] Graph update sent: <input>"
}

bool UserNode::receive_response() {
    // TODO:
    // 1. Message msg; channel->receive_message(msg)
    // 2. Return false if channel is closed.
    // 3. display_message(msg.payload)
    // 4. Return true.
    return false;
}

void UserNode::display_message(const std::string& msg) {
    // TODO: print in a clear format, e.g.:
    //   ">>> Result: 120"   for a RESULT
    //   ">>> Error: Permission denied" for an ERROR
    // You may want to pass the full Message in and switch on type.
    std::cout << ">>> " << msg << "\n";
}

void UserNode::stop() {
    running = false;
}
