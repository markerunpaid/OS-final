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
    std::unordered_map<int, std::queue<Task>> task_queue;
    // Phase 2: replace above with:
    // std::priority_queue<Task, std::vector<Task>, TaskComparator> task_queue;

public:
    // Add a task to the back of the queue.
    void push(const Task& task);

    // Remove and return the front task.
    // Caller MUST check empty() first — undefined behaviour if queue is empty.
    Task pop();

    // Return the front task without removing it.
    const Task& peek() const;

    // Returns true if the queue has no tasks.
    bool empty() const;

    // Current number of queued tasks.
    int size() const;

    // Snapshot of all queued tasks (for logging/debug).
    // Does NOT modify the queue.
    std::vector<Task> snapshot() const;
};
