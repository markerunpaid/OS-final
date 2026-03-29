#pragma once

// ─────────────────────────────────────────────
//  permission_manager.h
//  Policy enforcement layer.
//  Answers one question: "Can user X run command Y?"
//
//  This is NOT about process memory isolation —
//  that comes from the OS.  This is deliberate
//  policy: user2 is not allowed to run factorial
//  even if they send the bytes correctly.
// ─────────────────────────────────────────────

#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>

class PermissionManager {
private:
    // permissions[user_id] = set of allowed command names
    std::unordered_map<int, std::unordered_set<std::string>> permissions;

public:
    // ── Mutations ────────────────────────────
    // Grant user_id permission to run command.
    void allow(int user_id, const std::string& command);

    // Revoke that permission.
    void deny(int user_id, const std::string& command);

    // Grant all listed commands in one call.
    void allow_many(int user_id, const std::vector<std::string>& commands);

    // Remove all permissions for a user (e.g. on disconnect).
    void clear_user(int user_id);

    // ── Queries ──────────────────────────────
    // Returns true if user_id is allowed to run command.
    bool can_execute(int user_id, const std::string& command) const;

    // Returns the full set of commands a user can run.
    std::unordered_set<std::string> get_permissions(int user_id) const;

    // ── Debug ────────────────────────────────
    void print_all() const;
};
