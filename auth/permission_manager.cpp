#include "permission_manager.h"
#include <iostream>

void PermissionManager::allow(int user_id, const std::string& command) {
    // TODO: insert command into permissions[user_id]
}

void PermissionManager::deny(int user_id, const std::string& command) {
    // TODO: erase command from permissions[user_id]
    // If the set becomes empty, erase the key too
}

void PermissionManager::allow_many(int user_id,
                                   const std::vector<std::string>& commands) {
    // TODO: call allow() for each command in the vector
}

void PermissionManager::clear_user(int user_id) {
    // TODO: erase permissions[user_id]
}

bool PermissionManager::can_execute(int user_id,
                                    const std::string& command) const {
    // TODO: return true if permissions[user_id] contains command
    return false;
}

std::unordered_set<std::string>
PermissionManager::get_permissions(int user_id) const {
    // TODO: return permissions[user_id] if exists, else empty set
    return {};
}

void PermissionManager::print_all() const {
    // TODO: print each user and their allowed commands for debugging
}
