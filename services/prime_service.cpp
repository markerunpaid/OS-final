#include "prime_service.h"
#include <stdexcept>

PrimeService::PrimeService(int id, PipeChannel* ch)
    : ServiceNode(id, ch) {}

std::string PrimeService::execute_task(const Task& task) {
    // TODO:
    // 1. Validate and parse args[0] as integer n.
    // 2. If n < 2, return "NO" directly (2 is the smallest prime).
    // 3. Return is_prime(n) ? "YES" : "NO"
    return "NO";
}

bool PrimeService::is_prime(int n) {
    // TODO: trial division up to sqrt(n).
    // Return false for n < 2.
    return false;
}
