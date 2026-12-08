/*
    Algorithm: Two Pointers, Sliding Window, and Sweep Line

    Description:
    1. Two Pointers: Longest subarray with sum <= S (for non-negative elements) in O(N).
    2. Sweep Line: Maximum number of overlapping intervals at any point in O(N log N).

    When to Use:
    - Monotonic subarray conditions -> Two Pointers.
    - Interval overlap / union length / skyline problems -> Sweep Line.

    Time Complexity: O(N) for Two Pointers, O(N log N) for Sweep Line.
    Space Complexity: O(1) for Two Pointers, O(N) for Sweep Line.

    Edge Cases & Notes:
    - In Sweep Line, decide tie-breaking at equal coordinates:
      - If `[l, r]` closed intervals overlap at `l == r`, process `+1` (start) BEFORE `-1` (end).
      - If half-open `[l, r)`, process `-1` BEFORE `+1`.

    Related: 10_greedy_algorithms/interval_greedy.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

int longest_subarray_sum_le(const std::vector<long long>& a, long long S) {
    int n = static_cast<int>(a.size());
    int l = 0, best = 0;
    long long sum = 0;
    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (l <= r && sum > S) sum -= a[l++];
        best = std::max(best, r - l + 1);
    }
    return best;
}

// Closed intervals [l, r]
int max_interval_overlap(const std::vector<std::pair<int, int>>& ivs) {
    std::vector<std::pair<int, int>> events;
    events.reserve(ivs.size() * 2);
    for (const auto& [l, r] : ivs) {
        events.emplace_back(l, -1); // -1 = start (comes before +1 = end on tie)
        events.emplace_back(r, 1);
    }
    std::sort(events.begin(), events.end());
    int cur = 0, best = 0;
    for (const auto& [x, type] : events) {
        (void)x;
        cur -= type; // +1 on start, -1 on end
        best = std::max(best, cur);
    }
    return best;
}

int main() {
    assert(longest_subarray_sum_le({1, 2, 1, 0, 1, 1, 0}, 4) == 5); // {1,0,1,1,0}
    assert(max_interval_overlap({{1, 4}, {2, 5}, {4, 6}, {7, 8}}) == 3); // at x = 4

    std::cout << "two_pointers_sliding_window_sweep tests passed\n";
    return 0;
}
