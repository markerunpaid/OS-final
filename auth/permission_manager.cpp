#include "permission_manager.h"
#include <iostream>

void PermissionManager::allow(int user_id, const std::string& command) {
    permissions[user_id].insert(command);
}

void PermissionManager::deny(int user_id, const std::string& command) {
    auto it = permissions.find(user_id);
    if (it == permissions.end()) {
        return;
    }

    it->second.erase(command);
    if (it->second.empty()) {
        permissions.erase(it);
    }
}

void PermissionManager::allow_many(int user_id,
                                   const std::vector<std::string>& commands) {
    for (const auto& command : commands) {
        allow(user_id, command);
    }
}

void PermissionManager::clear_user(int user_id) {
    permissions.erase(user_id);
}

bool PermissionManager::can_execute(int user_id,
                                    const std::string& command) const {
    auto it = permissions.find(user_id);
    if (it == permissions.end()) {
        return false;
    }
    return it->second.count(command) > 0;
}

std::unordered_set<std::string>
PermissionManager::get_permissions(int user_id) const {
    auto it = permissions.find(user_id);
    if (it == permissions.end()) {
        return {};
    }
    return it->second;
}

void PermissionManager::print_all() const {
    for (const auto& [user_id, commands] : permissions) {
        std::cout << "user " << user_id << ": ";
        bool first = true;
        for (const auto& command : commands) {
            if (!first) {
                std::cout << ", ";
            }
            std::cout << command;
            first = false;
        }
        std::cout << '\n';
    }
}
