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

template <typename T, typename Op>
struct DisjointSparseTable {
    int n, sz, levels;
    Op op;
    vector<vector<T>> t;

    DisjointSparseTable(const vector<T>& a, T identity, Op oper)
        : n(static_cast<int>(a.size())), op(oper) {
        sz = 1;
        levels = 0;
        while (sz < n) { sz <<= 1; ++levels; }
        if (levels == 0) levels = 1;
        t.assign(levels, vector<T>(sz, identity));
        vector<T> arr = a;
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
        base = move(arr);
    }

    vector<T> base;

    T query(int l, int r) const {
        assert(0 <= l && l <= r && r < n);
        if (l == r) return base[l];
        int lvl = 31 - __builtin_clz(l ^ r);
        return op(t[lvl][l], t[lvl][r]);
    }
};

int main() {
    const ll MOD = 1000000007LL;
    vector<ll> a = {2, 0, 5, 3, 4, 7};
    auto mul = [&](ll x, ll y) { return (x * y) % MOD; };
    DisjointSparseTable<ll, decltype(mul)> dst(a, 1LL, mul);

    assert(dst.query(0, 5) == 0);
    assert(dst.query(2, 5) == (5LL * 3 * 4 * 7) % MOD);
    assert(dst.query(3, 3) == 3);

    cout << "disjoint_sparse_table tests passed\n";
    return 0;
}
