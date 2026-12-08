/*
    Algorithm: Square Root Decomposition (Block Decomposition)

    Description:
    Partitions an array of size N into blocks of size B = ceil(sqrt(N)), maintaining
    per-block aggregates for O(1) point/block updates and O(sqrt(N)) range queries.

    When to Use:
    - Range queries/updates that are hard to merge in a Segment Tree (e.g., complex
      frequency counts, local brute force inside partial blocks).

    Time Complexity: O(N) build, O(1) point update, O(sqrt(N)) range query.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Handle same-block query `[l, r]` directly in one loop to avoid double-counting.

    Related: 05_data_structures/mos_algorithm.cpp
*/

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

struct SqrtDecomp {
    int n, B;
    std::vector<long long> a, block_sum;

    explicit SqrtDecomp(const std::vector<long long>& init)
        : n(static_cast<int>(init.size())),
          B(std::max(1, static_cast<int>(std::sqrt(n)))),
          a(init),
          block_sum((n + B - 1) / B, 0) {
        for (int i = 0; i < n; ++i) block_sum[i / B] += a[i];
    }

    void update(int idx, long long val) {
        block_sum[idx / B] += val - a[idx];
        a[idx] = val;
    }

    long long query(int l, int r) const {
        if (l > r) return 0;
        long long sum = 0;
        int bl = l / B, br = r / B;
        if (bl == br) {
            for (int i = l; i <= r; ++i) sum += a[i];
        } else {
            int end_bl = (bl + 1) * B;
            for (int i = l; i < end_bl; ++i) sum += a[i];
            for (int b = bl + 1; b < br; ++b) sum += block_sum[b];
            for (int i = br * B; i <= r; ++i) sum += a[i];
        }
        return sum;
    }
};

int main() {
    SqrtDecomp sd({1, 2, 3, 4, 5, 6, 7, 8, 9});
    assert(sd.query(1, 7) == 35);
    sd.update(4, 50); // 5 -> 50
    assert(sd.query(0, 8) == 90);
    assert(sd.query(3, 5) == 60);

    std::cout << "sqrt_decomposition tests passed\n";
    return 0;
}
