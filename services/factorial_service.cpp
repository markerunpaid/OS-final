#include "factorial_service.h"
#include <stdexcept>
#include <cstdint>
#include <string>

FactorialService::FactorialService(int id, PipeChannel* ch)
    : ServiceNode(id, ch) {}

std::string FactorialService::execute_task(const Task& task) {
    if (task.args.empty()) {
        throw std::invalid_argument("factorial requires one argument");
    }

    int n = 0;
    try {
        size_t parsed_len = 0;
        n = std::stoi(task.args[0], &parsed_len);
        if (parsed_len != task.args[0].size()) {
            throw std::invalid_argument("trailing characters");
        }
    } catch (const std::invalid_argument&) {
        throw std::invalid_argument("factorial argument must be an integer");
    } catch (const std::out_of_range&) {
        throw std::invalid_argument("factorial argument out of range");
    }

    if (n < 0) {
        throw std::invalid_argument("n must be >= 0");
    }
    if (n > 20) {
        throw std::overflow_error("n must be <= 20");
    }

    uint64_t result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= static_cast<uint64_t>(i);
    }

    return std::to_string(result);
}
