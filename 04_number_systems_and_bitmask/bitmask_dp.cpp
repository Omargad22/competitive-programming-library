/*
    Algorithm: Bitmask DP (Traveling Salesperson Problem / Minimum Hamiltonian Cycle)

    Description:
    Finds the minimum cost Hamiltonian cycle visiting all N vertices starting and
    ending at vertex 0 using state `dp[mask][u]`.

    When to Use:
    - Graph/permutation problems with N <= 20 where order of remaining elements
      doesn't matter beyond the set of visited elements and the last element.

    Time Complexity: O(N^2 * 2^N)
    Space Complexity: O(N * 2^N)

    Edge Cases & Notes:
    - Initialize `dp` with INF (e.g., 1e18), careful not to overflow INF + w.
    - For N = 1, answer is 0 (or self-loop if required).

    Related: 06_graph_theory/hamiltonian_path.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

long long tsp_min_cycle(const std::vector<std::vector<long long>>& dist) {
    int n = static_cast<int>(dist.size());
    if (n <= 1) return 0;
    const long long INF = 4e18;
    int full = (1 << n) - 1;
    std::vector<std::vector<long long>> dp(1 << n, std::vector<long long>(n, INF));
    dp[1][0] = 0;

    for (int mask = 1; mask <= full; ++mask) {
        if (!(mask & 1)) continue; // always start at 0
        for (int u = 0; u < n; ++u) {
            if (dp[mask][u] >= INF) continue;
            for (int v = 0; v < n; ++v) {
                if (mask & (1 << v)) continue;
                int nmask = mask | (1 << v);
                dp[nmask][v] = std::min(dp[nmask][v], dp[mask][u] + dist[u][v]);
            }
        }
    }

    long long ans = INF;
    for (int u = 1; u < n; ++u) {
        ans = std::min(ans, dp[full][u] + dist[u][0]);
    }
    return ans;
}

int main() {
    std::vector<std::vector<long long>> dist = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };
    // Optimal tour: 0 -> 1 -> 3 -> 2 -> 0 = 10 + 25 + 30 + 15 = 80
    assert(tsp_min_cycle(dist) == 80);

    std::cout << "bitmask_dp tests passed\n";
    return 0;
}
