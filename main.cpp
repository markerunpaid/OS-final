// ─────────────────────────────────────────────
//  main.cpp
//  Process orchestrator.
//
//  Responsibilities:
//    1. Create all pipes before any fork.
//    2. Fork service processes (one per service).
//    3. Fork user processes (one per user).    //removed
//    4. In the parent (dispatcher) process:
//         - Close unused pipe ends.
//         - Register channels with the Dispatcher.
//         - Seed the graph and permissions.
//         - Call dispatcher.start() — blocks forever.
//
//  Process IDs (NodeID):
//    Dispatcher : 0
//    User 1     : 1   (admin)
//    User 2     : 2
//    Factorial  : 100
//    Fibonacci  : 101
//    Prime      : 102
//
//  Pipe naming convention (per child):
//    child_to_disp[2]  — child writes, dispatcher reads
//    disp_to_child[2]  — dispatcher writes, child reads
// ─────────────────────────────────────────────

#include <unistd.h>
#include <sys/wait.h>
#include <iostream>
#include <cstdlib>
#include <vector>

#include "dispatcher/dispatcher.h"
#include "services/factorial_service.h"
#include "services/fibonacci_service.h"
#include "services/prime_service.h"
#include "ipc/pipe_channel.h"
#include "ipc/fifo_user_channel.h"
#include "storage/logger.h"

// ── Helper: fork a service process ───────────
//
//  Usage:
//    int child_to_disp[2], disp_to_child[2];
//    pipe(child_to_disp);
//    pipe(disp_to_child);
//    pid_t pid = fork_service<FactorialService>(
//        100, child_to_disp, disp_to_child);
//
//  After the call, in the PARENT (dispatcher):
//    close(child_to_disp[1]);   // parent does not write to child_to_disp
//    close(disp_to_child[0]);   // parent does not read from disp_to_child
//    PipeChannel* ch = new PipeChannel(child_to_disp[0], disp_to_child[1]);
//    dispatcher.add_service_channel(100, ch);
//
template<typename ServiceType>
pid_t fork_service(int service_id,
                   int child_to_disp[2],
                   int disp_to_child[2]) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork service");
        exit(1);
    }
    if (pid == 0) {
        // ── Child (service) process ──────────
        // Close the ends this process will NOT use.
        close(child_to_disp[0]);   // not reading from this end
        close(disp_to_child[1]);   // not writing from this end

        PipeChannel* ch = new PipeChannel(disp_to_child[0],
                                          child_to_disp[1]);
        ServiceType service(service_id, ch);
        service.start();

        delete ch;
        exit(0);
    }
    // Parent returns child PID.
    return pid;
}

