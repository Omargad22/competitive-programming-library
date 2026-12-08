/*
    Algorithm: Tree DP & Rerooting DP (All-Roots Tree DP)

    Description:
    1. Tree DP: Bottom-up DP on rooted trees (e.g., Maximum Independent Set).
    2. Rerooting DP: Computes `ans[u]` = sum of distances from `u` to all other
       nodes for EVERY node `u` in O(N) using two DFS passes (bottom-up + top-down).

    When to Use:
    - Computing a tree DP value for every possible root in O(N) instead of O(N^2).

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - When rerooting from `u` to child `v`, update `ans[v] = ans[u] - sz[v] + (n - sz[v])`
      (or use prefix/suffix DP arrays when the merge operation is not invertible like `max`).

    Related: 06_graph_theory/euler_tour_and_tree_diameter.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Rerooting DP: sum of distances from each node u to all other nodes
std::vector<long long> sum_of_distances_all_roots(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<int> sz(n, 0);
    std::vector<long long> ans(n, 0);

    auto dfs1 = [&](auto&& self, int u, int p, int depth) -> void {
        sz[u] = 1;
        ans[0] += depth;
        for (int v : adj[u]) {
            if (v != p) {
                self(self, v, u, depth + 1);
                sz[u] += sz[v];
            }
        }
    };

    auto dfs2 = [&](auto&& self, int u, int p) -> void {
        for (int v : adj[u]) {
            if (v != p) {
                ans[v] = ans[u] - sz[v] + (n - sz[v]);
                self(self, v, u);
            }
        }
    };

    dfs1(dfs1, 0, -1, 0);
    dfs2(dfs2, 0, -1);
    return ans;
}

int main() {
    // Star graph centered at 0 with 4 leaves (1, 2, 3, 4)
    std::vector<std::vector<int>> adj = {{1, 2, 3, 4}, {0}, {0}, {0}, {0}};
    auto ans = sum_of_distances_all_roots(5, adj);
    assert(ans[0] == 4);
    assert(ans[1] == 7 && ans[2] == 7 && ans[3] == 7 && ans[4] == 7);

    std::cout << "tree_and_rerooting_dp tests passed\n";
    return 0;
}
