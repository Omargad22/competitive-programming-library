/*
    Algorithm: Digit DP

    Description:
    Counts integers in [0, N] (or [L, R] via f(R) - f(L - 1)) satisfying a digit-based
    constraint using memoized recursion over `(pos, state, tight, started)`.

    When to Use:
    - Counting numbers in [L, R] (L, R <= 10^18) with given digit sum, no adjacent
      equal digits, or divisibility constraints.

    Time Complexity: O(D * S * 10) where D = number of digits (~19), S = state count.
    Space Complexity: O(D * S).

    Edge Cases & Notes:
    - Only memoize states where `!tight` (and if leading zeros affect state, track `started`),
      so the same DP table can even be reused across queries!
    - Handle `N < 0` returning 0.

    Related: 07_dynamic_programming/basic_and_fibonacci_dp.cpp
*/

#include <cassert>
#include <cstring>
#include <iostream>
#include <string>

// Example: Count numbers in [0, n] with digit sum == target_sum
long long count_digit_sum_upto(long long n, int target_sum) {
    if (n < 0 || target_sum < 0) return 0;
    std::string s = std::to_string(n);
    int len = static_cast<int>(s.size());

    static long long memo[20][180];
    static bool seen[20][180];
    std::memset(seen, 0, sizeof(seen));

    auto dfs = [&](auto&& self, int pos, int sum, bool tight) -> long long {
        if (sum > target_sum) return 0;
        if (pos == len) return sum == target_sum ? 1 : 0;
        if (!tight && seen[pos][sum]) return memo[pos][sum];

        int limit = tight ? (s[pos] - '0') : 9;
        long long res = 0;
        for (int d = 0; d <= limit; ++d) {
            res += self(self, pos + 1, sum + d, tight && (d == limit));
        }
        if (!tight) {
            seen[pos][sum] = true;
            memo[pos][sum] = res;
        }
        return res;
    };

    return dfs(dfs, 0, 0, true);
}

int main() {
    long long brute = 0;
    for (int x = 10; x <= 250; ++x) {
        int tmp = x, s = 0;
        while (tmp) { s += tmp % 10; tmp /= 10; }
        if (s == 7) ++brute;
    }
    long long ans = count_digit_sum_upto(250, 7) - count_digit_sum_upto(9, 7);
    assert(ans == brute);

    std::cout << "digit_dp tests passed\n";
    return 0;
}
