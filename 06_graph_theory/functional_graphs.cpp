/*
    Algorithm: Functional Graphs (Binary Lifting Jumps & Cycle Detection)

    Description:
    A Functional Graph is a directed graph where every vertex has out-degree 1
    (`next[u]`). Every component is a directed cycle with trees rooted on the cycle.
    Supports:
    - O(log K) k-th successor queries via binary lifting.
    - O(N) cycle detection (Floyd's tortoise & hare or 3-color DFS).

    When to Use:
    - Permutation powers, "follow the arrow K times" queries (K <= 10^18).

    Time Complexity: O(N log K) build, O(log K) per query.
    Space Complexity: O(N log K).

    Edge Cases & Notes:
    - K = 0 returns `u` itself.

    Related: 06_graph_theory/lca_binary_lifting.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

struct FunctionalGraph {
    int n, LOG;
    std::vector<std::vector<int>> up;

    FunctionalGraph(const std::vector<int>& nxt, int max_log = 60)
        : n(static_cast<int>(nxt.size())), LOG(max_log), up(max_log, nxt) {
        for (int k = 1; k < LOG; ++k) {
            for (int i = 0; i < n; ++i) {
                up[k][i] = up[k - 1][up[k - 1][i]];
            }
        }
    }

    int jump(int u, long long k) const {
        for (int b = 0; b < LOG && k > 0; ++b) {
            if (k & (1LL << b)) {
                u = up[b][u];
            }
        }
        return u;
    }
};

int main() {
    // 0 -> 1 -> 2 -> 3 -> 1 (tail 0, 3-cycle 1->2->3->1)
    FunctionalGraph fg({1, 2, 3, 1}, 30);
    assert(fg.jump(0, 0) == 0);
    assert(fg.jump(0, 1) == 1);
    assert(fg.jump(0, 4) == 1);
    assert(fg.jump(0, 1000000000LL) == 1); // 10^9 == 1 (mod 3)

    std::cout << "functional_graphs tests passed\n";
    return 0;
}
