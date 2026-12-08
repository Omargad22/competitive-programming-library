/*
    Algorithm: Wavelet Tree

    Description:
    Partitions an array recursively by value range [lo, hi] around mid = (lo + hi) / 2,
    storing prefix counts of elements going left at each node. Supports in O(log MAX_VAL):
    - kth(l, r, k): 1-indexed k-th smallest in subarray [l, r].
    - count_le(l, r, x): count of elements <= x in [l, r].
    - count_eq(l, r, x): frequency of x in [l, r].

    When to Use:
    - Static range k-th smallest, range frequency, range count in [a, b].

    Time Complexity: O(N log SIGMA) build, O(log SIGMA) per query.
    Space Complexity: O(N log SIGMA).

    Edge Cases & Notes:
    - Coordinates/values can be compressed to [0, U - 1] first to minimize SIGMA.
    - Query indices [l, r] are 0-based inclusive.

    Related: 05_data_structures/persistent_segment_tree.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct WaveletTree {
    int lo, hi;
    WaveletTree *l = nullptr, *r = nullptr;
    std::vector<int> b; // b[i] = count of elements in prefix [0..i-1] going to left child

    WaveletTree(std::vector<int>::iterator from, std::vector<int>::iterator to, int x, int y)
        : lo(x), hi(y) {
        if (from >= to || lo == hi) return;
        int mid = lo + (hi - lo) / 2;
        auto f = [mid](int v) { return v <= mid; };
        b.reserve(static_cast<size_t>(to - from) + 1);
        b.push_back(0);
        for (auto it = from; it != to; ++it) {
            b.push_back(b.back() + f(*it));
        }
        auto pivot = std::stable_partition(from, to, f);
        l = new WaveletTree(from, pivot, lo, mid);
        r = new WaveletTree(pivot, to, mid + 1, hi);
    }

    ~WaveletTree() {
        delete l;
        delete r;
    }

    // 1-indexed k-th smallest in [ql, qr] (0-based inclusive)
    int kth(int ql, int qr, int k) const {
        if (ql > qr) return 0;
        if (lo == hi) return lo;
        int in_left = b[qr + 1] - b[ql];
        int lb = b[ql], rb = b[qr + 1];
        if (k <= in_left) return l->kth(lb, rb - 1, k);
        return r->kth(ql - lb, qr - rb, k - in_left);
    }

    // Count elements <= x in [ql, qr]
    int count_le(int ql, int qr, int x) const {
        if (ql > qr || x < lo) return 0;
        if (hi <= x) return qr - ql + 1;
        int lb = b[ql], rb = b[qr + 1];
        return l->count_le(lb, rb - 1, x) + r->count_le(ql - lb, qr - rb, x);
    }

    // Frequency of x in [ql, qr]
    int count_eq(int ql, int qr, int x) const {
        if (ql > qr || x < lo || x > hi) return 0;
        if (lo == hi) return qr - ql + 1;
        int mid = lo + (hi - lo) / 2;
        int lb = b[ql], rb = b[qr + 1];
        if (x <= mid) return l->count_eq(lb, rb - 1, x);
        return r->count_eq(ql - lb, qr - rb, x);
    }
};

int main() {
    std::vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
    std::vector<int> copy_a = a;
    WaveletTree wt(copy_a.begin(), copy_a.end(), 1, 9);

    // [1..5] = {1, 4, 1, 5, 9} -> sorted {1, 1, 4, 5, 9}
    assert(wt.kth(1, 5, 1) == 1);
    assert(wt.kth(1, 5, 2) == 1);
    assert(wt.kth(1, 5, 3) == 4);
    assert(wt.count_le(1, 5, 4) == 3);
    assert(wt.count_eq(1, 5, 1) == 2);

    std::cout << "wavelet_tree tests passed\n";
    return 0;
}
