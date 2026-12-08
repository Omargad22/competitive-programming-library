/*
    Algorithm: Interval Greedy (Activity Selection, Interval Covering)

    Description:
    1. Activity Selection (Max Disjoint Intervals): Sort by right endpoint `r` ascending,
       greedily pick the earliest-ending compatible interval.
    2. Interval Covering: Minimum number of intervals from a set needed to cover
       target `[L, R]`: sort by `l` ascending and greedily pick the one extending `r` farthest.

    When to Use:
    - Scheduling non-overlapping events, covering a segment with minimum sub-intervals.

    Time Complexity: O(N log N)
    Space Complexity: O(1) extra.

    Edge Cases & Notes:
    - Activity Selection: check `iv.l >= cur_end` (or `>` if strict non-overlap).
    - Interval Covering: return -1 if a gap is encountered (`max_reach == cur`).

    Related: 10_greedy_algorithms/two_pointers_sliding_window_sweep.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

int max_disjoint_intervals(std::vector<std::pair<int, int>> ivs) {
    std::sort(ivs.begin(), ivs.end(), [](const auto& a, const auto& b) {
        return a.second < b.second;
    });
    int cnt = 0, last_end = std::numeric_limits<int>::min();
    for (const auto& [l, r] : ivs) {
        if (l >= last_end) {
            ++cnt;
            last_end = r;
        }
    }
    return cnt;
}

int min_intervals_to_cover(int L, int R, std::vector<std::pair<int, int>> ivs) {
    std::sort(ivs.begin(), ivs.end());
    int cnt = 0, cur = L;
    size_t i = 0;
    while (cur < R) {
        int best_r = cur;
        while (i < ivs.size() && ivs[i].first <= cur) {
            best_r = std::max(best_r, ivs[i].second);
            ++i;
        }
        if (best_r == cur) return -1;
        cur = best_r;
        ++cnt;
    }
    return cnt;
}

int main() {
    assert(max_disjoint_intervals({{1, 4}, {2, 3}, {3, 5}, {4, 6}}) == 2); // {2,3}, {3,5}
    assert(min_intervals_to_cover(0, 10, {{0, 3}, {2, 6}, {5, 10}, {1, 4}}) == 3);
    assert(min_intervals_to_cover(0, 10, {{0, 3}, {5, 10}}) == -1);

    std::cout << "interval_greedy tests passed\n";
    return 0;
}
