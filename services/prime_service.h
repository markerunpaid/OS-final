#pragma once

// ─────────────────────────────────────────────
//  prime_service.h
//  Handles the "prime" command.
//  Service ID: 102  (defined in main.cpp)
//
//  Expected args: one positive integer n.
//  Returns: "YES" if n is prime, "NO" otherwise.
//  Throws:  std::invalid_argument for bad input.
// ─────────────────────────────────────────────

#include "service_node.h"

class PrimeService : public ServiceNode {
public:
    PrimeService(int id, PipeChannel* ch);

    std::string execute_task(const Task& task) override;

private:
    // Returns true if n is a prime number.
    bool is_prime(int n);
};
