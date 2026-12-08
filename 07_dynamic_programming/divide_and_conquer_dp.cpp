/*
    Algorithm: Divide and Conquer DP Optimization

    Description:
    Optimizes 2D DP of the form:
      dp[k][i] = min_{j < i} (dp[k - 1][j] + cost(j + 1, i))
    from O(K * N^2) down to O(K * N log N) when the optimal split point `opt[k][i]`
    is monotonic: `opt[k][i] <= opt[k][i + 1]` (e.g. cost satisfies Quadrangle Inequality).

    When to Use:
    - Partitioning an array into K contiguous subarrays with convex/QI cost.

    Time Complexity: O(K * N log N)
    Space Complexity: O(N) (rolling layers)

    Edge Cases & Notes:
    - `opt_r` must be `min(mid - 1, opt_r)` (cannot split at `j >= mid` if non-empty).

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

// Example: Partition array into K subarrays minimizing sum of (subarray_sum)^2
ll min_partition_cost_dc(const vector<ll>& a, int K) {
    int n = static_cast<int>(a.size());
    vector<ll> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + a[i];

    auto cost = [&](int l, int r) { // 1-indexed inclusive [l, r]
        ll s = pref[r] - pref[l - 1];
        return s * s;
    };

    const ll INF = 4e18;
    vector<ll> dp_prev(n + 1, INF), dp_cur(n + 1, INF);
    dp_prev[0] = 0;

    auto compute = [&](auto&& self, int l, int r, int opt_l, int opt_r) -> void {
        if (l > r) return;
        int mid = (l + r) / 2;
        ll best_val = INF;
        int best_j = opt_l;
        int lim = min(mid - 1, opt_r);
        for (int j = opt_l; j <= lim; ++j) {
            ll val = dp_prev[j] + cost(j + 1, mid);
            if (val < best_val) {
                best_val = val;
                best_j = j;
            }
        }
        dp_cur[mid] = best_val;
        self(self, l, mid - 1, opt_l, best_j);
        self(self, mid + 1, r, best_j, opt_r);
    };

    for (int k = 1; k <= K; ++k) {
        fill(all(dp_cur), INF);
        compute(compute, k, n, k - 1, n - 1);
        swap(dp_prev, dp_cur);
    }
    return dp_prev[n];
}

int main() {
    // {1, 2, 3, 4} into K=2 parts: {1,2,3}=6 (36) + {4}=4 (16) = 52
    assert(min_partition_cost_dc({1, 2, 3, 4}, 2) == 52);

    cout << "divide_and_conquer_dp tests passed\n";
    return 0;
}
