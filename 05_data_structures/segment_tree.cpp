/*
    Algorithm: Segment Tree (Generic Recursive Monoid)

    Description:
    Point-update, range-query Segment Tree parameterized by a monoid (Node, merge, identity).
    Supports 0-based half-open intervals [l, r) or inclusive [l, r] (here 0-based [l, r]).

    When to Use:
    - Any associative range query (sum, min, max, gcd, max subarray sum) with point updates.

    Time Complexity: O(N) build, O(log N) update/query.
    Space Complexity: O(4N).

    Edge Cases & Notes:
    - `query(l, r)` returns `id` when `l > r`.
    - Easily extensible to Segment Tree descent (`find_first` in O(log N)).

    Related: 05_data_structures/segment_tree_lazy.cpp, 05_data_structures/segment_tree_iterative.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

template <typename T, typename Merge>
struct SegmentTree {
    int n;
    T id;
    Merge merge;
    std::vector<T> tree;

    SegmentTree(const std::vector<T>& a, T identity, Merge m)
        : n(static_cast<int>(a.size())), id(identity), merge(m), tree(4 * std::max(1, n), identity) {
        if (n > 0) build(1, 0, n - 1, a);
    }

    void build(int node, int tl, int tr, const std::vector<T>& a) {
        if (tl == tr) {
            tree[node] = a[tl];
            return;
        }
        int tm = (tl + tr) / 2;
        build(node * 2, tl, tm, a);
        build(node * 2 + 1, tm + 1, tr, a);
        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    void update(int pos, T val) { update(1, 0, n - 1, pos, val); }

    void update(int node, int tl, int tr, int pos, T val) {
        if (tl == tr) {
            tree[node] = val;
            return;
        }
        int tm = (tl + tr) / 2;
        if (pos <= tm) update(node * 2, tl, tm, pos, val);
        else update(node * 2 + 1, tm + 1, tr, pos, val);
        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    T query(int l, int r) const {
        if (l > r || n == 0) return id;
        return query(1, 0, n - 1, l, r);
    }

    T query(int node, int tl, int tr, int l, int r) const {
        if (l <= tl && tr <= r) return tree[node];
        int tm = (tl + tr) / 2;
        T res = id;
        if (l <= tm) res = merge(res, query(node * 2, tl, tm, l, r));
        if (r > tm) res = merge(res, query(node * 2 + 1, tm + 1, tr, l, r));
        return res;
    }
};

int main() {
    std::vector<long long> a = {5, 2, 8, 1, 9, 3};
    auto min_merge = [](long long x, long long y) { return std::min(x, y); };
    SegmentTree<long long, decltype(min_merge)> st(
        a, std::numeric_limits<long long>::max(), min_merge);

    assert(st.query(0, 5) == 1);
    assert(st.query(0, 2) == 2);
    st.update(3, 10);
    assert(st.query(0, 5) == 2);

    std::cout << "segment_tree tests passed\n";
    return 0;
}
