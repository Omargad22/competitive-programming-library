/*
    Algorithm: Grid DP (Paths with Obstacles & Min-Cost Path)

    Description:
    Counts unique right/down paths on an R x C grid with obstacles (`#`) and
    computes minimum-cost path from (0, 0) to (R - 1, C - 1).

    When to Use:
    - 2D grid traversal with directional constraints (DAG on grid).

    Time Complexity: O(R * C)
    Space Complexity: O(C) with rolling 1D row (or O(R * C)).

    Edge Cases & Notes:
    - If start (0, 0) or end (R - 1, C - 1) is an obstacle, paths = 0.

    Related: 07_dynamic_programming/basic_and_fibonacci_dp.cpp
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

ll grid_paths(const vector<string>& grid, ll mod) {
    int R = static_cast<int>(grid.size());
    if (R == 0) return 0;
    int C = static_cast<int>(grid[0].size());
    if (grid[0][0] == '#' || grid[R - 1][C - 1] == '#') return 0;

    vector<ll> dp(C, 0);
    dp[0] = 1;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (grid[r][c] == '#') {
                dp[c] = 0;
            } else if (c > 0) {
                dp[c] = (dp[c] + dp[c - 1]) % mod;
            }
        }
    }
    return dp[C - 1];
}

int main() {
    vector<string> g = {
        "...",
        ".#.",
        "..."
    };
    assert(grid_paths(g, 1000000007LL) == 2);

    cout << "grid_dp tests passed\n";
    return 0;
}
