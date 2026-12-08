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

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Example: Partition array into K subarrays minimizing sum of (subarray_sum)^2
long long min_partition_cost_dc(const std::vector<long long>& a, int K) {
    int n = static_cast<int>(a.size());
    std::vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + a[i];

    auto cost = [&](int l, int r) { // 1-indexed inclusive [l, r]
        long long s = pref[r] - pref[l - 1];
        return s * s;
    };

    const long long INF = 4e18;
    std::vector<long long> dp_prev(n + 1, INF), dp_cur(n + 1, INF);
    dp_prev[0] = 0;

    auto compute = [&](auto&& self, int l, int r, int opt_l, int opt_r) -> void {
        if (l > r) return;
        int mid = (l + r) / 2;
        long long best_val = INF;
        int best_j = opt_l;
        int lim = std::min(mid - 1, opt_r);
        for (int j = opt_l; j <= lim; ++j) {
            long long val = dp_prev[j] + cost(j + 1, mid);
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
        std::fill(dp_cur.begin(), dp_cur.end(), INF);
        compute(compute, k, n, k - 1, n - 1);
        std::swap(dp_prev, dp_cur);
    }
    return dp_prev[n];
}

int main() {
    // {1, 2, 3, 4} into K=2 parts: {1,2,3}=6 (36) + {4}=4 (16) = 52
    assert(min_partition_cost_dc({1, 2, 3, 4}, 2) == 52);

    std::cout << "divide_and_conquer_dp tests passed\n";
    return 0;
}
