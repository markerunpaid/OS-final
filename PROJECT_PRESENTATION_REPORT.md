# IPC Execution Platform - Project Presentation Report

## Slide 1: Project Title

IPC Execution Platform

Team objective: build a multi-process command execution platform where users submit commands, dispatcher validates policy and routing, services execute work through IPC, and results are returned with logs.

Core commands delivered:
- `/factorial n`
- `/fibonacci n`
- `/prime n`

---

## Slide 2: Problem Statement and Goals

What we wanted to build:
- A modular OS-style platform with clear process boundaries.
- Reliable IPC communication between users, dispatcher, and services.
- Runtime control over communication graph and permissions.
- Strong observability through structured logging.

Key non-functional goals:
- Fault tolerance for service/channel failure.
- Clear error handling and policy enforcement.
- Reproducible testing day-by-day.

---

## Slide 3: System Architecture

Processes and roles:
- Dispatcher (`NodeID 0`): central control plane.
- Users (`NodeID 1`, `2`): command producers.
- Services (`NodeID 100`, `101`, `102`): factorial, fibonacci, prime executors.

IPC model:
- Service links use UNIX pipes with framed payloads.
- External user clients connect through named FIFOs.
- All payloads use shared serializer format.

Control layers:
- Graph manager controls who can talk to whom.
- Permission manager controls who can execute what.
- Service registry maps command -> service and tracks service health.
- Scheduler queues tasks per service and dispatches fairly.

---

## Slide 4: Day 1 - Protocol and IPC Foundation

Phase focus:
- Freeze shared protocol so all modules can integrate safely.

Implemented:
- Shared message/task formats (`common/message.h`, `common/task.h`, `common/enums.h`).
- Serializer and deserializer (`common/serializer.cpp`).
- Utility primitives (`common/utils.cpp`) like IDs and timestamps.
- Pipe transport with length-prefixed framing (`ipc/pipe_channel.cpp`).

Validation:
- `make test_ipc` verified parent-child send/receive round trip.

Problems faced:
- Risk of protocol drift between teammates.
- Message boundary issues in stream pipes.

How we solved them:
- Froze wire format early and treated it as contract.
- Added explicit 4-byte length prefix framing before payload.

---

## Slide 5: Day 2 - Dispatcher Skeleton and First Service

Phase focus:
- Build control-plane skeleton and connect one service path end-to-end.

Implemented:
- Graph, permission, registry, and scheduler core modules.
- Base service node loop.
- Factorial service execution path.

Outcome:
- Dispatcher could parse command, validate rules, create task, and route to factorial.

Problems faced:
- Early coupling risk between validation, routing, and service execution.
- Need for clear boundaries among modules.

How we solved them:
- Kept strict responsibilities per module (auth vs graph vs registry vs scheduler).
- Used dispatcher as orchestrator only, not calculator.

---

## Slide 6: Day 3 - Full Dispatch Pipeline

Phase focus:
- Complete concurrent dispatch loop and enable all services.

Implemented:
- Full dispatcher event loop with `select()` over user and service channels.
- Added fibonacci and prime services.
- Added logger subsystem for events, task lifecycle, auth, graph updates, and errors.
- End-to-end test harness for all three services.

Validation:
- `make test_day3` scenario checks:
  - `/factorial 5 -> 120`
  - `/fibonacci 10 -> 55`
  - `/prime 97 -> YES`

Problems faced:
- Multiplexing multiple channels safely.
- Handling disconnects and broken service channels without crashing.

How we solved them:
- Used `select()` plus channel-open checks on each cycle.
- Marked failed services as unavailable and returned clean user-facing errors.

---

## Slide 7: Day 4 - User Process and Full Interactive Flow

Phase focus:
- Enable real user interaction in separate terminals.

Implemented:
- Interactive `user_client` process with command input/output loop.
- Admin-only commands for graph and permission updates (`/graph`, `/perm`).
- FIFO-based channel integration between external users and dispatcher.

Outcome:
- Real multi-terminal usage became possible:
  - one terminal for platform
  - separate terminals for each user client

Problems faced:
- Shared-stdin and terminal interaction conflicts in multi-process demos.
- Need to decouple user lifecycle from main orchestrator process.

How we solved them:
- Moved users to separate `user_client` executable.
- Used named FIFOs so platform and users can run independently.

---

