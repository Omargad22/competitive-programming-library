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

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Minimum cost to merge N adjacent piles into 1 (cost of merge = sum of pile sizes)
long long min_merge_stones(const std::vector<long long>& a) {
    int n = static_cast<int>(a.size());
    if (n <= 1) return 0;
    std::vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + a[i];

    const long long INF = 4e18;
    std::vector<std::vector<long long>> dp(n, std::vector<long long>(n, 0));
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            dp[l][r] = INF;
            long long sum = pref[r + 1] - pref[l];
            for (int k = l; k < r; ++k) {
                dp[l][r] = std::min(dp[l][r], dp[l][k] + dp[k + 1][r] + sum);
            }
        }
    }
    return dp[0][n - 1];
}

int main() {
    // {1, 2, 3} -> merge(1,2)=3 [cost 3], merge(3,3)=6 [cost 6] => total 9
    assert(min_merge_stones({1, 2, 3}) == 9);
    assert(min_merge_stones({4}) == 0);

    std::cout << "interval_dp tests passed\n";
    return 0;
}
