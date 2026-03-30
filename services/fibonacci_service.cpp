#include "fibonacci_service.h"
#include <stdexcept>
#include <cstdint>
#include <string>

FibonacciService::FibonacciService(int id, PipeChannel* ch)
    : ServiceNode(id, ch) {}

std::string FibonacciService::execute_task(const Task& task) {
    if (task.args.empty()) {
        throw std::invalid_argument("fibonacci requires one argument");
    }

    int n = 0;
    try {
        size_t parsed_len = 0;
        n = std::stoi(task.args[0], &parsed_len);
        if (parsed_len != task.args[0].size()) {    //12abc will fail
            throw std::invalid_argument("trailing characters");
        }
    } catch (const std::invalid_argument&) {
        throw std::invalid_argument("fibonacci argument must be an integer");
    } catch (const std::out_of_range&) {
        throw std::invalid_argument("fibonacci argument out of range");
    }

    if (n < 0) {
        throw std::invalid_argument("n must be >= 0");
    }
    if (n > 92) {
        throw std::overflow_error("n must be <= 92");
    }

    if (n == 0) {
        return "0";
    }
    if (n == 1) {
        return "1";
    }

    uint64_t a = 0;
    uint64_t b = 1;
    for (int i = 2; i <= n; ++i) {
        const uint64_t next = a + b;
        a = b;
        b = next;
    }

    return std::to_string(b);
}
