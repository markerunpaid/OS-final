# IPC Execution Platform - Project Report

Date: April 2, 2026  
Course Context: Operating Systems Project

## 1. Executive Summary

The IPC Execution Platform is a multi-process command execution system built with OS principles: process isolation, inter-process communication (IPC), centralized control, dynamic policy enforcement, scheduling, and observability.

Users submit computational commands, the dispatcher validates authorization and communication rules, services execute tasks, and results are routed back to users. The platform also supports runtime graph and permission updates without restart, making it adaptive and demonstration-ready.

## 2. Project Objectives

- Build a modular process-based architecture.
- Implement reliable IPC across users, dispatcher, and services.
- Enforce security via permission management.
- Enable dynamic communication graph control at runtime.
- Support fair scheduling and fault-aware task dispatch.
- Provide logging and testable behavior for integration validation.

## 3. System Architecture

### 3.1 Core Processes

- Dispatcher (control plane)
- User clients (command producers)
- Service nodes (task executors): factorial, fibonacci, prime

### 3.2 Core Modules

- common: message/task protocol, serializer, command parser, utilities
- ipc: pipe channel + FIFO user channel abstractions
- dispatcher: command handling, validation, task creation, routing, control updates
- graph: runtime edge management (who can communicate with whom)
- auth: per-user command permission enforcement
- registry: command-to-service mapping and service availability tracking
- scheduler: per-service task queues and selection policy
- services: worker execution logic and result/error reporting
- users: interactive command client with control command support
- storage: persistent structured logging

## 4. Functionalities Implemented

### 4.1 Command Processing and Execution

- Parsing user commands into structured command objects.
- Supported compute commands:
  - /factorial n
  - /fibonacci n
  - /prime n
- Conversion from command to scheduled task and service dispatch.
- Result propagation back to the originating user.

### 4.2 IPC Communication

- Length-prefixed framed message transport for reliable stream parsing.
- Shared serializer/deserializer contract for Message and Task payloads.
- Dispatcher-service communication over pipes.
- External user client communication via named FIFOs.

### 4.3 Access and Control Plane

- Permission enforcement per user per command.
- Runtime graph control:
  - add/remove communication edges
- Runtime permission control:
  - allow/deny command permissions
- Admin-only gating for control operations.

### 4.4 Scheduling and Routing

- Per-service task queues for parallel service progress.
- Service-aware task selection policy.
- Decoupled dispatching from specific hardcoded service paths.

### 4.5 Reliability and Observability

- Structured event logging for auth, task lifecycle, graph updates, and failures.
- Graceful error propagation for denied or unroutable requests.
- Service availability tracking and safe behavior during channel failure.

### 4.6 Process and Demo Workflow

- Main process orchestration for dispatcher and service lifecycle.
- Separate interactive user_client executable for multi-terminal operation.
- Reproducible test and demo scripts.

## 5. Challenges Faced and Solutions Applied

### Challenge 1: IPC Message Boundary Errors in Stream Channels

Problem:
Pipe streams do not preserve message boundaries, causing partial reads and malformed payload interpretation.

Solution:
Implemented a fixed 4-byte big-endian length prefix before each payload and complete read/write helper logic to guarantee framed message reconstruction.

Impact:
Stable and deterministic message transport across all process links.

### Challenge 3: Balancing Throughput Across Multiple Services

Problem:
earlier the next_service_with_task was exhausting one service and then moving to other causing starvation of other services, 

Solution:
then we used round robin style scheduler which returned task from different service each time


### Challenge 4: Runtime Control Updates Without Restart

Problem:
Graph and permission changes needed to become effective immediately while remaining safe.

Solution:
Added explicit control message flow in dispatcher with strict admin authorization checks, state updates, and user acknowledgements.

Impact:
Live policy reconfiguration with secure boundaries.


### Challenge 6: Fault Handling and Service Unavailability

Problem:
Broken channels or failed services can stall or crash dispatch flow.

Solution:
Added service availability tracking, fail-safe checks before dispatch, and explicit user-facing errors when service paths are unavailable.

Impact:
Graceful degradation instead of system-wide failure.



## 6. Improvisations and Enhancements

The following improvements were introduced beyond initial basic pipeline expectations:

- Switched to per-service scheduler queues for better fairness and throughput.
- Added named FIFO-based external user channel model for realistic multi-terminal operation.
- Implemented admin-only runtime graph and permission controls for live policy management.
- Enhanced error messages and control acknowledgements for operational clarity.
- Added structured logging for post-run analysis, debugging, and demo evidence.
- Created staged test executables (IPC smoke, pipeline, graph control, permission control) for incremental verification.
- Improved process cleanup and teardown behavior for demo stability.

## 7. Testing and Validation Summary

Executed validation stages included:

- IPC smoke test: transport and serializer round-trip behavior
- Day 3 pipeline test: command -> validate -> schedule -> execute -> return
- Day 5 graph control test: runtime route blocking/unblocking
- Day 5 permission control test: runtime allow/revoke with admin checks

Observed outcomes:

- Correctness of command execution paths
- Correct enforcement of authorization and routing policy
- Reliable runtime control mutation behavior
- Stable end-to-end operation in multi-process mode

## 8. Final Deliverables

- Executables:
  - platform
  - user_client
- Core modules: common, ipc, dispatcher, graph, auth, registry, scheduler, services, users, storage
- Scripts and tests for demonstration and verification
- Presentation and report documentation

## 9. Key Learnings

- Interface contracts must be finalized early in distributed teams.
- Modular control-plane design reduces coupling and integration risk.
- Incremental test layers are essential for IPC-heavy systems.
- Runtime policy controls are powerful only when strongly authenticated.
- Observability (logs + clear errors) significantly reduces integration time.

## 10. Conclusion

The project successfully delivered a robust IPC-driven execution platform aligned with core operating system concepts. It demonstrates process orchestration, secure policy enforcement, dynamic routing, concurrent dispatch, and reliable inter-process communication. Through iterative testing and targeted improvisations, the platform reached a stable, presentable, and extensible final state suitable for demonstration and evaluation.
