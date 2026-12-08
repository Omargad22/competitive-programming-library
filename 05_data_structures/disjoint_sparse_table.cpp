/*
    Algorithm: Disjoint Sparse Table

    Description:
    Precomputes suffix/prefix aggregates around block midpoints at each binary level,
    answering ANY associative range query (not just idempotent — works for +, *,
    matrix product, min, max) on a static array in O(1) time!

    When to Use:
    - Static array with O(1) range queries for non-idempotent associative ops
      (e.g., range product mod M where 0s prevent prefix products, or range matrix product).

    Time Complexity: O(N log N) build, O(1) query.
    Space Complexity: O(N log N).

    Edge Cases & Notes:
    - Pad `n` up to a power of 2 (or at least handle bounds); padding to power of 2
      makes bit-trick `level = 31 - __builtin_clz(l ^ r)` exact and O(1).

    Related: 05_data_structures/sparse_table.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

template <typename T, typename Op>
struct DisjointSparseTable {
    int n, sz, levels;
    Op op;
    std::vector<std::vector<T>> t;

    DisjointSparseTable(const std::vector<T>& a, T identity, Op oper)
        : n(static_cast<int>(a.size())), op(oper) {
        sz = 1;
        levels = 0;
        while (sz < n) { sz <<= 1; ++levels; }
        if (levels == 0) levels = 1;
        t.assign(levels, std::vector<T>(sz, identity));
        std::vector<T> arr = a;
        arr.resize(sz, identity);

        for (int lvl = 0; lvl < levels; ++lvl) {
            int half = 1 << lvl;
            int step = half << 1;
            for (int mid = half; mid < sz; mid += step) {
                t[lvl][mid - 1] = arr[mid - 1];
                for (int i = mid - 2; i >= mid - half; --i) {
                    t[lvl][i] = op(arr[i], t[lvl][i + 1]);
                }
                t[lvl][mid] = arr[mid];
                for (int i = mid + 1; i < mid + half; ++i) {
                    t[lvl][i] = op(t[lvl][i - 1], arr[i]);
                }
            }
        }
        base = std::move(arr);
    }

    std::vector<T> base;

    T query(int l, int r) const {
        assert(0 <= l && l <= r && r < n);
        if (l == r) return base[l];
        int lvl = 31 - __builtin_clz(l ^ r);
        return op(t[lvl][l], t[lvl][r]);
    }
};

int main() {
    const long long MOD = 1000000007LL;
    std::vector<long long> a = {2, 0, 5, 3, 4, 7};
    auto mul = [&](long long x, long long y) { return (x * y) % MOD; };
    DisjointSparseTable<long long, decltype(mul)> dst(a, 1LL, mul);

    assert(dst.query(0, 5) == 0);
    assert(dst.query(2, 5) == (5LL * 3 * 4 * 7) % MOD);
    assert(dst.query(3, 3) == 3);

    std::cout << "disjoint_sparse_table tests passed\n";
    return 0;
}
