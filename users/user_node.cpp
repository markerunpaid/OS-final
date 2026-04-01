#include "user_node.h"
#include "../common/serializer.h"
#include "../common/utils.h"
#include <iostream>
#include <string>

UserNode::UserNode(int id, PipeChannel* ch, bool admin)
    : user_id(id), channel(ch), running(false), is_admin(admin) {}

Message UserNode::make_message(MessageType type,
                               const std::string& payload) const {
    Message msg;
    msg.message_id = Utils::next_id();
    msg.from_id = user_id;
    msg.to_id = NodeID::DISPATCHER; //this variable comes from NodeID class (defined in message.h)
    msg.type = type;
    msg.payload = payload;
    msg.timestamp = Utils::now_ms();
    return msg;
}

void UserNode::start() {
    running = true;
    std::cout << "[User " << user_id << "] Ready. Type commands like: /factorial 5\n";
    if (is_admin)
        std::cout << "[User " << user_id
                  << "] Admin mode. Graph commands: /graph add 0 101\n"
                  << "[User " << user_id
                  << "] Admin mode. Permission commands: /perm allow 2 factorial\n";

    while (running) {
        std::cout << "user" << user_id << "> " << std::flush;

        std::string line;
        if (!std::getline(std::cin, line)) {
            break;
        }

        line = Utils::trim(line);
        if (line.empty()) {
            continue;
        }

        if (line == "/exit" || line == "exit") {
            break;
        }

        if (line == "/graph" || Utils::starts_with(line, "/graph ")) {
            if (!is_admin) {
                display_message("Error: only admin user can issue /graph updates");
                continue;
            }

            std::string update = Utils::trim(line.substr(6));
            send_graph_update(update);
        } else if (line == "/perm" || Utils::starts_with(line, "/perm ")) {
            if (!is_admin) {
                display_message("Error: only admin user can issue /perm updates");
                continue;
            }

            std::string update = Utils::trim(line.substr(5));
            send_permission_update(update);
        } else {
            send_command(line);
        }

        if (!receive_response()) {  //this blocks until the user receives response from the dispatcher, breks if channel closes
            break;
        }

        //we exit only in case of (/exit, EOF, channel close)
    }

    running = false;
}

void UserNode::send_command(const std::string& input) {
    Message msg = make_message(MessageType::COMMAND, input);
    if (channel->send_message(msg)) {
        std::cout << "[User " << user_id << "] Sent: " << input << "\n";
    } else {
        std::cerr << "[User " << user_id << "] Failed to send command\n";
    }
}

void UserNode::send_graph_update(const std::string& input) {
    if (!is_admin) {
        std::cerr << "[User " << user_id << "] Not authorized for graph updates\n";
        return;
    }

    Message msg = make_message(MessageType::GRAPH_UPDATE, input);
    if (channel->send_message(msg)) {
        std::cout << "[User " << user_id << "] Graph update sent: " << input << "\n";
    } else {
        std::cerr << "[User " << user_id << "] Failed to send graph update\n";
    }
}

void UserNode::send_permission_update(const std::string& input) {
    if (!is_admin) {
        std::cerr << "[User " << user_id << "] Not authorized for permission updates\n";
        return;
    }

    Message msg = make_message(MessageType::PERMISSION_UPDATE, input);
    if (channel->send_message(msg)) {
        std::cout << "[User " << user_id << "] Permission update sent: " << input << "\n";
    } else {
        std::cerr << "[User " << user_id << "] Failed to send permission update\n";
    }
}

bool UserNode::receive_response() {
    Message msg;
    if (!channel->receive_message(msg)) {
        std::cerr << "[User " << user_id << "] Dispatcher channel closed\n";
        return false;
    }

    switch (msg.type) {
        case MessageType::RESULT:
            display_message("Result: " + msg.payload);
            break;
        case MessageType::ERROR:
            display_message("Error: " + msg.payload);
            break;
        case MessageType::CONTROL:
            display_message("Control: " + msg.payload);
            break;
        default:
            display_message(msg.payload);
            break;
    }

    return true;
}

void UserNode::display_message(const std::string& msg) {
    std::cout << ">>> " << msg << "\n";
}

void UserNode::stop() {
    running = false;
}
