/*
    Algorithm: Convex Hull Trick (LineContainer for Arbitrary Slopes & Queries)

    Description:
    Maintains an upper envelope of lines `y = k*x + m` supporting arbitrary-order
    line insertions and arbitrary-order `max(k*x + m)` queries in O(log N) per op.
    (Negate k, m, and result for minimum queries.)

    When to Use:
    - DP transitions of the form `dp[i] = min/max_j (m_j * x_i + c_j) + const_i`.

    Time Complexity: O(log N) amortized per add/query.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Uses `std::multiset<Line, std::less<>>` (C++14 heterogeneous lookup).
    - Integer floor division `div(a, b)` handles negative numbers accurately without
      floating-point precision loss!

    Related: 05_data_structures/li_chao_tree.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <set>

struct Line {
    mutable long long k, m, p;
    bool operator<(const Line& o) const { return k < o.k; }
    bool operator<(long long x) const { return p < x; }
};

struct LineContainer : std::multiset<Line, std::less<>> {
    static constexpr long long INF = std::numeric_limits<long long>::max();

    static long long div_floor(long long a, long long b) {
        return a / b - ((a ^ b) < 0 && a % b);
    }

    bool isect(iterator x, iterator y) {
        if (y == end()) { x->p = INF; return false; }
        if (x->k == y->k) x->p = (x->m > y->m) ? INF : -INF;
        else x->p = div_floor(y->m - x->m, x->k - y->k);
        return x->p >= y->p;
    }

    void add(long long k, long long m) {
        auto z = insert({k, m, 0}), y = z++, x = y;
        while (isect(y, z)) z = erase(z);
        if (x != begin() && isect(--x, y)) isect(x, y = erase(y));
        while ((y = x) != begin() && (--x)->p >= y->p) isect(x, erase(y));
    }

    long long query(long long x) const {
        assert(!empty());
        auto l = *lower_bound(x);
        return l.k * x + l.m;
    }
};

int main() {
    LineContainer lc; // max envelope
    lc.add(2, 1);     // 2x + 1
    lc.add(-1, 10);   // -x + 10
    lc.add(0, 6);     // 6
    assert(lc.query(0) == 10);
    assert(lc.query(3) == 7); // max(7, 7, 6) = 7
    assert(lc.query(5) == 11);

    std::cout << "convex_hull_trick tests passed\n";
    return 0;
}
