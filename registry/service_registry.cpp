#include "service_registry.h"
#include <iostream>

void ServiceRegistry::register_service(
        int service_id,
        const std::unordered_set<std::string>& commands) {
    ServiceInfo info;
    info.service_id = service_id;
    info.supported_commands = commands;
    info.is_alive = true;

    services[service_id] = info;
    for (const auto& command : commands) {
        command_to_service[command] = service_id;
    }
}

void ServiceRegistry::unregister_service(int service_id) {
    auto it = services.find(service_id);
    if (it == services.end()) {
        return;
    }

    //remove all the commands offered by the service
    for (const auto& command : it->second.supported_commands) {
        auto cmd_it = command_to_service.find(command);
        if (cmd_it != command_to_service.end() && cmd_it->second == service_id) {
            command_to_service.erase(cmd_it);
        }
    }

    //delete the service from services map
    services.erase(it);
}

void ServiceRegistry::set_alive(int service_id, bool alive) {
    auto it = services.find(service_id);
    if (it != services.end()) {
        it->second.is_alive = alive;
    }
}

bool ServiceRegistry::is_service_alive(int service_id) const {
    auto it = services.find(service_id);
    if (it == services.end()) {
        return false;
    }
    return it->second.is_alive;
}

//give service which runs this command, else return -1
int ServiceRegistry::find_service_for_command(
        const std::string& command) const {
    auto it = command_to_service.find(command);
    if (it == command_to_service.end()) {
        return -1;
    }
    return it->second;
}

//tells if there is a *alive* service which offers this command
bool ServiceRegistry::command_available(const std::string& command) const {
    const int service_id = find_service_for_command(command);
    if (service_id == -1) {
        return false;
    }
    return is_service_alive(service_id);
}

std::unordered_map<int, ServiceInfo> ServiceRegistry::list_services() const {
    return services;
}

void ServiceRegistry::print_registry() const {
    for (const auto& [service_id, info] : services) {
        std::cout << "service " << service_id
                  << " alive=" << (info.is_alive ? "yes" : "no")
                  << " commands=";
        bool first = true;
        for (const auto& command : info.supported_commands) {
            if (!first) {
                std::cout << ",";
            }
            std::cout << command;
            first = false;
        }
        std::cout << '\n';
    }
}
