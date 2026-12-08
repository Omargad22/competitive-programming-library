/*
    Algorithm: Interval DP (Matrix Chain Multiplication / Merging Stones)

    Description:
    Computes optimal cost over contiguous intervals `[l, r]` by iterating over
    interval length `len = 2..N` and splitting at `k` in `[l, r - 1]`:
      dp[l][r] = min_{l <= k < r} (dp[l][k] + dp[k + 1][r] + cost(l, r))

    When to Use:
    - Merging adjacent elements, optimal BST, polygon triangulation, palindrome partitioning (N <= 500).

    Time Complexity: O(N^3)
    Space Complexity: O(N^2)

    Edge Cases & Notes:
    - Always iterate by increasing interval length `len` so subintervals are already computed.

    Related: 07_dynamic_programming/knuth_optimization.cpp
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

// Minimum cost to merge N adjacent piles into 1 (cost of merge = sum of pile sizes)
ll min_merge_stones(const vector<ll>& a) {
    int n = static_cast<int>(a.size());
    if (n <= 1) return 0;
    vector<ll> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + a[i];

    const ll INF = 4e18;
    vector<vector<ll>> dp(n, vector<ll>(n, 0));
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            dp[l][r] = INF;
            ll sum = pref[r + 1] - pref[l];
            for (int k = l; k < r; ++k) {
                dp[l][r] = min(dp[l][r], dp[l][k] + dp[k + 1][r] + sum);
            }
        }
    }
    return dp[0][n - 1];
}

int main() {
    // {1, 2, 3} -> merge(1,2)=3 [cost 3], merge(3,3)=6 [cost 6] => total 9
    assert(min_merge_stones({1, 2, 3}) == 9);
    assert(min_merge_stones({4}) == 0);

    cout << "interval_dp tests passed\n";
    return 0;
}
