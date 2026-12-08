/*
    Algorithm: Knapsack 0/1, Unbounded Knapsack, Subset Sum, and Coin Change

    Description:
    Classic capacity-based DP variants in O(N * W) time and O(W) space:
    - 0/1 Knapsack: iterate `w` DOWNWARDS from W to weight[i] (each item at most once).
    - Unbounded Knapsack / Coin Change: iterate `w` UPWARDS from weight[i] to W.

    When to Use:
    - Sum/weight optimization with W <= 10^5 and N * W <= 10^8.

    Time Complexity: O(N * W)
    Space Complexity: O(W)

    Edge Cases & Notes:
    - Coin Change (combinations vs permutations):
      - Loop `coin` outer, `w` inner => number of COMBINATIONS (order doesn't matter).
      - Loop `w` outer, `coin` inner => number of ORDERED sequences (permutations).

    Related: 02_stl/bitset_usage.cpp, 07_dynamic_programming/monotonic_queue_dp.cpp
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

ll knapsack_01(int W, const vector<int>& wt, const vector<ll>& val) {
    vector<ll> dp(W + 1, 0);
    for (size_t i = 0; i < wt.size(); ++i) {
        for (int w = W; w >= wt[i]; --w) {
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
        }
    }
    return dp[W];
}

ll knapsack_unbounded(int W, const vector<int>& wt, const vector<ll>& val) {
    vector<ll> dp(W + 1, 0);
    for (size_t i = 0; i < wt.size(); ++i) {
        for (int w = wt[i]; w <= W; ++w) {
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
        }
    }
    return dp[W];
}

ll coin_change_ways(int target, const vector<int>& coins, ll mod) {
    vector<ll> dp(target + 1, 0);
    dp[0] = 1;
    for (int c : coins) {
        for (int w = c; w <= target; ++w) {
            dp[w] = (dp[w] + dp[w - c]) % mod;
        }
    }
    return dp[target];
}

int main() {
    assert(knapsack_01(5, {1, 2, 3}, {6, 10, 12}) == 22);       // wt 2+3 -> val 22
    assert(knapsack_unbounded(5, {1, 2, 3}, {6, 10, 12}) == 30); // 5 * wt 1 -> val 30
    assert(coin_change_ways(5, {1, 2, 5}, 1000000007LL) == 4);   // {5, 2+2+1, 2+1+1+1, 1*5}

    cout << "knapsack_and_subset_sum tests passed\n";
    return 0;
}
