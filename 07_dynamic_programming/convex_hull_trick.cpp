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

struct Line {
    mutable ll k, m, p;
    bool operator<(const Line& o) const { return k < o.k; }
    bool operator<(ll x) const { return p < x; }
};

struct LineContainer : multiset<Line, less<>> {
    static constexpr ll INF = numeric_limits<ll>::max();

    static ll div_floor(ll a, ll b) {
        return a / b - ((a ^ b) < 0 && a % b);
    }

    bool isect(iterator x, iterator y) {
        if (y == end()) { x->p = INF; return false; }
        if (x->k == y->k) x->p = (x->m > y->m) ? INF : -INF;
        else x->p = div_floor(y->m - x->m, x->k - y->k);
        return x->p >= y->p;
    }

    void add(ll k, ll m) {
        auto z = insert({k, m, 0}), y = z++, x = y;
        while (isect(y, z)) z = erase(z);
        if (x != begin() && isect(--x, y)) isect(x, y = erase(y));
        while ((y = x) != begin() && (--x)->p >= y->p) isect(x, erase(y));
    }

    ll query(ll x) const {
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

    cout << "convex_hull_trick tests passed\n";
    return 0;
}
