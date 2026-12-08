/*
    Algorithm: Sparse Table (RMQ)

    Description:
    Precomputes answers for all power-of-2 intervals [i, i + 2^k - 1] in O(N log N)
    to answer idempotent range queries (min, max, gcd, bitwise AND/OR) in O(1).

    When to Use:
    - Static array with many O(1) RMQ queries (e.g., Euler Tour LCA!).

    Time Complexity: O(N log N) build, O(1) query.
    Space Complexity: O(N log N).

    Edge Cases & Notes:
    - Only works for IDEMPOTENT operations: op(x, x) == x (min, max, gcd, &, |).
      Does NOT work for sum/xor (use prefix sums or Disjoint Sparse Table).
    - Requires l <= r.

    Related: 05_data_structures/disjoint_sparse_table.cpp, 06_graph_theory/lca_binary_lifting.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

template <typename T, typename Op>
struct SparseTable {
    int n;
    Op op;
    std::vector<int> lg;
    std::vector<std::vector<T>> st;

    SparseTable(const std::vector<T>& a, Op oper) : n(static_cast<int>(a.size())), op(oper) {
        if (n == 0) return;
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) lg[i] = lg[i >> 1] + 1;
        int K = lg[n] + 1;
        st.assign(K, std::vector<T>(n));
        st[0] = a;
        for (int k = 1; k < K; ++k) {
            for (int i = 0; i + (1 << k) <= n; ++i) {
                st[k][i] = op(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    T query(int l, int r) const {
        assert(0 <= l && l <= r && r < n);
        int k = lg[r - l + 1];
        return op(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

int main() {
    std::vector<int> a = {5, 2, 4, 7, 1, 3, 6};
    auto mn = [](int x, int y) { return std::min(x, y); };
    SparseTable<int, decltype(mn)> st(a, mn);

    assert(st.query(0, 6) == 1);
    assert(st.query(0, 3) == 2);
    assert(st.query(2, 2) == 4);
    assert(st.query(5, 6) == 3);

    std::cout << "sparse_table tests passed\n";
    return 0;
}
