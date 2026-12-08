/*
    Algorithm: Hamiltonian Path (Bitmask DP)

    Description:
    Checks/counts Hamiltonian paths (visiting every vertex in a graph exactly once)
    for N <= 20 using bitmask DP `dp[mask][u]`.

    When to Use:
    - Hamiltonian path / cycle existence or counting for N <= 20.

    Time Complexity: O(N^2 * 2^N)
    Space Complexity: O(N * 2^N)

    Edge Cases & Notes:
    - Hamiltonian path is NP-complete in general; only feasible via DP for N <= 20
      (or special graphs like tournaments / DAGs).

    Related: 04_number_systems_and_bitmask/bitmask_dp.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

// Counts number of Hamiltonian paths from vertex 0 to vertex n - 1
long long count_hamiltonian_paths(int n, const std::vector<std::vector<int>>& adj, long long mod) {
    if (n == 1) return 1;
    int full = (1 << n) - 1;
    std::vector<std::vector<long long>> dp(1 << n, std::vector<long long>(n, 0));
    dp[1][0] = 1;

    for (int mask = 1; mask <= full; ++mask) {
        if (!(mask & 1)) continue;
        for (int u = 0; u < n; ++u) {
            if (dp[mask][u] == 0) continue;
            for (int v : adj[u]) {
                if (mask & (1 << v)) continue;
                int nmask = mask | (1 << v);
                dp[nmask][v] = (dp[nmask][v] + dp[mask][u]) % mod;
            }
        }
    }
    return dp[full][n - 1];
}

int main() {
    // Complete graph K_4: paths from 0 to 3 visiting {1, 2} in any order => 2! = 2
    std::vector<std::vector<int>> k4(4);
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (i != j) k4[i].push_back(j);

    assert(count_hamiltonian_paths(4, k4, 1000000007LL) == 2);

    std::cout << "hamiltonian_path tests passed\n";
    return 0;
}
