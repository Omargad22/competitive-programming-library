/*
    Algorithm: Meet in the Middle

    Description:
    Splits an N-element problem (N <= 40) into two halves of size N/2 (<= 20),
    enumerates all 2^(N/2) states for each half, and combines them using sorting +
    binary search / two pointers.

    When to Use:
    - Subset sum / knapsack / XOR / 4-sum where N <= 40 and values are too large (10^9) for DP.

    Time Complexity: O(N * 2^(N/2)) (or O(2^(N/2)) with merge-style generation)
    Space Complexity: O(2^(N/2))

    Edge Cases & Notes:
    - Handle N = 0 and N = 1 cleanly.
    - Use `long long` for sums.

    Related: 09_searching_and_sorting/binary_and_ternary_search.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Returns max subset sum <= limit
long long max_subset_sum_mitm(const std::vector<long long>& a, long long limit) {
    int n = static_cast<int>(a.size());
    int mid = n / 2;

    auto gen_sums = [&](int l, int r) {
        std::vector<long long> sums = {0};
        for (int i = l; i < r; ++i) {
            int sz = static_cast<int>(sums.size());
            for (int j = 0; j < sz; ++j) {
                if (sums[j] + a[i] <= limit) {
                    sums.push_back(sums[j] + a[i]);
                }
            }
        }
        return sums;
    };

    auto left = gen_sums(0, mid);
    auto right = gen_sums(mid, n);
    std::sort(right.begin(), right.end());

    long long best = 0;
    for (long long x : left) {
        auto it = std::upper_bound(right.begin(), right.end(), limit - x);
        if (it != right.begin()) {
            best = std::max(best, x + *std::prev(it));
        }
    }
    return best;
}

int main() {
    std::vector<long long> a = {10, 20, 35, 50, 75, 100};
    assert(max_subset_sum_mitm(a, 90) == 85);  // 10 + 75 or 35 + 50
    assert(max_subset_sum_mitm(a, 185) == 185); // 10 + 75 + 100
    assert(max_subset_sum_mitm({}, 10) == 0);

    std::cout << "meet_in_the_middle tests passed\n";
    return 0;
}
