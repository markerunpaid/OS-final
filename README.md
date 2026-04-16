# IPC Execution Platform

A multi-process execution platform where users submit commands to a dispatcher,
which validates permissions, routes tasks through a dynamically configurable
communication graph, schedules work across isolated service processes via IPC,
and returns results with full logging.

---

## Project Structure

```
ipc_platform/
├── main.cpp                      ← Process orchestrator (fork + pipe setup)
├── Makefile
│
├── common/                       ← Shared protocol — ALL teammates depend on this
│   ├── enums.h                   ← MessageType, TaskStatus, NodeType
│   ├── message.h                 ← Message struct (universal IPC unit)
│   ├── task.h                    ← Task struct (unit of work)
│   ├── command.h / .cpp          ← Command parser (/factorial 5 → Command)
│   ├── serializer.h / .cpp       ← Message ↔ string wire format
│   └── utils.h / .cpp            ← now_ms(), next_id(), trim(), etc.
│
├── graph/
│   ├── graph_manager.h / .cpp    ← Communication edge store + runtime add/remove
│
├── auth/
│   ├── permission_manager.h / .cpp ← Per-user command permissions
│
├── registry/
│   ├── service_registry.h / .cpp ← Service directory + command→service routing
│
├── scheduler/
│   ├── scheduler.h / .cpp        ← FIFO task queue (swap to priority queue in Phase 2)
│
├── ipc/
│   ├── ipc_channel.h             ← Abstract interface (send/receive/close)
│   ├── pipe_channel.h / .cpp     ← Concrete: UNIX pipes with 4-byte length prefix
│
├── dispatcher/
│   ├── dispatcher.h / .cpp       ← Central process: parse→validate→schedule→route
│
├── services/
│   ├── service_node.h / .cpp     ← Base class: IPC loop + send_result/send_error
│   ├── factorial_service.h / .cpp
│   ├── fibonacci_service.h / .cpp
│   └── prime_service.h / .cpp
│
├── users/
│   └── user_node.h / .cpp        ← User process: stdin → pipe → dispatcher → print
│
├── storage/
│   ├── logger.h / .cpp           ← Timestamped append-only event log
│
└── scripts/
    ├── test_ipc.cpp              ← Phase 1 smoke test (build this first)
    └── demo.sh                   ← Demo scenario runner
```

---

## Node ID Assignments

| Node            | ID  |
|-----------------|-----|
| Dispatcher      | 0   |
| User 1 (admin)  | 1   |
| User 2          | 2   |
| FactorialService| 100 |
| FibonacciService| 101 |
| PrimeService    | 102 |

These constants are used everywhere. Do not change them after Day 1.

---

## Wire Protocol

Every message on every pipe uses the same framing:

```
[ 4 bytes: payload length, big-endian uint32 ][ payload bytes ]
```

The payload is a pipe-delimited string produced by `Serializer`:

```
Message: msg_id|from_id|to_id|type_int|payload|timestamp
Task:    task_id|user_id|svc_id|cmd|arg1,arg2,...|priority|status_int|retries|created_at
```

**Do not change this format after Day 1.** All three teammates depend on it.

---

## Result / Error Payload Convention

When a service sends a RESULT or ERROR message back to the dispatcher,
the payload field carries:

```
task_id|user_id|result_string
```

The dispatcher extracts `user_id` from this to know which user to forward to.

---

## Initial Graph (hardcoded in main.cpp)

```
user1 (1) ──────────────→ dispatcher (0)
user2 (2) ──────────────→ dispatcher (0)
dispatcher (0) ─────────→ factorial  (100)
dispatcher (0) ─────────→ fibonacci  (101)
dispatcher (0) ─────────→ prime      (102)
factorial  (100) ────────→ dispatcher (0)
fibonacci  (101) ────────→ dispatcher (0)
prime      (102) ────────→ dispatcher (0)
```

Edges can be added/removed at runtime by user1 (admin) via `/graph add X Y`
or `/graph remove X Y`.

---

## Initial Permissions (hardcoded in main.cpp)

| User   | Allowed Commands              |
|--------|-------------------------------|
| user1  | factorial, fibonacci, prime   |
| user2  | fibonacci, prime              |

---

## Build & Run

```bash
# Build everything
make

# Run platform (dispatcher + services)
./platform

# In separate terminals, run users independently:
./user_client 1 --admin
./user_client 2

# Phase 1 smoke test (build this FIRST on Day 1)
make test_ipc
```

### Multi-Terminal Launch (Recommended)

Use three terminals so each user has isolated stdin:

```bash
# Terminal A
./platform

# Terminal B
./user_client 1 --admin

# Terminal C
./user_client 2
```

This avoids shared-stdin behavior and ensures `/exit` only exits the user
terminal where it is typed.

---

## Team Split

### Person 1 — Core Control Plane
**Files to implement:**
- `common/command.cpp`         — Command::parse()
- `common/utils.cpp`           — now_ms(), next_id(), trim()
- `graph/graph_manager.cpp`    — All methods
- `auth/permission_manager.cpp`— All methods
- `registry/service_registry.cpp` — All methods
- `scheduler/scheduler.cpp`    — All methods
- `dispatcher/dispatcher.cpp`  — All methods

