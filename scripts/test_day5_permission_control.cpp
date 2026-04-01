#include <csignal>
#include <cstdlib>
#include <iostream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>

#include "../common/enums.h"
#include "../common/message.h"
#include "../common/serializer.h"
#include "../common/utils.h"
#include "../dispatcher/dispatcher.h"
#include "../ipc/pipe_channel.h"
#include "../services/factorial_service.h"
#include "../services/fibonacci_service.h"
#include "../services/prime_service.h"

namespace {

template <typename ServiceType>
pid_t fork_service(int service_id, int child_to_disp[2], int disp_to_child[2]) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork service");
        std::exit(1);
    }

    if (pid == 0) {
        close(child_to_disp[0]);
        close(disp_to_child[1]);

        PipeChannel ch(disp_to_child[0], child_to_disp[1]);
        ServiceType service(service_id, &ch);
        service.start();
        std::exit(0);
    }

    return pid;
}

pid_t fork_dispatcher(
    int u1_to_disp[2], int disp_to_u1[2],
    int u2_to_disp[2], int disp_to_u2[2],
    int fact_to_disp[2], int disp_to_fact[2],
    int fib_to_disp[2], int disp_to_fib[2],
    int prime_to_disp[2], int disp_to_prime[2]) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork dispatcher");
        std::exit(1);
    }

    if (pid == 0) {
        Dispatcher dispatcher;

        close(u1_to_disp[1]);
        close(disp_to_u1[0]);
        close(u2_to_disp[1]);
        close(disp_to_u2[0]);

        close(fact_to_disp[1]);
        close(disp_to_fact[0]);
        close(fib_to_disp[1]);
        close(disp_to_fib[0]);
        close(prime_to_disp[1]);
        close(disp_to_prime[0]);

        dispatcher.add_user_channel(1, new PipeChannel(u1_to_disp[0], disp_to_u1[1]));
        dispatcher.add_user_channel(2, new PipeChannel(u2_to_disp[0], disp_to_u2[1]));
        dispatcher.add_service_channel(100, new PipeChannel(fact_to_disp[0], disp_to_fact[1]));
        dispatcher.add_service_channel(101, new PipeChannel(fib_to_disp[0], disp_to_fib[1]));
        dispatcher.add_service_channel(102, new PipeChannel(prime_to_disp[0], disp_to_prime[1]));

        dispatcher.init_graph({
            {1, 0}, {2, 0},
            {0, 100}, {0, 101}, {0, 102},
            {100, 0}, {101, 0}, {102, 0}
        });

        dispatcher.init_permissions(1, {"factorial", "fibonacci", "prime"});
        dispatcher.init_permissions(2, {"fibonacci", "prime"});

        dispatcher.register_service(100, {"factorial"});
        dispatcher.register_service(101, {"fibonacci"});
        dispatcher.register_service(102, {"prime"});

        dispatcher.start();
        std::exit(0);
    }

    return pid;
}

bool send_and_receive(PipeChannel& ch,
                      int from_user,
                      MessageType type,
                      const std::string& payload,
                      Message& reply_out) {
    Message out;
    out.message_id = Utils::next_id();
    out.from_id = from_user;
    out.to_id = NodeID::DISPATCHER;
    out.type = type;
    out.payload = payload;
    out.timestamp = Utils::now_ms();

    if (!ch.send_message(out)) {
        std::cerr << "Failed to send payload='" << payload << "'\n";
        return false;
    }

    if (!ch.receive_message(reply_out)) {
        std::cerr << "Failed to receive reply for payload='" << payload << "'\n";
        return false;
    }

    return true;
}

bool expect_result(PipeChannel& ch, int from_user, const std::string& command,
                   const std::string& expected_value) {
    Message reply;
    if (!send_and_receive(ch, from_user, MessageType::COMMAND, command, reply)) {
        return false;
    }

    if (reply.type != MessageType::RESULT) {
        std::cerr << "Expected RESULT for command " << command
                  << " got type=" << static_cast<int>(reply.type)
                  << " payload='" << reply.payload << "'\n";
        return false;
    }

    const auto parts = Serializer::split(reply.payload, '|');
    if (parts.size() < 2) {
        std::cerr << "Malformed RESULT payload: " << reply.payload << "\n";
        return false;
    }

    if (parts[1] != expected_value) {
        std::cerr << "Expected result " << expected_value << " got " << parts[1] << "\n";
        return false;
    }

    std::cout << "OK RESULT " << command << " => " << parts[1] << "\n";
    return true;
}

