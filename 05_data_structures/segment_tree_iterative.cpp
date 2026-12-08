/*
    Algorithm: Iterative Segment Tree (Bottom-Up)

    Description:
    Non-recursive bottom-up Segment Tree using 2*N memory with a tiny constant factor.
    Supports non-commutative monoids via separate left (`res_l`) and right (`res_r`)
    accumulators.

    When to Use:
    - Tight time/memory limits (N up to 10^6) with point updates and range queries.

    Time Complexity: O(N) build, O(log N) update/query.
    Space Complexity: O(2N).

    Edge Cases & Notes:
    - Query interval is half-open `[l, r)` (0-based).
    - Keep `res_l = merge(res_l, tree[l++])` and `res_r = merge(tree[--r], res_r)`
      to preserve order for non-commutative operations (e.g., matrix multiplication, hashes).

    Related: 05_data_structures/segment_tree.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

template <typename T, typename Merge>
struct IterSegTree {
    int n;
    T id;
    Merge merge;
    std::vector<T> t;

    IterSegTree(const std::vector<T>& a, T identity, Merge m)
        : n(static_cast<int>(a.size())), id(identity), merge(m), t(2 * std::max(1, n), identity) {
        for (int i = 0; i < n; ++i) t[n + i] = a[i];
        for (int i = n - 1; i > 0; --i) t[i] = merge(t[i << 1], t[i << 1 | 1]);
    }

    void update(int p, T val) {
        for (t[p += n] = val; p > 1; p >>= 1) {
            if (p & 1) t[p >> 1] = merge(t[p ^ 1], t[p]);
            else t[p >> 1] = merge(t[p], t[p ^ 1]);
        }
    }

    // Half-open [l, r)
    T query(int l, int r) const {
        T res_l = id, res_r = id;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res_l = merge(res_l, t[l++]);
            if (r & 1) res_r = merge(t[--r], res_r);
        }
        return merge(res_l, res_r);
    }
};

int main() {
    std::vector<long long> a = {3, 1, 4, 1, 5, 9};
    auto add = [](long long x, long long y) { return x + y; };
    IterSegTree<long long, decltype(add)> st(a, 0LL, add);

    assert(st.query(1, 5) == 11); // 1 + 4 + 1 + 5
    st.update(2, 10);
    assert(st.query(0, 6) == 29);

    std::cout << "segment_tree_iterative tests passed\n";
    return 0;
}
