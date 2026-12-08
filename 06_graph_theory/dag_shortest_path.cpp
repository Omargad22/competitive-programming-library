/*
    Algorithm: DAG Shortest & Longest Path

    Description:
    Computes single-source shortest (or longest) paths in a Directed Acyclic Graph
    (even with negative edge weights) in O(V + E) time by relaxing edges in
    topological order.

    When to Use:
    - Shortest/longest path or number of paths in any DAG.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Works with negative weights because there are no cycles!
    - Skip unreachable vertices (`dist[u] == INF`).

    Related: 06_graph_theory/topological_sort.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

constexpr long long INF = 4e18;

std::vector<long long> dag_shortest_path(
    int n, const std::vector<std::vector<std::pair<int, long long>>>& adj, int src) {
    std::vector<int> indeg(n, 0);
    for (int u = 0; u < n; ++u)
        for (auto [v, _] : adj[u]) ++indeg[v];

    std::queue<int> q;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0) q.push(i);

    std::vector<int> topo;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo.push_back(u);
        for (auto [v, _] : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }

    std::vector<long long> dist(n, INF);
    dist[src] = 0;
    for (int u : topo) {
        if (dist[u] >= INF) continue;
        for (auto [v, w] : adj[u]) {
            dist[v] = std::min(dist[v], dist[u] + w);
        }
    }
    return dist;
}

int main() {
    std::vector<std::vector<std::pair<int, long long>>> adj(4);
    adj[0].emplace_back(1, 5);
    adj[0].emplace_back(2, 2);
    adj[1].emplace_back(3, -4);
    adj[2].emplace_back(1, 1);
    adj[2].emplace_back(3, 6);

    auto dist = dag_shortest_path(4, adj, 0);
    // 0 -> 2 -> 1 -> 3 = 2 + 1 - 4 = -1
    assert((dist == std::vector<long long>{0, 3, 2, -1}));

    std::cout << "dag_shortest_path tests passed\n";
    return 0;
}
