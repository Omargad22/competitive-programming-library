/*
    Algorithm: Euler Tour (Subtree Flattening) & Tree Diameter

    Description:
    1. Euler Tour: Maps each vertex u to an entry/exit interval [tin[u], tout[u]]
       so every subtree becomes a contiguous array range (for BIT/SegTree).
    2. Tree Diameter: Finds the longest path in a tree (and its endpoints) using
       two BFS/DFS passes in O(N).

    When to Use:
    - Subtree sum/update queries (Euler Tour + Fenwick/SegTree).
    - Tree center, radius, and diameter queries.

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Two-BFS tree diameter ONLY works for non-negative edge weights! For negative
      edge weights, use Tree DP.

    Related: 06_graph_theory/lca_binary_lifting.cpp, 07_dynamic_programming/tree_and_rerooting_dp.cpp
*/

#include <cassert>
#include <iostream>
#include <queue>
#include <tuple>
#include <vector>

struct EulerTour {
    int n, timer = 0;
    std::vector<int> tin, tout, order;

    EulerTour(int n_, const std::vector<std::vector<int>>& adj, int root = 0)
        : n(n_), tin(n_, 0), tout(n_, 0) {
        order.reserve(n_);
        dfs(root, -1, adj);
    }

    void dfs(int u, int p, const std::vector<std::vector<int>>& adj) {
        tin[u] = timer++;
        order.push_back(u);
        for (int v : adj[u]) {
            if (v != p) dfs(v, u, adj);
        }
        tout[u] = timer - 1; // inclusive subtree range [tin[u], tout[u]]
    }

    bool is_ancestor(int u, int v) const {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }
};

// Returns {diameter_length, u, v}
std::tuple<int, int, int> tree_diameter(int n, const std::vector<std::vector<int>>& adj) {
    auto bfs_farthest = [&](int src) -> std::pair<int, int> {
        std::vector<int> d(n, -1);
        std::queue<int> q;
        d[src] = 0;
        q.push(src);
        int far = src;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (d[u] > d[far]) far = u;
            for (int v : adj[u]) {
                if (d[v] == -1) {
                    d[v] = d[u] + 1;
                    q.push(v);
                }
            }
        }
        return {far, d[far]};
    };
    auto [u, _] = bfs_farthest(0);
    auto [v, diam] = bfs_farthest(u);
    return {diam, u, v};
}

int main() {
    std::vector<std::vector<int>> adj(5);
    auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    add(0, 1); add(0, 2); add(1, 3); add(1, 4);

    EulerTour et(5, adj, 0);
    assert(et.is_ancestor(1, 3) && et.is_ancestor(1, 4) && !et.is_ancestor(1, 2));
    assert(et.tout[1] - et.tin[1] + 1 == 3);

    auto [diam, u, v] = tree_diameter(5, adj);
    assert(diam == 3);
    (void)u; (void)v;

    std::cout << "euler_tour_and_tree_diameter tests passed\n";
    return 0;
}
