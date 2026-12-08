/*
    Algorithm: Dijkstra's Shortest Path

    Description:
    Finds single-source shortest paths from `src` to all vertices in a graph
    with non-negative edge weights using a binary min-heap.

    When to Use:
    - Shortest paths in directed or undirected graphs with edge weights >= 0.

    Time Complexity: O((V + E) log V)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Does NOT work with negative edge weights.
    - Always check `if (d > dist[u]) continue;` to skip stale heap entries!
    - Use `long long` for distances (INF = 4e18).

    Related: 06_graph_theory/bellman_ford.cpp, 06_graph_theory/zero_one_bfs_and_multisource_bfs.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

constexpr long long INF = 4e18;

std::vector<long long> dijkstra(int n,
                                const std::vector<std::vector<std::pair<int, long long>>>& adj,
                                int src,
                                std::vector<int>* parent_out = nullptr) {
    std::vector<long long> dist(n, INF);
    std::vector<int> parent(n, -1);
    using P = std::pair<long long, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

    dist[src] = 0;
    pq.emplace(0, src);

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.emplace(dist[v], v);
            }
        }
    }
    if (parent_out) *parent_out = std::move(parent);
    return dist;
}

int main() {
    std::vector<std::vector<std::pair<int, long long>>> adj(4);
    adj[0].emplace_back(1, 4);
    adj[0].emplace_back(2, 1);
    adj[2].emplace_back(1, 2);
    adj[1].emplace_back(3, 1);
    adj[2].emplace_back(3, 5);

    auto dist = dijkstra(4, adj, 0);
    assert((dist == std::vector<long long>{0, 3, 1, 4}));

    std::cout << "dijkstra tests passed\n";
    return 0;
}