int main() {
    Logger::set_log_file("platform.log");
    Logger::log_event("=== IPC Execution Platform starting ===");

    Dispatcher dispatcher;

    // ─────────────────────────────────────────
    //  STEP 1: Create pipes for each child.
    //  Pattern: two pipe pairs per child.
    // ─────────────────────────────────────────

    // Factorial service (id=100)
    int fact_to_disp[2], disp_to_fact[2];
    pipe(fact_to_disp);
    pipe(disp_to_fact);

    // Fibonacci service (id=101)
    int fib_to_disp[2], disp_to_fib[2];
    pipe(fib_to_disp);
    pipe(disp_to_fib);

    // Prime service (id=102)
    int prime_to_disp[2], disp_to_prime[2];
    pipe(prime_to_disp);
    pipe(disp_to_prime);

    // ─────────────────────────────────────────
    //  STEP 2: Fork all children BEFORE the
    //  dispatcher touches any fd.
    // ─────────────────────────────────────────

    pid_t pid_fact  = fork_service<FactorialService>(100, fact_to_disp,  disp_to_fact);
    pid_t pid_fib   = fork_service<FibonacciService>(101, fib_to_disp,   disp_to_fib);
    pid_t pid_prime = fork_service<PrimeService>    (102, prime_to_disp, disp_to_prime);

    // ─────────────────────────────────────────
    //  STEP 3: Parent (dispatcher) — close
    //  the child-side ends of every pipe.
    // ─────────────────────────────────────────

    // Factorial
    close(fact_to_disp[1]);    // child writes here
    close(disp_to_fact[0]);    // child reads here
    // Fibonacci
    close(fib_to_disp[1]);
    close(disp_to_fib[0]);
    // Prime
    close(prime_to_disp[1]);
    close(disp_to_prime[0]);
    // ─────────────────────────────────────────
    //  STEP 4: Build PipeChannels for the
    //  dispatcher side of each service connection.
    // ─────────────────────────────────────────

    // Services
    dispatcher.add_service_channel(100,
        new PipeChannel(fact_to_disp[0],  disp_to_fact[1]));
    dispatcher.add_service_channel(101,
        new PipeChannel(fib_to_disp[0],   disp_to_fib[1]));
    dispatcher.add_service_channel(102,
        new PipeChannel(prime_to_disp[0], disp_to_prime[1]));

    // ─────────────────────────────────────────
    //  STEP 5: Prepare external user IPC (FIFO).
    //  Users are separate processes launched from
    //  their own terminals via user_client.
    // ─────────────────────────────────────────

    const std::vector<int> user_ids = {1, 2,3};
    if (!FifoUserChannel::ensure_fifos(user_ids)) {
        Logger::log_error("Failed to prepare FIFO endpoints for users");
        return 1;
    }

    std::cout << "[Main] Waiting for user clients to connect...\n";
    for (int user_id : user_ids) {
        PipeChannel* user_ch = FifoUserChannel::open_dispatcher_channel(user_id);
        if (user_ch == nullptr) {
            Logger::log_error("Failed to open FIFO channel for user " + std::to_string(user_id));
            return 1;
        }
        dispatcher.add_user_channel(user_id, user_ch);
        std::cout << "[Main] User " << user_id << " connected\n";
    }

    // ─────────────────────────────────────────
    //  STEP 6: Seed graph edges.
    //
    //  Allowed communication paths:
    //    user1 (1)  → dispatcher (0)
    //    user2 (2)  → dispatcher (0)
    //    dispatcher → factorial  (100)
    //    dispatcher → fibonacci  (101)
    //    dispatcher → prime      (102)
    //    factorial  → dispatcher
    //    fibonacci  → dispatcher
    //    prime      → dispatcher
    // ─────────────────────────────────────────

    dispatcher.init_graph({
        {1,   0},    // user1 → dispatcher
        {2,   0},    // user2 → dispatcher
        {0,   100},  // dispatcher → factorial
        {0,   101},  // dispatcher → fibonacci
        {0,   102},  // dispatcher → prime
        {100, 0},    // factorial → dispatcher
        {101, 0},    // fibonacci → dispatcher
        {102, 0},    // prime     → dispatcher
    });

    // ─────────────────────────────────────────
    //  STEP 7: Seed permissions.
    //
    //  user1 (admin): all commands
    //  user2        : fibonacci and prime only
    //  This is the initial policy — user1 can
    //  change it at runtime via GRAPH_UPDATE.
    // ─────────────────────────────────────────

    dispatcher.init_permissions(1, {"factorial", "fibonacci", "prime"});
    dispatcher.init_permissions(2, {"fibonacci", "prime"});

    // ─────────────────────────────────────────
    //  STEP 8: Register services in registry.
    // ─────────────────────────────────────────

    dispatcher.register_service(100, {"factorial"});
    dispatcher.register_service(101, {"fibonacci"});
    dispatcher.register_service(102, {"prime"});

    // ─────────────────────────────────────────
    //  STEP 9: Start the dispatcher loop.
    //  This call blocks until all users disconnect.
    // ─────────────────────────────────────────

    Logger::log_event("All processes forked. Dispatcher entering main loop.");
    dispatcher.start();

    // ─────────────────────────────────────────
    //  STEP 10: Wait for all children to exit.
    // ─────────────────────────────────────────

    waitpid(pid_fact,  nullptr, 0);
    waitpid(pid_fib,   nullptr, 0);
    waitpid(pid_prime, nullptr, 0);
    FifoUserChannel::cleanup_fifos(user_ids);
    Logger::log_event("=== Platform shut down cleanly ===");
    Logger::close();
    return 0;
}
