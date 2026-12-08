/*
    Algorithm: Segment Tree with Lazy Propagation

    Description:
    Supports range addition (or range assignment) and range sum/min/max queries
    in O(log N) per operation by deferring updates via lazy tags.

    When to Use:
    - Range updates + range queries (e.g., range add + range sum, range add + range max).

    Time Complexity: O(N) build, O(log N) range_add / range_query.
    Space Complexity: O(4N).

    Edge Cases & Notes:
    - Always call `push(node, tl, tr)` before descending into children!
    - Keep `lazy` identity (0 for add) distinct from active tags (or use a `has_lazy` flag for assign).

    Related: 05_data_structures/segment_tree.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct LazySegTree {
    int n;
    std::vector<long long> tree, lazy;

    explicit LazySegTree(const std::vector<long long>& a)
        : n(static_cast<int>(a.size())),
          tree(4 * std::max(1, n), 0),
          lazy(4 * std::max(1, n), 0) {
        if (n > 0) build(1, 0, n - 1, a);
    }

    void build(int node, int tl, int tr, const std::vector<long long>& a) {
        if (tl == tr) {
            tree[node] = a[tl];
            return;
        }
        int tm = (tl + tr) / 2;
        build(node * 2, tl, tm, a);
        build(node * 2 + 1, tm + 1, tr, a);
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    void apply(int node, int tl, int tr, long long val) {
        tree[node] += val * (tr - tl + 1);
        lazy[node] += val;
    }

    void push(int node, int tl, int tr) {
        if (lazy[node] != 0) {
            int tm = (tl + tr) / 2;
            apply(node * 2, tl, tm, lazy[node]);
            apply(node * 2 + 1, tm + 1, tr, lazy[node]);
            lazy[node] = 0;
        }
    }

    void range_add(int l, int r, long long val) {
        if (l > r || n == 0) return;
        range_add(1, 0, n - 1, l, r, val);
    }

    void range_add(int node, int tl, int tr, int l, int r, long long val) {
        if (l <= tl && tr <= r) {
            apply(node, tl, tr, val);
            return;
        }
        push(node, tl, tr);
        int tm = (tl + tr) / 2;
        if (l <= tm) range_add(node * 2, tl, tm, l, r, val);
        if (r > tm) range_add(node * 2 + 1, tm + 1, tr, l, r, val);
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    long long query(int l, int r) {
        if (l > r || n == 0) return 0;
        return query(1, 0, n - 1, l, r);
    }

    long long query(int node, int tl, int tr, int l, int r) {
        if (l <= tl && tr <= r) return tree[node];
        push(node, tl, tr);
        int tm = (tl + tr) / 2;
        long long res = 0;
        if (l <= tm) res += query(node * 2, tl, tm, l, r);
        if (r > tm) res += query(node * 2 + 1, tm + 1, tr, l, r);
        return res;
    }
};

int main() {
    std::vector<long long> a = {1, 2, 3, 4, 5};
    LazySegTree st(a);
    assert(st.query(0, 4) == 15);
    st.range_add(1, 3, 10); // [1, 12, 13, 14, 5]
    assert(st.query(0, 4) == 45);
    assert(st.query(2, 4) == 32);

    std::cout << "segment_tree_lazy tests passed\n";
    return 0;
}
