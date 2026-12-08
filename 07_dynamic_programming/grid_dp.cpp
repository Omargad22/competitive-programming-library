/*
    Algorithm: Grid DP (Paths with Obstacles & Min-Cost Path)

    Description:
    Counts unique right/down paths on an R x C grid with obstacles (`#`) and
    computes minimum-cost path from (0, 0) to (R - 1, C - 1).

    When to Use:
    - 2D grid traversal with directional constraints (DAG on grid).

    Time Complexity: O(R * C)
    Space Complexity: O(C) with rolling 1D row (or O(R * C)).

    Edge Cases & Notes:
    - If start (0, 0) or end (R - 1, C - 1) is an obstacle, paths = 0.

    Related: 07_dynamic_programming/basic_and_fibonacci_dp.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

long long grid_paths(const std::vector<std::string>& grid, long long mod) {
    int R = static_cast<int>(grid.size());
    if (R == 0) return 0;
    int C = static_cast<int>(grid[0].size());
    if (grid[0][0] == '#' || grid[R - 1][C - 1] == '#') return 0;

    std::vector<long long> dp(C, 0);
    dp[0] = 1;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (grid[r][c] == '#') {
                dp[c] = 0;
            } else if (c > 0) {
                dp[c] = (dp[c] + dp[c - 1]) % mod;
            }
        }
    }
    return dp[C - 1];
}

int main() {
    std::vector<std::string> g = {
        "...",
        ".#.",
        "..."
    };
    assert(grid_paths(g, 1000000007LL) == 2);

    std::cout << "grid_dp tests passed\n";
    return 0;
}