bool expect_error_contains(PipeChannel& ch, int from_user, MessageType type,
                           const std::string& payload,
                           const std::string& expected_substr) {
    Message reply;
    if (!send_and_receive(ch, from_user, type, payload, reply)) {
        return false;
    }

    if (reply.type != MessageType::ERROR) {
        std::cerr << "Expected ERROR got type=" << static_cast<int>(reply.type)
                  << " payload='" << reply.payload << "'\n";
        return false;
    }

    if (reply.payload.find(expected_substr) == std::string::npos) {
        std::cerr << "Expected ERROR containing '" << expected_substr
                  << "' got '" << reply.payload << "'\n";
        return false;
    }

    std::cout << "OK ERROR contains: " << expected_substr << "\n";
    return true;
}

bool expect_control_contains(PipeChannel& ch, int from_user,
                             MessageType type,
                             const std::string& payload,
                             const std::string& expected_substr) {
    Message reply;
    if (!send_and_receive(ch, from_user, type, payload, reply)) {
        return false;
    }

    if (reply.type != MessageType::CONTROL) {
        std::cerr << "Expected CONTROL got type=" << static_cast<int>(reply.type)
                  << " payload='" << reply.payload << "'\n";
        return false;
    }

    if (reply.payload.find(expected_substr) == std::string::npos) {
        std::cerr << "Expected CONTROL containing '" << expected_substr
                  << "' got '" << reply.payload << "'\n";
        return false;
    }

    std::cout << "OK CONTROL: " << reply.payload << "\n";
    return true;
}

void kill_and_reap(pid_t pid) {
    if (pid <= 0) {
        return;
    }
    kill(pid, SIGKILL);
    waitpid(pid, nullptr, 0);
}

} // namespace

int main() {
    int u1_to_disp[2], disp_to_u1[2];
    int u2_to_disp[2], disp_to_u2[2];
    int fact_to_disp[2], disp_to_fact[2];
    int fib_to_disp[2], disp_to_fib[2];
    int prime_to_disp[2], disp_to_prime[2];

    pipe(u1_to_disp);
    pipe(disp_to_u1);
    pipe(u2_to_disp);
    pipe(disp_to_u2);
    pipe(fact_to_disp);
    pipe(disp_to_fact);
    pipe(fib_to_disp);
    pipe(disp_to_fib);
    pipe(prime_to_disp);
    pipe(disp_to_prime);

    pid_t pid_fact = fork_service<FactorialService>(100, fact_to_disp, disp_to_fact);
    pid_t pid_fib = fork_service<FibonacciService>(101, fib_to_disp, disp_to_fib);
    pid_t pid_prime = fork_service<PrimeService>(102, prime_to_disp, disp_to_prime);
    pid_t pid_disp = fork_dispatcher(
        u1_to_disp, disp_to_u1,
        u2_to_disp, disp_to_u2,
        fact_to_disp, disp_to_fact,
        fib_to_disp, disp_to_fib,
        prime_to_disp, disp_to_prime);

    close(u1_to_disp[0]);
    close(disp_to_u1[1]);
    close(u2_to_disp[0]);
    close(disp_to_u2[1]);

    close(fact_to_disp[0]);
    close(fact_to_disp[1]);
    close(disp_to_fact[0]);
    close(disp_to_fact[1]);

    close(fib_to_disp[0]);
    close(fib_to_disp[1]);
    close(disp_to_fib[0]);
    close(disp_to_fib[1]);

    close(prime_to_disp[0]);
    close(prime_to_disp[1]);
    close(disp_to_prime[0]);
    close(disp_to_prime[1]);

    PipeChannel user1_ch(disp_to_u1[0], u1_to_disp[1]);
    PipeChannel user2_ch(disp_to_u2[0], u2_to_disp[1]);

    bool ok = true;

    ok = ok && expect_error_contains(user2_ch, 2, MessageType::COMMAND,
                                     "/factorial 5", "Permission denied: factorial");

    ok = ok && expect_control_contains(user1_ch, 1, MessageType::PERMISSION_UPDATE,
                                       "allow 2 factorial", "PERM ALLOW 2 factorial OK");

    ok = ok && expect_result(user2_ch, 2, "/factorial 5", "120");

    ok = ok && expect_control_contains(user1_ch, 1, MessageType::PERMISSION_UPDATE,
                                       "deny 2 factorial", "PERM DENY 2 factorial OK");

    ok = ok && expect_error_contains(user2_ch, 2, MessageType::COMMAND,
                                     "/factorial 5", "Permission denied: factorial");

    ok = ok && expect_error_contains(user2_ch, 2, MessageType::PERMISSION_UPDATE,
                                     "allow 2 factorial", "Only admin can update permissions");

    user1_ch.close_channel();
    user2_ch.close_channel();

    kill_and_reap(pid_disp);
    kill_and_reap(pid_fact);
    kill_and_reap(pid_fib);
    kill_and_reap(pid_prime);

    if (!ok) {
        std::cerr << "DAY5 PERMISSION TEST FAILED\n";
        return 1;
    }

    std::cout << "DAY5 PERMISSION TEST PASSED\n";
    return 0;
}
