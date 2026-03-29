#include "scheduler.h"

void Scheduler::push(const Task& task) {
    // TODO: task_queue.push(task)
}

Task Scheduler::pop() {
    // TODO: capture front, pop, return it
    Task t;
    return t;
}

const Task& Scheduler::peek() const {
    // TODO: return task_queue.front()
    // Caller is responsible for checking empty() first
    return task_queue.front();
}

bool Scheduler::empty() const {
    // TODO: return task_queue.empty()
    return true;
}

int Scheduler::size() const {
    // TODO: return (int)task_queue.size()
    return 0;
}

std::vector<Task> Scheduler::snapshot() const {
    // TODO: copy the underlying queue into a vector without modifying it.
    // Hint: make a copy of task_queue, then repeatedly front()/pop() into the vector.
    return {};
}
