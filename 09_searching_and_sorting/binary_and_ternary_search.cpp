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

#include <bits/stdc++.h>
using namespace std;

// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;

#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);

#define ll long long
#define ld long double

#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()

#define ON(n, k) ((n) | (1LL << (k)))
#define OFF(n, k) ((n) & ~(1LL << (k)))
#define Flip(n, k) ((n) ^ (1 << (k)))
#define Gray(n) ((n) ^ (n >> 1))
#define isON(n, k) (((n) >> (k)) & 1)

#define fx(s) fixed << setprecision(s)
#define dpp(arr, val) memset(arr, val, sizeof(arr))

#define lcm(a, b) (a / __gcd(a, b)) * b
#define is_power_of_two(n) (n && ((n & n - 1) == 0))

#define endl "\n"

const ll N = 4e5 + 10;
const ll M = 1e2 + 1;
const ll mod = 1e9 + 7;
const ll OO = 0x3f3f3f3f;
const ll Log = 20;
const ll SQ = 317;

int dx[] = {0, 0, 1, -1, 1, 1, -1, -1};
int dy[] = {1, -1, 0, 0, 1, -1, 1, -1};

const double PI = acos(-1);

using cd = complex<double>;
#include <cassert>

template <typename Pred>
ll binary_search_min(ll lo, ll hi, Pred ok) {
    ll ans = hi + 1;
    while (lo <= hi) {
        ll mid = lo + (hi - lo) / 2;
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
ll ternary_search_min_int(ll lo, ll hi, Func f) {
    while (hi - lo > 2) {
        ll m1 = lo + (hi - lo) / 3;
        ll m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2;
        else lo = m1;
    }
    ll best_x = lo;
    for (ll x = lo + 1; x <= hi; ++x) {
        if (f(x) < f(best_x)) best_x = x;
    }
    return best_x;
}

int main() {
    // Smallest x >= 0 such that x^2 >= 50 is 8
    assert(binary_search_min(0, 100, [](ll x) { return x * x >= 50; }) == 8);

    double xm = ternary_search_min_real(-10.0, 10.0, [](double x) { return (x - 3.5) * (x - 3.5) + 2.0; });
    assert(abs(xm - 3.5) < 1e-7); // smooth minimum precision limit ~sqrt(eps)

    ll xi = ternary_search_min_int(-10, 10, [](ll x) { return (x - 4) * (x - 4); });
    assert(xi == 4);

    cout << "binary_and_ternary_search tests passed\n";
    return 0;
}
