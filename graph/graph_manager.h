#pragma once

// ─────────────────────────────────────────────
//  graph_manager.h
//  Owns the allowed communication graph.
//  An edge (from → to) means "from is permitted
//  to send messages to to".
//
//  The Dispatcher is the only process that should
//  call mutating methods (add/remove).
//  Read-only methods (can_send) are safe to call
//  from any thread inside the dispatcher process.
// ─────────────────────────────────────────────

#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>

class GraphManager {
private:
    // adjacency[from] = set of 'to' node IDs
    std::unordered_map<int, std::unordered_set<int>> adjacency;

public:
    // ── Mutations ────────────────────────────
    // Returns true if the edge was newly added (false if already existed).
    bool add_edge(int from, int to);

    // Returns true if the edge existed and was removed.
    bool remove_edge(int from, int to);

    // Remove all edges touching a node (use when a service goes down).
    void remove_node(int node_id);

    // Erase the entire graph.
    void clear();

    // ── Queries ──────────────────────────────
    // Returns true if (from → to) is a valid edge.
    bool can_send(int from, int to) const;

    // Returns all nodes that `node` can send to.
    std::unordered_set<int> get_neighbors(int node) const;

    // Returns all currently registered node IDs.
    std::vector<int> all_nodes() const;

    // Total number of edges in the graph.
    int edge_count() const;

    // ── Persistence ──────────────────────────
    // File format: one edge per line, "from to\n"
    bool load_from_file(const std::string& filename);
    bool save_to_file(const std::string& filename) const;

    // ── Debug ────────────────────────────────
    // Dumps the full adjacency list to stdout.
    void print_graph() const;
};
