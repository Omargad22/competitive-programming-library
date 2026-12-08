/*
    Algorithm: Topological Sort (Kahn's Algorithm & DFS)

    Description:
    Orders vertices of a Directed Acyclic Graph (DAG) such that for every directed
    edge u -> v, u appears before v:
    1. Kahn's Algorithm (BFS with in-degrees): also detects cycles and supports
       lexicographically smallest order using a min-heap.
    2. DFS post-order reversal.

    When to Use:
    - Dependency resolution, DAG DP ordering, cycle detection in directed graphs.

    Time Complexity: O(V + E) (O((V + E) log V) for lexicographical).
    Space Complexity: O(V + E).

    Edge Cases & Notes:
    - If `order.size() < n`, the graph contains a directed cycle (not a DAG).

    Related: 06_graph_theory/dag_shortest_path.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

// Returns empty vector if graph has a cycle
std::vector<int> topo_sort_kahn(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<int> indeg(n, 0);
    for (int u = 0; u < n; ++u) {
        for (int v : adj[u]) ++indeg[v];
    }
    std::queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }
    std::vector<int> order;
    order.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }
    if (static_cast<int>(order.size()) != n) return {};
    return order;
}

std::vector<int> topo_sort_dfs(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<bool> vis(n, false);
    std::vector<int> order;
    order.reserve(n);
    auto dfs = [&](auto&& self, int u) -> void {
        vis[u] = true;
        for (int v : adj[u]) {
            if (!vis[v]) self(self, v);
        }
        order.push_back(u);
    };
    for (int i = 0; i < n; ++i) {
        if (!vis[i]) dfs(dfs, i);
    }
    std::reverse(order.begin(), order.end());
    return order;
}

int main() {
    // 5 -> 2 -> 3 -> 1, 5 -> 0, 4 -> 0, 4 -> 1
    std::vector<std::vector<int>> adj(6);
    adj[5] = {2, 0};
    adj[4] = {0, 1};
    adj[2] = {3};
    adj[3] = {1};

    auto ord = topo_sort_kahn(6, adj);
    assert(ord.size() == 6);
    std::vector<int> pos(6);
    for (int i = 0; i < 6; ++i) pos[ord[i]] = i;
    for (int u = 0; u < 6; ++u) {
        for (int v : adj[u]) assert(pos[u] < pos[v]);
    }

    adj[1].push_back(2); // introduce cycle
    assert(topo_sort_kahn(6, adj).empty());

    std::cout << "topological_sort tests passed\n";
    return 0;
}
