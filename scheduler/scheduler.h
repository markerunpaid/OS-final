#pragma once

// ─────────────────────────────────────────────
//  scheduler.h
//  Holds the queue of Tasks waiting to be sent
//  to a Service.
//
//  Phase 1: plain FIFO (std::queue).
//  The interface is designed so you can swap in
//  a priority queue in Phase 2 without changing
//  any call sites — only this file changes.
// ─────────────────────────────────────────────

#include <queue>
#include <vector>
#include "../common/task.h"
#include <unordered_map>

class Scheduler {
private:
    // Per-service queues: map from service_id to FIFO queue of tasks
    std::unordered_map<int, std::queue<Task>> task_queue;
    // Phase 2: replace each std::queue<Task> with:
    // std::priority_queue<Task, std::vector<Task>, TaskComparator>
    
    // Track last served service for round-robin fairness
    int last_served_service_id = -1;

public:
    // Add a task to the queue for its target service.
    void push(const Task& task);

    // Remove and return the front task from the given service's queue.
    // Caller MUST check empty(service_id) first — undefined behaviour if queue is empty.
    Task pop(int service_id);

    // Return the front task for a service without removing it.
    // Caller MUST check empty(service_id) first.
    const Task& peek(int service_id) const;

    // Returns true if the given service has no queued tasks.
    bool empty(int service_id) const;

    // Returns true if ALL queues are empty.
    bool empty_all() const;

    // Current number of tasks in the given service's queue.
    int size(int service_id) const;

    // Total tasks across all queues.
    int size_total() const;

    // Get the ID of a service that has pending tasks (any service).
    // Uses round-robin to cycle through services fairly.
    // Returns -1 if all queues are empty.
    int next_service_with_tasks();

    // Snapshot of all queued tasks (for logging/debug).
    // Does NOT modify the queues.
    std::vector<Task> snapshot() const;
};
