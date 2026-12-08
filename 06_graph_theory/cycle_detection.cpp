/*
    Algorithm: Cycle Detection (Directed & Undirected Graphs)

    Description:
    1. Directed graph: 3-color DFS (0 = unvisited, 1 = on stack, 2 = done) + cycle extraction.
    2. Undirected graph: DFS tracking parent vertex (edge to visited non-parent => cycle).

    When to Use:
    - Checking if a graph is a DAG or tree, or printing any cycle.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Self-loops (u -> u) and parallel edges in undirected graphs:
      For parallel edges in undirected graphs, track `parent_edge_id` instead of `parent_vertex`.

    Related: 06_graph_theory/topological_sort.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

bool has_cycle_directed(int n, const std::vector<std::vector<int>>& adj,
                        std::vector<int>* cycle_out = nullptr) {
    std::vector<int> color(n, 0), parent(n, -1);
    int cyc_start = -1, cyc_end = -1;

    auto dfs = [&](auto&& self, int u) -> bool {
        color[u] = 1;
        for (int v : adj[u]) {
            if (color[v] == 1) {
                cyc_start = v;
                cyc_end = u;
                return true;
            }
            if (color[v] == 0) {
                parent[v] = u;
                if (self(self, v)) return true;
            }
        }
        color[u] = 2;
        return false;
    };

    for (int i = 0; i < n; ++i) {
        if (color[i] == 0 && dfs(dfs, i)) {
            if (cycle_out) {
                cycle_out->clear();
                cycle_out->push_back(cyc_start);
                for (int cur = cyc_end; cur != cyc_start; cur = parent[cur]) {
                    cycle_out->push_back(cur);
                }
                cycle_out->push_back(cyc_start);
                std::reverse(cycle_out->begin(), cycle_out->end());
            }
            return true;
        }
    }
    return false;
}

bool has_cycle_undirected(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<bool> vis(n, false);
    auto dfs = [&](auto&& self, int u, int p) -> bool {
        vis[u] = true;
        for (int v : adj[u]) {
            if (v == p) continue;
            if (vis[v] || self(self, v, u)) return true;
        }
        return false;
    };
    for (int i = 0; i < n; ++i) {
        if (!vis[i] && dfs(dfs, i, -1)) return true;
    }
    return false;
}

int main() {
    std::vector<std::vector<int>> dag = {{1}, {2}, {}};
    assert(!has_cycle_directed(3, dag));

    std::vector<std::vector<int>> cyc_g = {{1}, {2}, {0}};
    std::vector<int> cyc;
    assert(has_cycle_directed(3, cyc_g, &cyc));
    assert(cyc.size() == 4 && cyc.front() == cyc.back());

    std::vector<std::vector<int>> tree = {{1, 2}, {0}, {0}};
    assert(!has_cycle_undirected(3, tree));
    tree[1].push_back(2);
    tree[2].push_back(1);
    assert(has_cycle_undirected(3, tree));

    std::cout << "cycle_detection tests passed\n";
    return 0;
}
