/*
    Algorithm: Basic DP & Fibonacci DP (Memoization vs Tabulation & Rolling Array)

    Description:
    Demonstrates top-down memoization, bottom-up tabulation, and O(1) space
    rolling-array optimization on Fibonacci / Climbing Stairs / House Robber.

    When to Use:
    - Linear 1D recurrence DP where state `i` depends only on `i-1, ..., i-k`.

    Time Complexity: O(N)
    Space Complexity: O(1) with rolling variables, O(N) with table.

    Edge Cases & Notes:
    - Handle N = 0 and N = 1 base cases explicitly.

    Related: 03_mathematics/fast_fibonacci.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

long long fib_dp(int n) {
    if (n <= 1) return n;
    long long prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; ++i) {
        long long cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

// Max sum of non-adjacent elements
long long house_robber(const std::vector<long long>& a) {
    long long take = 0, skip = 0;
    for (long long x : a) {
        long long ntake = skip + x;
        long long nskip = std::max(skip, take);
        take = ntake;
        skip = nskip;
    }
    return std::max(take, skip);
}

int main() {
    assert(fib_dp(0) == 0 && fib_dp(1) == 1 && fib_dp(10) == 55);
    assert(house_robber({2, 7, 9, 3, 1}) == 12); // 2 + 9 + 1

    std::cout << "basic_and_fibonacci_dp tests passed\n";
    return 0;
}
