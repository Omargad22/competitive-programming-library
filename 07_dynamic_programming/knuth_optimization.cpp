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

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

long long knuth_merge_stones(const std::vector<long long>& a) {
    int n = static_cast<int>(a.size());
    if (n <= 1) return 0;
    std::vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + a[i];

    const long long INF = 4e18;
    std::vector<std::vector<long long>> dp(n, std::vector<long long>(n, 0));
    std::vector<std::vector<int>> opt(n, std::vector<int>(n, 0));

    for (int i = 0; i < n; ++i) opt[i][i] = i;

    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            dp[i][j] = INF;
            long long c = pref[j + 1] - pref[i];
            int lo = opt[i][j - 1];
            int hi = std::min(j - 1, opt[i + 1][j]);
            for (int k = lo; k <= hi; ++k) {
                long long val = dp[i][k] + dp[k + 1][j] + c;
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

    std::cout << "knuth_optimization tests passed\n";
    return 0;
}
