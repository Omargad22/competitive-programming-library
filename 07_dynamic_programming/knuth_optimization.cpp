/*
    Algorithm: Knuth's Optimization

    Description:
    Optimizes Interval DP:
      dp[i][j] = min_{i <= k < j} (dp[i][k] + dp[k + 1][j]) + cost(i, j)
    from O(N^3) to O(N^2) when `cost` satisfies Quadrangle Inequality and Monotonicity,
    guaranteeing `opt[i][j - 1] <= opt[i][j] <= opt[i + 1][j]`.

    When to Use:
    - Optimal Binary Search Tree, cutting sticks / merging stones (N <= 2000-5000).

    Time Complexity: O(N^2)
    Space Complexity: O(N^2)

    Edge Cases & Notes:
    - Base case: `opt[i][i] = i`, `dp[i][i] = 0`.
    - For `len = 2`: search `k` from `opt[i][j - 1]` to `min(j - 1, opt[i + 1][j])`.

    Related: 07_dynamic_programming/interval_dp.cpp, 07_dynamic_programming/divide_and_conquer_dp.cpp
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

ll knuth_merge_stones(const vector<ll>& a) {
    int n = static_cast<int>(a.size());
    if (n <= 1) return 0;
    vector<ll> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + a[i];

    const ll INF = 4e18;
    vector<vector<ll>> dp(n, vector<ll>(n, 0));
    vector<vector<int>> opt(n, vector<int>(n, 0));

    for (int i = 0; i < n; ++i) opt[i][i] = i;

    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            dp[i][j] = INF;
            ll c = pref[j + 1] - pref[i];
            int lo = opt[i][j - 1];
            int hi = min(j - 1, opt[i + 1][j]);
            for (int k = lo; k <= hi; ++k) {
                ll val = dp[i][k] + dp[k + 1][j] + c;
                if (val < dp[i][j]) {
                    dp[i][j] = val;
                    opt[i][j] = k;
                }
            }
        }
    }
    return dp[0][n - 1];
}

int main() {
    assert(knuth_merge_stones({1, 2, 3}) == 9);
    assert(knuth_merge_stones({10, 20, 30, 40}) == 190);

    cout << "knuth_optimization tests passed\n";
    return 0;
}
