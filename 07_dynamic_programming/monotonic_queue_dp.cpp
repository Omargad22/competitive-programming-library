/*
    Algorithm: Monotonic Queue DP Optimization (Bounded Knapsack)

    Description:
    Optimizes Bounded Knapsack (each item `i` has weight `w`, value `v`, and count `cnt`)
    from O(N * W * cnt) down to O(N * W) by grouping weights modulo `w` and using a
    sliding-window maximum deque!

    When to Use:
    - Bounded Knapsack with large item counts.
    - Any 1D DP where `dp[i]` takes max/min over a fixed-width window `[i - k, i - 1]`.

    Time Complexity: O(N * W)
    Space Complexity: O(W)

    Edge Cases & Notes:
    - When `w * cnt >= W`, treat the item as Unbounded Knapsack for simplicity.
    - Store `(step_k, dp[j] - step_k * v)` in the monotonic deque.

    Related: 05_data_structures/monotonic_stack_and_queue.cpp, 07_dynamic_programming/knapsack_and_subset_sum.cpp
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

ll bounded_knapsack(int W, const vector<int>& wt,
                           const vector<ll>& val,
                           const vector<int>& cnt) {
    vector<ll> dp(W + 1, 0);
    for (size_t i = 0; i < wt.size(); ++i) {
        int w = wt[i], c = cnt[i];
        ll v = val[i];
        if (w == 0 || c == 0) continue;
        for (int rem = 0; rem < w; ++rem) {
            deque<pair<int, ll>> dq; // {k, dp[rem + k*w] - k*v}
            for (int k = 0; rem + k * w <= W; ++k) {
                ll cur = dp[rem + k * w] - k * v;
                while (!dq.empty() && dq.back().second <= cur) dq.pop_back();
                dq.emplace_back(k, cur);
                while (!dq.empty() && dq.front().first < k - c) dq.pop_front();
                dp[rem + k * w] = dq.front().second + k * v;
            }
        }
    }
    return dp[W];
}

int main() {
    // 2 items of (wt=2, val=5, cnt=2) and 1 item of (wt=3, val=8, cnt=1), W=7 => 5+5+8 = 18
    assert(bounded_knapsack(7, {2, 3}, {5, 8}, {2, 1}) == 18);

    cout << "monotonic_queue_dp tests passed\n";
    return 0;
}