## Slide 8: Day 5 - Runtime Control (Graph + Permissions)

Phase focus:
- Make runtime policy changes first-class platform features.

Implemented:
- Dispatcher handling for graph updates (`add/remove edges`).
- Dispatcher handling for permission updates (`allow/deny command`).
- Admin authorization checks for control messages.
- User-facing control acknowledgements and error messages.

Validation:
- `make test_day5` checks dynamic graph behavior:
  - remove edge `0 -> 101` then fibonacci command is rejected
  - add edge back then fibonacci succeeds
  - non-admin graph update is denied
- `make test_day5_perm` checks dynamic permission behavior:
  - user2 denied factorial
  - admin grants permission -> user2 succeeds
  - admin revokes permission -> user2 denied again

Problems faced:
- Ensuring runtime updates are secure and immediately effective.
- Preventing control-plane misuse by non-admin users.

How we solved them:
- Enforced admin checks in dispatcher before applying updates.
- Returned explicit `CONTROL` acks and `ERROR` responses for transparency.

---

## Slide 9: Day 6 - Integration, Demo, and Stability

Phase focus:
- End-to-end reliability and presentable workflow.

Implemented:
- Full process orchestration in `main.cpp`.
- Demo scenario script (`scripts/demo.sh`) describing staged walkthrough.
- Improved structured log output (`platform.log`) for debugging and demo proof.

Problems faced:
- Teardown and process cleanup consistency.
- Environment differences (Windows shell vs Linux tooling).

How we solved them:
- Explicit process wait/cleanup flow and FIFO cleanup hooks.
- Standardized build/test through WSL when native `make` is unavailable on Windows.

---

## Slide 10: Day 7 - Buffer and Hardening

Phase focus:
- Stabilization and optional extension.

Implemented / reviewed:
- Regression checks on all day tests.
- Minor behavior and message consistency checks.
- Prepared design path for adding extra services if needed.

Problems faced:
- Last-mile integration surprises and edge-case handling.

How we solved them:
- Reserved explicit buffer day for fixes and confidence testing.

---

## Slide 11: Major Technical Challenges and Solutions

Challenge 1: Reliable IPC framing
- Solution: fixed length-prefixed protocol and shared serializer contract.

Challenge 2: Fair scheduling across services
- Solution: per-service queues in scheduler (`service_id -> queue<Task>`) with round-robin service selection.

Challenge 3: Runtime policy changes without restart
- Solution: graph and permission update message paths in dispatcher with admin gating.

Challenge 4: Fault handling in distributed processes
- Solution: service health tracking, channel checks, explicit user error propagation.

Challenge 5: Cross-environment development friction
- Solution: WSL-based build and test workflow when working from Windows.

---

## Slide 12: Testing Strategy and Evidence

Test stages used:
- IPC smoke test: `make test_ipc`
- Day 3 pipeline test: `make test_day3`
- Day 5 graph control test: `make test_day5`
- Day 5 permission control test: `make test_day5_perm`

Coverage highlights:
- Message transport correctness.
- Command parse/validate/route/execute/return pipeline.
- Runtime graph mutation behavior.
- Runtime permission mutation behavior.
- Admin-only control restrictions.

---

## Slide 13: Final Deliverables

Executable targets:
- `platform`
- `user_client`

Core subsystems delivered:
- Common protocol + serializer
- Dispatcher control plane
- IPC transport (pipes + FIFO user channels)
- Service execution nodes (factorial/fibonacci/prime)
- User command client
- Logging and demo scripts

---

## Slide 14: Key Learnings

- Freeze interface contracts early in distributed teams.
- Keep control-plane logic centralized but modular.
- Build tests in incremental layers (transport -> pipeline -> policy).
- Make operational controls (graph/permission) observable and auditable.
- Reserve explicit buffer time for integration surprises.

---

## Slide 15: Suggested Live Demo Flow

1. Start `platform`.
2. Open user1 as admin and user2 as normal user.
3. Run normal commands (`/factorial`, `/fibonacci`, `/prime`).
4. Show permission denial for user2 on factorial.
5. Grant permission using `/perm allow 2 factorial`, retry successfully.
6. Remove graph edge to fibonacci and show rejection.
7. Add edge back and show success.
8. End with logs showing task, auth, graph, and control events.

This sequence demonstrates correctness, security controls, and runtime adaptability in one coherent story.
