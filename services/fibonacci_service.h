#pragma once

// ─────────────────────────────────────────────
//  fibonacci_service.h
//  Handles the "fibonacci" command.
//  Service ID: 101  (defined in main.cpp)
//
//  Expected args: one non-negative integer n.
//  Returns: the nth Fibonacci number as a string.
//  Convention: fib(0)=0, fib(1)=1, fib(2)=1, ...
//  Throws:  std::invalid_argument for bad input.
//           std::overflow_error if n > 92 (uint64 limit).
// ─────────────────────────────────────────────

#include "service_node.h"

class FibonacciService : public ServiceNode {
public:
    FibonacciService(int id, PipeChannel* ch);

    std::string execute_task(const Task& task) override;
};
