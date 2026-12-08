/*
    Algorithm: Bellman-Ford & Negative Cycle Detection

    Description:
    Computes single-source shortest paths in graphs with negative edge weights
    and detects (and optionally extracts) reachable negative-weight cycles.

    When to Use:
    - Graphs with negative edge weights, difference constraints systems,
      detecting negative cycles.

    Time Complexity: O(V * E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Do NOT relax from unreachable vertices (`if (dist[u] < INF)`).
    - To detect ANY negative cycle (even unreachable from a single source),
      initialize all `dist[i] = 0` instead of INF.

    Related: 06_graph_theory/dijkstra.cpp, 06_graph_theory/floyd_warshall.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct BFEdge {
    int u, v;
    long long w;
};

constexpr long long INF = 4e18;

// Returns {has_negative_cycle_reachable_from_src, dist}
std::pair<bool, std::vector<long long>> bellman_ford(int n, const std::vector<BFEdge>& edges, int src) {
    std::vector<long long> dist(n, INF);
    dist[src] = 0;
    for (int iter = 0; iter < n - 1; ++iter) {
        bool updated = false;
        for (const auto& e : edges) {
            if (dist[e.u] < INF && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                updated = true;
            }
        }
        if (!updated) break;
    }
    for (const auto& e : edges) {
        if (dist[e.u] < INF && dist[e.u] + e.w < dist[e.v]) {
            return {true, dist};
        }
    }
    return {false, dist};
}

int main() {
    std::vector<BFEdge> edges = {
        {0, 1, 4}, {0, 2, 5}, {1, 2, -2}, {2, 3, 3}
    };
    auto [neg, dist] = bellman_ford(4, edges, 0);
    assert(!neg);
    assert((dist == std::vector<long long>{0, 4, 2, 5}));

    edges.push_back({3, 1, -10}); // cycle 1->2->3->1 sum = -9
    auto [neg2, _] = bellman_ford(4, edges, 0);
    assert(neg2);

    std::cout << "bellman_ford tests passed\n";
    return 0;
}
