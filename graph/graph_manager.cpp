#include "graph_manager.h"
#include <fstream>
#include <iostream>

bool GraphManager::add_edge(int from, int to) {
    // TODO: insert (from → to) into adjacency map.
    // Return true only if the edge did not already exist.
    return false;
}

bool GraphManager::remove_edge(int from, int to) {
    // TODO: erase 'to' from adjacency[from].
    // If adjacency[from] becomes empty, erase the key too.
    // Return true only if the edge existed.
    return false;
}

void GraphManager::remove_node(int node_id) {
    // TODO: erase adjacency[node_id] (outgoing edges).
    // Also iterate over every other node and erase node_id
    // from their neighbor sets (incoming edges).
}

void GraphManager::clear() {
    // TODO: adjacency.clear()
}

bool GraphManager::can_send(int from, int to) const {
    // TODO: return adjacency.count(from) && adjacency.at(from).count(to)
    return false;
}

std::unordered_set<int> GraphManager::get_neighbors(int node) const {
    // TODO: return adjacency.at(node) if exists, else empty set
    return {};
}

std::vector<int> GraphManager::all_nodes() const {
    // TODO: collect all keys from adjacency into a vector and return
    return {};
}

int GraphManager::edge_count() const {
    // TODO: sum the size of every neighbor set
    return 0;
}

bool GraphManager::load_from_file(const std::string& filename) {
    // TODO: open file, read "from to" pairs line by line,
    // call add_edge for each. Return false on open failure.
    return false;
}

bool GraphManager::save_to_file(const std::string& filename) const {
    // TODO: open file for writing, emit "from to\n" for every edge.
    // Return false on open failure.
    return false;
}

void GraphManager::print_graph() const {
    // TODO: print each node and its neighbors to stdout for debugging
}
