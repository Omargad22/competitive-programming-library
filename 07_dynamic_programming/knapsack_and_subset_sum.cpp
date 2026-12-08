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

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

long long knapsack_01(int W, const std::vector<int>& wt, const std::vector<long long>& val) {
    std::vector<long long> dp(W + 1, 0);
    for (size_t i = 0; i < wt.size(); ++i) {
        for (int w = W; w >= wt[i]; --w) {
            dp[w] = std::max(dp[w], dp[w - wt[i]] + val[i]);
        }
    }
    return dp[W];
}

long long knapsack_unbounded(int W, const std::vector<int>& wt, const std::vector<long long>& val) {
    std::vector<long long> dp(W + 1, 0);
    for (size_t i = 0; i < wt.size(); ++i) {
        for (int w = wt[i]; w <= W; ++w) {
            dp[w] = std::max(dp[w], dp[w - wt[i]] + val[i]);
        }
    }
    return dp[W];
}

long long coin_change_ways(int target, const std::vector<int>& coins, long long mod) {
    std::vector<long long> dp(target + 1, 0);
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

    std::cout << "knapsack_and_subset_sum tests passed\n";
    return 0;
}
