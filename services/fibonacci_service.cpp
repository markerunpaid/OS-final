#include "fibonacci_service.h"
#include <stdexcept>
#include <cstdint>

FibonacciService::FibonacciService(int id, PipeChannel* ch)
    : ServiceNode(id, ch) {}

std::string FibonacciService::execute_task(const Task& task) {
    // TODO:
    // 1. Validate args (same pattern as FactorialService).
    // 2. Parse n from task.args[0].
    // 3. If n > 92, throw std::overflow_error.
    // 4. Compute iteratively (avoid recursion — it's O(2^n)).
    // 5. Return std::to_string(result).
    return "0";
}
