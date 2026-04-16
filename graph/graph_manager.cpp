#include "graph_manager.h"
#include <fstream>
#include <iostream>

bool GraphManager::add_edge(int from, int to) {
    auto& neighbors = adjacency[from];
    const auto [_, inserted] = neighbors.insert(to);
    return inserted;
}

bool GraphManager::remove_edge(int from, int to) {
    auto it = adjacency.find(from);
    if (it == adjacency.end()) {
        return false;
    }

    const size_t erased = it->second.erase(to);
    if (it->second.empty()) {
        adjacency.erase(it);
    }

    return erased > 0;
}

void GraphManager::remove_node(int node_id) {
    //remove the node
    adjacency.erase(node_id);

    //remove the node from every node's adjecency list
    for (auto it = adjacency.begin(); it != adjacency.end();) {
        it->second.erase(node_id);
        if (it->second.empty()) {
            it = adjacency.erase(it);
        } else {
            ++it;
        }
    }
}

void GraphManager::clear() {
    adjacency.clear();
}

bool GraphManager::can_send(int from, int to) const {
    auto it = adjacency.find(from);
    if (it == adjacency.end()) {
        return false;
    }
    return it->second.count(to) > 0;
}

//returns adj list of the node
std::unordered_set<int> GraphManager::get_neighbors(int node) const {
    auto it = adjacency.find(node);
    if (it == adjacency.end()) {
        return {};
    }
    return it->second;
}

//returns set of all nodes of the graph
std::vector<int> GraphManager::all_nodes() const {
    std::unordered_set<int> nodes;
    for (const auto& [from, neighbors] : adjacency) {
        nodes.insert(from);
        for (int to : neighbors) {
            nodes.insert(to);
        }
    }
    return std::vector<int>(nodes.begin(), nodes.end());
}


int GraphManager::edge_count() const {
    int total = 0;
    for (const auto& [_, neighbors] : adjacency) {
        total += static_cast<int>(neighbors.size());
    }
    return total;
}

bool GraphManager::load_from_file(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    clear();
    int from = 0;
    int to = 0;
    while (in >> from >> to) {
        add_edge(from, to);
    }
    return true;
}

bool GraphManager::save_to_file(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }

    for (const auto& [from, neighbors] : adjacency) {
        for (int to : neighbors) {
            out << from << ' ' << to << '\n';
        }
    }
    return true;
}

void GraphManager::print_graph() const {
    for (const auto& [from, neighbors] : adjacency) {
        std::cout << from << " -> ";
        bool first = true;
        for (int to : neighbors) {
            if (!first) {
                std::cout << ", ";
            }
            std::cout << to;
            first = false;
        }
        std::cout << '\n';
    }
}
