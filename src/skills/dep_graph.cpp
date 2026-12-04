// src/skills/dep_graph.cpp — YOU IMPLEMENT. Spec §6.2.

#include "skills/dep_graph.h"
#include <algorithm>
#include <queue>
#include <unordered_set>
#include <utility>

bool DepGraph::add_node(const std::string& name) {
    if (requires_.count(name) > 0) {
        return false;
    }
    requires_.insert({name, std::vector<std::string>{}});
    return true;
}

bool DepGraph::add_edge(const std::string& from, const std::string& to) {
    if (requires_.count(from) <= 0) {
        return false;
    }
    const std::vector<std::string>& v = requires_.find(from)->second;
    if (std::find(v.begin(), v.end(), to) != v.end()) {
        return false;
    }
    required_by_[to].push_back(from);
    requires_[from].push_back(to);
    return true;
}

bool DepGraph::has_node(const std::string& name) const {
    return requires_.count(name) > 0;
}

std::size_t DepGraph::node_count() const noexcept {
    return requires_.size();
}

const std::vector<std::string>& DepGraph::requirements(const std::string& name) const {
    if (requires_.count(name) <= 0) {
        static const std::vector<std::string> empty;
        return empty;
    }
    return requires_.find(name)->second;
}

bool DepGraph::order_from(const std::string& root, std::vector<std::string>* out,
                          std::string* error) const {
    if (requires_.count(root) <= 0) {
        *error = "unknown: " + root;
        return false;
    }
    out->clear();
    std::vector<std::string> current_path;
    std::unordered_map<std::string, DepGraph::Color> node_colors;
    for (const auto& entry : requires_) {
        node_colors.insert({entry.first, Color::White});
    }
    return dfs(root, node_colors, current_path, out, error);
}

bool DepGraph::dfs(const std::string& node, std::unordered_map<std::string, DepGraph::Color>& color,
            std::vector<std::string>& path, std::vector<std::string>* out,
            std::string* error) const {
    path.push_back(node);
    color[node] = Color::Gray;
    for (const auto& x : requirements(node)) {
        if (requires_.find(x) == requires_.end()) {
            *error = "missing: " + x + " (required by " + node + ")";
            return false;
        }
        if (color[x] == Color::Gray) {
            *error = "cycle: ";
            for (auto it = std::find(path.begin(), path.end(), x); it != path.end(); it++) {
                *error += *it + " -> ";
            }
            *error += x;
            return false;
        }
        if (color[x] == Color::White) {
            if (dfs(x, color, path, out, error) == false) {
                return false;
            }
        }
    }
    color[node] = Color::Black;
    path.pop_back();
    out->push_back(node);
    return true;
}

std::vector<std::string> DepGraph::dependents(const std::string& name) const {
    std::unordered_set<std::string> seen;
    seen.insert(name);
    std::queue<std::pair<std::string, int>> next;
    next.push({name, 0});
    std::vector<std::string> dependList;
    while (!next.empty()) {
        int levelSize = next.size();
        std::vector<std::string> level;
        for (int i = 0; i < levelSize; i++) {
            auto node = next.front();
            next.pop();
            auto it = required_by_.find(node.first);
            if (it == required_by_.end()) {
                continue;
            }
            else {
                for (const auto& neighbor : it->second) {
                    if (!seen.count(neighbor)) {
                        seen.insert(neighbor);
                        level.push_back(neighbor);
                        next.push({neighbor, node.second + 1});
                    }
                }
            }
        }
        std::sort(level.begin(), level.end());
        dependList.insert(dependList.end(), level.begin(), level.end());
    }
    return dependList;
}
