#include "scheduler.h"
#include <algorithm>

void Scheduler::push(const Task& task) {
    // Add task to the queue for its target service
    task_queue[task.target_service_id].push(task);
}

Task Scheduler::pop(int service_id) {
    // Caller must check empty(service_id) first
    Task t = task_queue[service_id].front();
    task_queue[service_id].pop();
    return t;
}

const Task& Scheduler::peek(int service_id) const {
    // Caller must check empty(service_id) first, this is job of caller(dipatcher) not ours
    return task_queue.at(service_id).front();
}

bool Scheduler::empty(int service_id) const {
    // Check if this service has no tasks
    auto it = task_queue.find(service_id);
    if (it == task_queue.end()) {
        return true;  // Service has never been queued to
    }
    return it->second.empty();
}

bool Scheduler::empty_all() const {
    // Return true only if ALL queues are empty
    for (const auto& pair : task_queue) {
        if (!pair.second.empty()) {
            return false;
        }
    }
    return true;
}

int Scheduler::size(int service_id) const {
    // Return task count for this service
    auto it = task_queue.find(service_id);
    if (it == task_queue.end()) {
        return 0;
    }
    return (int)it->second.size();
}

int Scheduler::size_total() const {
    // Sum of tasks across all service queues
    int total = 0;
    for (const auto& pair : task_queue) {
        total += (int)pair.second.size();
    }
    return total;
}

int Scheduler::next_service_with_tasks() {
    // Round-robin: find next service after last_served_service_id
    // If no service found in forward pass, wrap to beginning
    // Return -1 if all queues are empty
    
    if (task_queue.empty()) {
        return -1;
    }
    
    // Try to find a service with tasks, starting after last_served_service_id
    std::vector<int> service_ids;
    for (const auto& pair : task_queue) {
        if (!pair.second.empty()) {
            service_ids.push_back(pair.first);
        }
    }
    
    if (service_ids.empty()) {
        return -1;  // No service has tasks
    }
    
    // Find position of last_served_service_id in the list
    int start_idx = 0;
    for (size_t i = 0; i < service_ids.size(); ++i) {
        if (service_ids[i] == last_served_service_id) {
            start_idx = (i + 1) % service_ids.size();
            break;
        }
    }
    
    last_served_service_id = service_ids[start_idx];
    return last_served_service_id;
}

//returns the most recent tasks of all the queues
std::vector<Task> Scheduler::snapshot() const {
    // Return a snapshot of all queued tasks without modifying the queues
    std::vector<Task> result;
    for (const auto& pair : task_queue) {
        std::queue<Task> q = pair.second;  // Make a copy of the queue
        while (!q.empty()) {
            result.push_back(q.front());
            q.pop();
        }
    }
    return result;
}
