/*
    Algorithm: Binary Search (on Answer) and Ternary Search

    Description:
    1. Binary Search on Answer: Finds the minimum/maximum `x` satisfying a monotonic
       predicate `ok(x)` using overflow-safe midpoint `lo + (hi - lo) / 2`.
    2. Ternary Search: Finds the minimum/maximum of a unimodal function on `[L, R]`
       (both continuous `double` and discrete `long long`).

    When to Use:
    - "Minimize the maximum" / "Maximize the minimum" -> Binary Search on Answer.
    - Unimodal convex/concave optimization -> Ternary Search.

    Time Complexity: O(log(Range) * T_check)
    Space Complexity: O(1)

    Edge Cases & Notes:
    - For discrete ternary search on integers, stop when `hi - lo <= 2` and
      linearly scan `[lo, hi]` (avoids infinite loop!).
    - For continuous ternary search, run a fixed number of iterations (e.g., 100)
      instead of `while (hi - lo > EPS)` to avoid floating-point precision hangs.

    Related: 02_stl/binary_search_stl.cpp
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

template <typename Pred>
long long binary_search_min(long long lo, long long hi, Pred ok) {
    long long ans = hi + 1;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (ok(mid)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}

template <typename Func>
double ternary_search_min_real(double lo, double hi, Func f, int iters = 100) {
    for (int i = 0; i < iters; ++i) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        if (f(m1) < f(m2)) hi = m2;
        else lo = m1;
    }
    return (lo + hi) * 0.5;
}

template <typename Func>
long long ternary_search_min_int(long long lo, long long hi, Func f) {
    while (hi - lo > 2) {
        long long m1 = lo + (hi - lo) / 3;
        long long m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2;
        else lo = m1;
    }
    long long best_x = lo;
    for (long long x = lo + 1; x <= hi; ++x) {
        if (f(x) < f(best_x)) best_x = x;
    }
    return best_x;
}

int main() {
    // Smallest x >= 0 such that x^2 >= 50 is 8
    assert(binary_search_min(0, 100, [](long long x) { return x * x >= 50; }) == 8);

    double xm = ternary_search_min_real(-10.0, 10.0, [](double x) { return (x - 3.5) * (x - 3.5) + 2.0; });
    assert(std::abs(xm - 3.5) < 1e-7); // smooth minimum precision limit ~sqrt(eps)

    long long xi = ternary_search_min_int(-10, 10, [](long long x) { return (x - 4) * (x - 4); });
    assert(xi == 4);

    std::cout << "binary_and_ternary_search tests passed\n";
    return 0;
}
