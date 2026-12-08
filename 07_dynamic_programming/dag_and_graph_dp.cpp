/*
    Algorithm: DAG DP & DP on Graphs

    Description:
    Computes longest path and number of paths from `src` to `dst` in a DAG
    using topological ordering (or memoized DFS).

    When to Use:
    - Any DP whose state transitions form a DAG (longest path in DAG, game states).

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Memoized DFS is often even simpler than Kahn's algorithm if the graph is
      guaranteed acyclic.

    Related: 06_graph_theory/dag_shortest_path.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

int longest_path_dag(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<int> dp(n, -1);
    auto dfs = [&](auto&& self, int u) -> int {
        if (dp[u] != -1) return dp[u];
        int best = 0;
        for (int v : adj[u]) {
            best = std::max(best, 1 + self(self, v));
        }
        return dp[u] = best;
    };
    int ans = 0;
    for (int i = 0; i < n; ++i) ans = std::max(ans, dfs(dfs, i));
    return ans;
}

int main() {
    std::vector<std::vector<int>> adj = {{1, 2}, {2, 3}, {3}, {}};
    assert(longest_path_dag(4, adj) == 3); // 0 -> 1 -> 2 -> 3

    std::cout << "dag_and_graph_dp tests passed\n";
    return 0;
}
