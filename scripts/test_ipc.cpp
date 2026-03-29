// ─────────────────────────────────────────────
//  scripts/test_ipc.cpp
//
//  Phase 1 smoke test.
//  Build with:  make test_ipc
//
//  What it tests:
//    1. Create a pipe pair.
//    2. Fork a child.
//    3. Parent sends one COMMAND Message.
//    4. Child receives it and prints the payload.
//    5. Child sends a RESULT Message back.
//    6. Parent receives and prints.
//
//  If this works, your serializer + PipeChannel
//  are solid and the rest of the team can build
//  on top of them with confidence.
// ─────────────────────────────────────────────

#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>

#include "../common/message.h"
#include "../common/enums.h"
#include "../common/utils.h"
#include "../ipc/pipe_channel.h"

int main() {
    int parent_to_child[2], child_to_parent[2];
    pipe(parent_to_child);
    pipe(child_to_parent);

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        // ── Child ────────────────────────────
        close(parent_to_child[1]);
        close(child_to_parent[0]);

        PipeChannel ch(parent_to_child[0], child_to_parent[1]);

        Message msg;
        if (!ch.receive_message(msg)) {
            std::cerr << "Child: receive failed\n";
            exit(1);
        }
        std::cout << "Child received: [type="
                  << (int)msg.type
                  << " payload='" << msg.payload << "']\n";

        // Send result back
        Message reply;
        reply.message_id = Utils::next_id();
        reply.from_id    = 99;
        reply.to_id      = 0;
        reply.type       = MessageType::RESULT;
        reply.payload    = "ACK:" + msg.payload;
        reply.timestamp  = Utils::now_ms();

        if (!ch.send_message(reply)) {
            std::cerr << "Child: send failed\n";
            exit(1);
        }
        ch.close_channel();
        exit(0);
    }

    // ── Parent ───────────────────────────────
    close(parent_to_child[0]);
    close(child_to_parent[1]);

    PipeChannel ch(child_to_parent[0], parent_to_child[1]);

    Message msg;
    msg.message_id = Utils::next_id();
    msg.from_id    = 1;
    msg.to_id      = 0;
    msg.type       = MessageType::COMMAND;
    msg.payload    = "/factorial 5";
    msg.timestamp  = Utils::now_ms();

    if (!ch.send_message(msg)) {
        std::cerr << "Parent: send failed\n";
        return 1;
    }

    Message reply;
    if (!ch.receive_message(reply)) {
        std::cerr << "Parent: receive failed\n";
        return 1;
    }
    std::cout << "Parent received reply: '" << reply.payload << "'\n";

    ch.close_channel();
    waitpid(pid, nullptr, 0);

    std::cout << "TEST PASSED\n";
    return 0;
}
