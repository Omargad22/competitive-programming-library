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

#include <algorithm>
#include <cassert>
#include <deque>
#include <iostream>
#include <utility>
#include <vector>

long long bounded_knapsack(int W, const std::vector<int>& wt,
                           const std::vector<long long>& val,
                           const std::vector<int>& cnt) {
    std::vector<long long> dp(W + 1, 0);
    for (size_t i = 0; i < wt.size(); ++i) {
        int w = wt[i], c = cnt[i];
        long long v = val[i];
        if (w == 0 || c == 0) continue;
        for (int rem = 0; rem < w; ++rem) {
            std::deque<std::pair<int, long long>> dq; // {k, dp[rem + k*w] - k*v}
            for (int k = 0; rem + k * w <= W; ++k) {
                long long cur = dp[rem + k * w] - k * v;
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

    std::cout << "monotonic_queue_dp tests passed\n";
    return 0;
}
