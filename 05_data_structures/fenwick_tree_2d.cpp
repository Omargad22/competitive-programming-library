/*
    Algorithm: 2D Fenwick Tree (2D BIT)

    Description:
    Supports point updates and 2D submatrix sum queries on an N x M grid.

    When to Use:
    - 2D point add + submatrix sum queries with N, M <= 2000.

    Time Complexity: O(log N * log M) per update/query.
    Space Complexity: O(N * M).

    Edge Cases & Notes:
    - 0-based inclusive public API: query(r1, c1, r2, c2).
    - For large coordinates (10^9) with offline queries, use Coordinate Compression
      + Offline 2D Fenwick (pre-allocate only needed y-coordinates per x-node).

    Related: 05_data_structures/fenwick_tree.cpp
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

template <typename T = ll>
struct Fenwick2D {
    int n, m;
    vector<vector<T>> bit;

    Fenwick2D(int n_, int m_) : n(n_), m(m_), bit(n_ + 1, vector<T>(m_ + 1, T{})) {}

    void add(int r, int c, T delta) {
        for (int i = r + 1; i <= n; i += i & -i) {
            for (int j = c + 1; j <= m; j += j & -j) {
                bit[i][j] += delta;
            }
        }
    }

    T prefix(int r, int c) const {
        T s = T{};
        for (int i = r + 1; i > 0; i -= i & -i) {
            for (int j = c + 1; j > 0; j -= j & -j) {
                s += bit[i][j];
            }
        }
        return s;
    }

    T query(int r1, int c1, int r2, int c2) const {
        if (r1 > r2 || c1 > c2) return T{};
        T res = prefix(r2, c2);
        if (r1 > 0) res -= prefix(r1 - 1, c2);
        if (c1 > 0) res -= prefix(r2, c1 - 1);
        if (r1 > 0 && c1 > 0) res += prefix(r1 - 1, c1 - 1);
        return res;
    }
};

int main() {
    Fenwick2D<ll> fw(4, 4);
    fw.add(1, 1, 5);
    fw.add(2, 3, 7);
    fw.add(0, 0, 2);
    assert(fw.query(1, 1, 2, 3) == 12);
    assert(fw.query(0, 0, 3, 3) == 14);
    assert(fw.query(2, 0, 3, 2) == 0);

    cout << "fenwick_tree_2d tests passed\n";
    return 0;
}
