#pragma once

// ─────────────────────────────────────────────
//  factorial_service.h
//  Handles the "factorial" command.
//  Service ID: 100  (defined in main.cpp)
//
//  Expected args: one non-negative integer n.
//  Returns: std::to_string(n!)
//  Throws:  std::invalid_argument if n is missing,
//           non-numeric, or negative.
//           std::overflow_error if n > 20 (uint64 limit).
// ─────────────────────────────────────────────

#include "service_node.h"

class FactorialService : public ServiceNode {
public:
    FactorialService(int id, PipeChannel* ch);

    std::string execute_task(const Task& task) override;
};
