/*
    Algorithm: Broken Profile DP (Domino Tiling on N x M Grid)

    Description:
    Counts the number of ways to tile an N x M grid (N <= 12) with 1 x 2 dominoes
    using cell-by-cell or column-by-column bitmask DP over the jagged boundary profile.

    When to Use:
    - Grid tiling / Hamiltonian path on narrow grids (min(N, M) <= 12).

    Time Complexity: O(N * M * 2^N) (cell-by-cell transition, no 3^N submask loop!)
    Space Complexity: O(2^N)

    Edge Cases & Notes:
    - Always transpose if M < N so `N <= M` (smaller dimension is in the exponent!).
    - If `N * M` is odd, answer is 0 immediately.

    Related: 04_number_systems_and_bitmask/bitmask_dp.cpp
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

ll count_domino_tilings(int n, int m, ll mod) {
    if ((n * m) & 1) return 0;
    if (n > m) swap(n, m);
    int lim = 1 << n;
    vector<ll> dp(lim, 0), ndp(lim, 0);
    dp[0] = 1;

    for (int col = 0; col < m; ++col) {
        for (int row = 0; row < n; ++row) {
            fill(all(ndp), 0);
            for (int mask = 0; mask < lim; ++mask) {
                if (dp[mask] == 0) continue;
                if (mask & (1 << row)) {
                    // Cell (row, col) is already covered by a horizontal domino from col - 1
                    ndp[mask ^ (1 << row)] = (ndp[mask ^ (1 << row)] + dp[mask]) % mod;
                } else {
                    // Option 1: place horizontal domino (covers (row, col) and (row, col+1))
                    ndp[mask | (1 << row)] = (ndp[mask | (1 << row)] + dp[mask]) % mod;
                    // Option 2: place vertical domino if next row is free
                    if (row + 1 < n && !(mask & (1 << (row + 1)))) {
                        ndp[mask | (1 << (row + 1))] = (ndp[mask | (1 << (row + 1))] + dp[mask]) % mod;
                    }
                }
            }
            swap(dp, ndp);
        }
    }
    return dp[0];
}

int main() {
    const ll MOD = 1000000007LL;
    assert(count_domino_tilings(2, 3, MOD) == 3);
    assert(count_domino_tilings(4, 2, MOD) == 5);
    assert(count_domino_tilings(3, 3, MOD) == 0);

    cout << "profile_dp tests passed\n";
    return 0;
}
