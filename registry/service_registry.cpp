#include "service_registry.h"
#include <iostream>

void ServiceRegistry::register_service(
        int service_id,
        const std::unordered_set<std::string>& commands) {
    // TODO:
    // 1. Build a ServiceInfo and insert into services[service_id].
    // 2. For each command, insert command → service_id into command_to_service.
    // 3. Mark is_alive = true.
}

void ServiceRegistry::unregister_service(int service_id) {
    // TODO:
    // 1. Find the ServiceInfo (return early if not found).
    // 2. Erase all command entries from command_to_service.
    // 3. Erase the service from services.
}

void ServiceRegistry::set_alive(int service_id, bool alive) {
    // TODO: update services[service_id].is_alive
}

bool ServiceRegistry::is_service_alive(int service_id) const {
    // TODO: return services[service_id].is_alive (false if not found)
    return false;
}

int ServiceRegistry::find_service_for_command(
        const std::string& command) const {
    // TODO: look up command_to_service, return -1 if not found
    return -1;
}

bool ServiceRegistry::command_available(const std::string& command) const {
    // TODO:
    // 1. Find service_id via find_service_for_command.
    // 2. Return false if -1.
    // 3. Return is_service_alive(service_id).
    return false;
}

std::unordered_map<int, ServiceInfo> ServiceRegistry::list_services() const {
    // TODO: return a copy of services
    return {};
}

void ServiceRegistry::print_registry() const {
    // TODO: print each service and its supported commands
}
