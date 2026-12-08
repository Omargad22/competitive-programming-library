/*
    Algorithm: Merge Sort Tree

    Description:
    A Segment Tree where each node stores a sorted vector of all elements in its
    range. Answers "how many elements in [l, r] are <= k" in O(log^2 N) time.

    When to Use:
    - Static range count <= k / in [a, b] queries (very short and easy to code!).

    Time Complexity: O(N log N) build, O(log^2 N) per query.
    Space Complexity: O(N log N).

    Edge Cases & Notes:
    - Static only (for point updates, replace sorted vector with PBDS ordered_set).
    - Can also binary search on answer `k` in O(log^3 N) or use Persistent SegTree /
      Wavelet Tree for O(log N) k-th smallest.

    Related: 05_data_structures/persistent_segment_tree.cpp, 05_data_structures/wavelet_tree.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct MergeSortTree {
    int n;
    std::vector<std::vector<int>> tree;

    explicit MergeSortTree(const std::vector<int>& a)
        : n(static_cast<int>(a.size())), tree(4 * std::max(1, n)) {
        if (n > 0) build(1, 0, n - 1, a);
    }

    void build(int node, int tl, int tr, const std::vector<int>& a) {
        if (tl == tr) {
            tree[node] = {a[tl]};
            return;
        }
        int tm = (tl + tr) / 2;
        build(node * 2, tl, tm, a);
        build(node * 2 + 1, tm + 1, tr, a);
        tree[node].resize(tree[node * 2].size() + tree[node * 2 + 1].size());
        std::merge(tree[node * 2].begin(), tree[node * 2].end(),
                   tree[node * 2 + 1].begin(), tree[node * 2 + 1].end(),
                   tree[node].begin());
    }

    int count_le(int l, int r, int k) const {
        if (l > r || n == 0) return 0;
        return count_le(1, 0, n - 1, l, r, k);
    }

    int count_le(int node, int tl, int tr, int l, int r, int k) const {
        if (l <= tl && tr <= r) {
            return static_cast<int>(
                std::upper_bound(tree[node].begin(), tree[node].end(), k) - tree[node].begin());
        }
        int tm = (tl + tr) / 2;
        int res = 0;
        if (l <= tm) res += count_le(node * 2, tl, tm, l, r, k);
        if (r > tm) res += count_le(node * 2 + 1, tm + 1, tr, l, r, k);
        return res;
    }
};

int main() {
    std::vector<int> a = {4, 1, 7, 3, 9, 2, 6};
    MergeSortTree mst(a);
    assert(mst.count_le(1, 5, 4) == 3); // {1, 3, 2} <= 4
    assert(mst.count_le(0, 6, 0) == 0);
    assert(mst.count_le(0, 6, 10) == 7);

    std::cout << "merge_sort_tree tests passed\n";
    return 0;
}