**You also own the final `main.cpp` integration.**

**Milestone:** Dispatcher receives a hardcoded COMMAND Message and
produces a TASK Message — no user or service processes needed yet.

---

### Person 2 — IPC + Services
**Files to implement:**
- `common/serializer.cpp`          — serialize/deserialize Message and Task
- `ipc/pipe_channel.cpp`           — write_all(), read_all(), send_message(), receive_message()
- `services/service_node.cpp`      — start(), listen_for_tasks(), send_result(), send_error()
- `services/factorial_service.cpp` — execute_task()
- `services/fibonacci_service.cpp` — execute_task()
- `services/prime_service.cpp`     — execute_task() + is_prime()

**Milestone:** `make test_ipc` passes. Then one service process receives
a Task Message and sends back a RESULT Message.

---

### Person 3 — User Side + Storage + Demo
**Files to implement:**
- `users/user_node.cpp`    — start(), send_command(), send_graph_update(), receive_response(), display_message()
- `storage/logger.cpp`     — All methods

**You also own:**
- `scripts/demo.sh`        — The full demo scenario
- Integration testing across all three modules

**Milestone:** User process reads `/factorial 5` from stdin, sends it,
and prints the result when it arrives back.

---

## Build Order (Day by Day)

### Day 1 — Protocol + IPC (Person 2 leads, everyone agrees)
- Freeze `enums.h`, `message.h`, `task.h` — no changes after this
- Implement `serializer.cpp` and `utils.cpp`
- Implement `pipe_channel.cpp`
- Run `make test_ipc` — must pass before moving on

### Day 2 — Dispatcher skeleton + one service (Person 1 + 2)
- Person 1: `graph_manager`, `permission_manager`, `service_registry`, `scheduler`
- Person 2: `service_node` base + `factorial_service`
- End of day: dispatcher can receive a Message, validate it, and route to factorial

### Day 3 — Full dispatch loop + second service (All)
- Person 1: complete `dispatcher.cpp` dispatch loop using `select()`
- Person 2: add `fibonacci_service` and `prime_service`
- Person 3: implement `logger.cpp` — needed for debugging from here on
- End of day: full pipeline works (no user process yet — hardcode test input)

### Day 4 — User process + full pipeline (Person 3 leads)
- Person 3: implement `user_node.cpp`
- All: wire everything together in `main.cpp`
- End of day: type `/factorial 5` in a terminal, get `120` back

### Day 5 — Dynamic graph control (Person 1 leads)
- `handle_graph_update()` in dispatcher
- `send_graph_update()` in user_node
- Test: remove fibonacci edge → command rejected → add back → works
- This is your demo's centrepiece

### Day 6 — Integration + Demo Polish (Person 3 leads)
- End-to-end demo run with all 5 processes
- Clean error messages ("Permission denied for user2 on command factorial")
- Fix any pipe teardown / zombie process issues
- Run `scripts/demo.sh`

### Day 7 — Buffer
- Fix whatever broke
- Optional: add a fourth service (e.g. GCD)

---

## Critical Integration Rules

1. **Message format is frozen after Day 1.** Any change breaks all three teammates.
2. **Never call service functions directly.** Everything travels as a serialized Message.
3. **The dispatcher is the only process that calls GraphManager and PermissionManager.**
4. **Every result payload must include `task_id|user_id|result`** so the dispatcher
   knows which user to forward to.
5. **Close unused pipe ends immediately after fork** or you will get blocking reads
   that never return (the most common bug in pipe-based systems).

---

## Common Bugs to Avoid

| Bug | Cause | Fix |
|-----|-------|-----|
| `receive_message()` blocks forever | Forgot to close unused pipe end after fork | Close ALL unused fds in BOTH parent and child immediately after fork |
| Garbled messages | Partial write/read | Use `write_all()` / `read_all()` with the 4-byte length prefix |
| select() returns but no data | Stale fd in fd_set | Rebuild fd_set from scratch every iteration |
| Zombie child processes | Parent never calls waitpid | Call `waitpid()` for every forked PID in main |
| Dispatcher sends to wrong user | No `user_id` in result payload | Always include `user_id` in the result payload from services |

---

## Demo Scenario (Viva)

Run these steps in order. Each step proves a different system property.

```
1. /factorial 5          →  120              (routing + execution)
2. /fibonacci 8          →  21               (second service, separate process)
3. /prime 97             →  YES              (third service)
4. user2: /factorial 10  →  Permission denied (access control)
5. user1: /graph remove 0 101               (dynamic graph update)
6. /fibonacci 8          →  Rejected: no route to fibonacci_service
7. user1: /graph add 0 101                  (graph restored)
8. /fibonacci 8          →  21              (works again)
```

This shows in 60 seconds: process isolation, IPC routing, permission enforcement,
dynamic graph reconfiguration, and service independence.

---

## Viva Description

> "A multi-process execution platform where users submit commands to a central
> dispatcher process, which validates permissions against a policy layer, checks
> a live communication graph before every routing decision, enqueues work through
> a scheduler, sends serialized Task messages to isolated service processes via
> UNIX pipes, and routes results back to the originating user — with the
> communication graph reconfigurable at runtime without restarting any process."
