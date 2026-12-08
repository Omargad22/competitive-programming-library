/*
    Algorithm: Minimum Spanning Tree (Kruskal's & Prim's)

    Description:
    1. Kruskal's Algorithm: Sorts edges by weight and greedily adds edges that
       connect different DSU components.
    2. Prim's Algorithm: Grows MST from vertex 0 using a min-heap.

    When to Use:
    - Kruskal: Sparse graphs, or when edges are already given as an edge list.
    - Prim: Dense graphs (O(V^2) without heap) or adjacency-list graphs.

    Time Complexity:
    - Kruskal: O(E log E)
    - Prim (binary heap): O((V + E) log V)

    Space Complexity: O(V + E).

    Edge Cases & Notes:
    - If graph is disconnected, MST does not exist (Kruskal adds < V - 1 edges);
      both return `INF` / `-1` or handle Minimum Spanning Forest.
    - Use `long long` for total MST weight.

    Related: 05_data_structures/dsu.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

struct Edge {
    int u, v;
    long long w;
    bool operator<(const Edge& o) const { return w < o.w; }
};

struct DSU {
    std::vector<int> p;
    explicit DSU(int n) : p(n, -1) {}
    int find(int x) { return p[x] < 0 ? x : (p[x] = find(p[x])); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) std::swap(a, b);
        p[a] += p[b]; p[b] = a;
        return true;
    }
};

// Returns MST weight, or -1 if graph is disconnected
long long kruskal_mst(int n, std::vector<Edge> edges) {
    std::sort(edges.begin(), edges.end());
    DSU dsu(n);
    long long total = 0;
    int taken = 0;
    for (const auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            total += e.w;
            ++taken;
        }
    }
    return taken == n - 1 ? total : -1;
}

long long prim_mst(int n, const std::vector<std::vector<std::pair<int, long long>>>& adj) {
    if (n == 0) return 0;
    std::vector<bool> vis(n, false);
    using P = std::pair<long long, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    pq.emplace(0, 0);
    long long total = 0;
    int taken = 0;
    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();
        if (vis[u]) continue;
        vis[u] = true;
        total += w;
        ++taken;
        for (auto [v, ew] : adj[u]) {
            if (!vis[v]) pq.emplace(ew, v);
        }
    }
    return taken == n ? total : -1;
}

int main() {
    std::vector<Edge> edges = {
        {0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}
    };
    std::vector<std::vector<std::pair<int, long long>>> adj(4);
    for (const auto& e : edges) {
        adj[e.u].emplace_back(e.v, e.w);
        adj[e.v].emplace_back(e.u, e.w);
    }
    // MST: (0,2)=1, (1,2)=2, (1,3)=5 => 8
    assert(kruskal_mst(4, edges) == 8);
    assert(prim_mst(4, adj) == 8);

    std::cout << "mst_kruskal_prim tests passed\n";
    return 0;
}
