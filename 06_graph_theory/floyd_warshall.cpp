/*
    Algorithm: Floyd-Warshall (All-Pairs Shortest Paths)

    Description:
    Computes shortest paths between all pairs of vertices (i, j) in O(V^3) time.
    Also detects negative cycles (if dist[i][i] < 0 for any i).

    When to Use:
    - All-pairs shortest paths with V <= 400-500.
    - Transitive closure (can use `bitset` for O(V^3 / 64)).

    Time Complexity: O(V^3)
    Space Complexity: O(V^2)

    Edge Cases & Notes:
    - Loop order MUST be `k` (intermediate) outermost, then `i`, then `j`!
    - Guard `if (d[i][k] < INF && d[k][j] < INF)` to avoid INF + negative overflow.
    - Initialize `d[i][i] = 0` and take `min(d[u][v], w)` for parallel edges.

    Related: 06_graph_theory/bellman_ford.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

constexpr long long INF = 4e18;

bool floyd_warshall(int n, std::vector<std::vector<long long>>& d) {
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            if (d[i][k] >= INF) continue;
            for (int j = 0; j < n; ++j) {
                if (d[k][j] < INF) {
                    d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
                }
            }
        }
    }
    for (int i = 0; i < n; ++i) {
        if (d[i][i] < 0) return false; // negative cycle exists
    }
    return true;
}

int main() {
    int n = 4;
    std::vector<std::vector<long long>> d(n, std::vector<long long>(n, INF));
    for (int i = 0; i < n; ++i) d[i][i] = 0;
    d[0][1] = 3;
    d[1][2] = 2;
    d[0][2] = 10;
    d[2][3] = -1;

    assert(floyd_warshall(n, d));
    assert(d[0][2] == 5);
    assert(d[0][3] == 4);

    std::cout << "floyd_warshall tests passed\n";
    return 0;
}
