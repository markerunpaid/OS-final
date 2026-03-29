#include "factorial_service.h"
#include <stdexcept>
#include <cstdint>

FactorialService::FactorialService(int id, PipeChannel* ch)
    : ServiceNode(id, ch) {}

std::string FactorialService::execute_task(const Task& task) {
    // TODO:
    // 1. Check task.args.size() >= 1, throw std::invalid_argument if not.
    // 2. Parse task.args[0] as integer n using std::stoi().
    //    Catch std::invalid_argument / std::out_of_range and re-throw
    //    with a clear message.
    // 3. If n < 0, throw std::invalid_argument("n must be >= 0").
    // 4. If n > 20, throw std::overflow_error("n must be <= 20").
    // 5. Compute factorial with a simple loop (use uint64_t).
    // 6. Return std::to_string(result).
    return "0";
}
