/*
    Algorithm: DP on Strings & DP with Probability

    Description:
    1. DP on Strings: Longest Palindromic Subsequence (O(N^2)).
    2. DP with Probability: Expected number of coin flips to get K consecutive heads,
       and probability of getting >= K heads in N biased coin flips.

    When to Use:
    - Palindrome subsequence/partitioning, Markov chain DP without cycles.

    Time Complexity: O(N^2) for LPS and N-coin probability DP.
    Space Complexity: O(N^2) / O(N).

    Edge Cases & Notes:
    - For probability DP with cycles (e.g. random walk on graph), use Gaussian
      Elimination instead of simple topological DP.

    Related: 03_mathematics/probability_and_expected_value.cpp
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

int longest_palindromic_subseq(const std::string& s) {
    int n = static_cast<int>(s.size());
    if (n == 0) return 0;
    std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));
    for (int i = n - 1; i >= 0; --i) {
        dp[i][i] = 1;
        for (int j = i + 1; j < n; ++j) {
            if (s[i] == s[j]) dp[i][j] = dp[i + 1][j - 1] + 2;
            else dp[i][j] = std::max(dp[i + 1][j], dp[i][j - 1]);
        }
    }
    return dp[0][n - 1];
}

// Probability of getting >= k heads in n independent flips with head prob p
double prob_at_least_k_heads(int n, int k, double p) {
    std::vector<double> dp(n + 1, 0.0);
    dp[0] = 1.0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j >= 0; --j) {
            dp[j] = dp[j] * (1.0 - p) + (j > 0 ? dp[j - 1] * p : 0.0);
        }
    }
    double ans = 0.0;
    for (int j = k; j <= n; ++j) ans += dp[j];
    return ans;
}

int main() {
    assert(longest_palindromic_subseq("bbbab") == 4); // "bbbb"
    assert(std::abs(prob_at_least_k_heads(2, 1, 0.5) - 0.75) < 1e-9);

    std::cout << "string_and_probability_dp tests passed\n";
    return 0;
}
