#pragma once

// ─────────────────────────────────────────────
//  service_registry.h
//  The Dispatcher's directory of all running
//  services.  The Dispatcher never asks the user
//  which service to target — it resolves the
//  service automatically from the command name.
//
//  Services register themselves at startup by
//  sending a CONTROL message to the Dispatcher.
// ─────────────────────────────────────────────

#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>

struct ServiceInfo {
    int                              service_id;
    std::unordered_set<std::string>  supported_commands;
    bool                             is_alive;
    // Extend later with: last_heartbeat, load, capacity
};

class ServiceRegistry {
private:
    // service_id → ServiceInfo
    std::unordered_map<int, ServiceInfo> services;

    // command_name → service_id (fast reverse lookup)
    std::unordered_map<std::string, int> command_to_service;

public:
    // ── Registration ─────────────────────────
    // Called once per service at startup.
    // Registers the service and all its commands.
    void register_service(int service_id,
                          const std::unordered_set<std::string>& commands);

    // Remove service and all its command mappings.
    void unregister_service(int service_id);

    // ── Liveness ─────────────────────────────
    // Mark a service as alive or dead (heartbeat / crash detection).
    void set_alive(int service_id, bool alive);
    bool is_service_alive(int service_id) const;

    // ── Routing ──────────────────────────────
    // Returns service_id that handles `command`.
    // Returns -1 if no service is registered for that command.
    int find_service_for_command(const std::string& command) const;

    // Returns true if at least one alive service handles `command`.
    bool command_available(const std::string& command) const;

    // ── Introspection ────────────────────────
    std::unordered_map<int, ServiceInfo> list_services() const;

    // ── Debug ────────────────────────────────
    void print_registry() const;
};
