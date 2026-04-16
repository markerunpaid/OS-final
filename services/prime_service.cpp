#include "prime_service.h"
#include <stdexcept>
#include <string>

PrimeService::PrimeService(int id, PipeChannel* ch)
    : ServiceNode(id, ch) {}

std::string PrimeService::execute_task(const Task& task) {
    if (task.args.empty()) {
        throw std::invalid_argument("prime requires one argument");
    }

    int n = 0;
    try {
        size_t parsed_len = 0;
        n = std::stoi(task.args[0], &parsed_len);
        if (parsed_len != task.args[0].size()) {
            throw std::invalid_argument("trailing characters");
        }
    } catch (const std::invalid_argument&) {
        throw std::invalid_argument("prime argument must be an integer");
    } catch (const std::out_of_range&) {
        throw std::invalid_argument("prime argument out of range");
    }

    if (n < 2) {
        return "NO";
    }

    return is_prime(n) ? "YES" : "NO";
}

bool PrimeService::is_prime(int n) {
    if (n < 2) {
        return false;
    }
    if (n == 2) {
        return true;
    }
    if (n % 2 == 0) {
        return false;
    }

    for (int d = 3; static_cast<long long>(d) * d <= n; d += 2) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}
