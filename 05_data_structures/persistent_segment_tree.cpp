/*
    Algorithm: Persistent Segment Tree (k-th Smallest on Subarray)

    Description:
    Creates a new version of the Segment Tree on each point update in O(log N)
    time and space by path-copying, keeping all historical versions accessible.
    Demonstrated on classic static range k-th smallest element queries.

    When to Use:
    - Range k-th smallest / count <= x on [L, R] without offline Mo's.
    - Querying historical versions of an array or tree paths (HLD / Euler tour).

    Time Complexity: O((N + Q) log N)
    Space Complexity: O((N + Q) log N)

    Edge Cases & Notes:
    - Pre-reserve `nodes` vector (`(N + Q) * 20`) to avoid reallocations.
    - Coordinate compress values before building if values > N.

    Related: 05_data_structures/wavelet_tree.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct PersistentSegTree {
    struct Node {
        int l = 0, r = 0, cnt = 0;
    };

    int n;
    std::vector<Node> nodes;

    explicit PersistentSegTree(int n_, int expected_updates = 0) : n(n_) {
        nodes.reserve(static_cast<size_t>(expected_updates + 2) * 22 + 4);
        nodes.push_back({0, 0, 0}); // null node 0
    }

    int update(int prev_root, int tl, int tr, int pos, int delta) {
        int cur = static_cast<int>(nodes.size());
        nodes.push_back(nodes[prev_root]);
        nodes[cur].cnt += delta;
        if (tl == tr) return cur;
        int tm = (tl + tr) / 2;
        if (pos <= tm) {
            int nl = update(nodes[prev_root].l, tl, tm, pos, delta);
            nodes[cur].l = nl;
        } else {
            int nr = update(nodes[prev_root].r, tm + 1, tr, pos, delta);
            nodes[cur].r = nr;
        }
        return cur;
    }

    int update(int prev_root, int pos, int delta) {
        return update(prev_root, 0, n - 1, pos, delta);
    }

    // 1-indexed k-th smallest in version_r - version_l
    int kth(int root_l, int root_r, int tl, int tr, int k) const {
        if (tl == tr) return tl;
        int left_cnt = nodes[nodes[root_r].l].cnt - nodes[nodes[root_l].l].cnt;
        int tm = (tl + tr) / 2;
        if (k <= left_cnt) return kth(nodes[root_l].l, nodes[root_r].l, tl, tm, k);
        return kth(nodes[root_l].r, nodes[root_r].r, tm + 1, tr, k - left_cnt);
    }

    int kth(int root_l, int root_r, int k) const {
        return kth(root_l, root_r, 0, n - 1, k);
    }
};

int main() {
    std::vector<int> a = {5, 1, 9, 3, 7, 1};
    std::vector<int> vals = a;
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());

    int m = static_cast<int>(vals.size());
    PersistentSegTree pst(m, static_cast<int>(a.size()));
    std::vector<int> roots(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) {
        int id = static_cast<int>(std::lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());
        roots[i + 1] = pst.update(roots[i], id, 1);
    }

    // Subarray [1..4] = {1, 9, 3, 7} -> sorted {1, 3, 7, 9}
    assert(vals[pst.kth(roots[1], roots[5], 1)] == 1);
    assert(vals[pst.kth(roots[1], roots[5], 2)] == 3);
    assert(vals[pst.kth(roots[1], roots[5], 3)] == 7);
    assert(vals[pst.kth(roots[1], roots[5], 4)] == 9);

    std::cout << "persistent_segment_tree tests passed\n";
    return 0;
}
