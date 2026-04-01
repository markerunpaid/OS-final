#include "user_node.h"

#include "../ipc/fifo_user_channel.h"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

void print_usage(const char* program) {
    std::cerr << "Usage: " << program << " <user_id> [--admin]\n";
    std::cerr << "Example: " << program << " 1 --admin\n";
}

} // namespace

int main(int argc, char* argv[]) {

    //not using properly, prints usage guide
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const int user_id = std::atoi(argv[1]);
    if (user_id <= 0) {
        std::cerr << "Invalid user_id: " << argv[1] << "\n";
        return 1;
    }

    bool is_admin = (user_id == 1);
    if (argc >= 3 && std::string(argv[2]) == "--admin") {
        is_admin = true;
    }

    std::cout << "[UserClient] Connecting user " << user_id << " to dispatcher...\n";
    PipeChannel* channel = FifoUserChannel::open_user_channel(user_id);
    if (channel == nullptr) {
        std::cerr << "[UserClient] Failed to connect user " << user_id << "\n";
        return 1;
    }

    UserNode user(user_id, channel, is_admin);
    user.start();

    delete channel;
    return 0;
}
