/*
    Topic: std::bitset

    Description:
    Fixed-size bit array supporting O(N / 64) bitwise AND/OR/XOR/shift operations,
    popcount, and fast set-bit iteration.

    When to Use:
    - Subset sum DP speedup by factor of 64 (N * W / 64 <= 10^8).
    - Graph reachability / transitive closure / triangle counting in dense graphs.

    Time Complexity: O(N / 64) for bitwise ops, O(1) for bit access.
    Space Complexity: N / 8 bytes.

    Edge Cases & Notes:
    - Size `N` must be a compile-time constant! For dynamic sizes, either use
      several fixed sizes (e.g., template dispatch) or manual `vector<uint64_t>`.
    - GCC provides `_Find_first()` and `_Find_next(pos)` (returns size when done).

    Related: 07_dynamic_programming/knapsack_and_subset_sum.cpp
*/

#include <bitset>
#include <cassert>
#include <iostream>
#include <vector>

// Subset sum in O(N * MAX_SUM / 64) using bitset
bool can_reach_sum(const std::vector<int>& nums, int target) {
    constexpr int MAXS = 10005;
    if (target < 0 || target >= MAXS) return false;
    std::bitset<MAXS> dp;
    dp[0] = 1;
    for (int x : nums) {
        if (x >= 0 && x < MAXS) dp |= (dp << x);
    }
    return dp[target];
}

int main() {
    assert(can_reach_sum({3, 7, 1, 8}, 11));   // 3 + 8
    assert(!can_reach_sum({3, 7, 1, 8}, 13));  // impossible

    std::bitset<64> b;
    b.set(2);
    b.set(17);
    b.set(45);
    assert(b.count() == 3);

    std::vector<int> bits;
    for (size_t i = b._Find_first(); i < b.size(); i = b._Find_next(i)) {
        bits.push_back(static_cast<int>(i));
    }
    assert((bits == std::vector<int>{2, 17, 45}));

    std::cout << "bitset_usage tests passed\n";
    return 0;
}
