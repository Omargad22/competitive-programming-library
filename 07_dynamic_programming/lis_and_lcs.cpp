/*
    Algorithm: LIS (O(N log N) with Reconstruction), LCS, Edit Distance, Longest Common Substring

    Description:
    1. Longest Increasing Subsequence (LIS) in O(N log N) using patience sorting +
       parent pointers to reconstruct the actual subsequence.
    2. Longest Common Subsequence (LCS) in O(N * M).
    3. Levenshtein Edit Distance in O(N * M).
    4. Longest Common Substring in O(N * M).

    When to Use:
    - Sequence alignment, diffing, order-preserving subsequences.

    Time Complexity: O(N log N) for LIS; O(N * M) for LCS / Edit Distance / LCSubstring.
    Space Complexity: O(N) for LIS; O(M) or O(N * M) for 2-string DPs.

    Edge Cases & Notes:
    - For strictly increasing LIS, use `std::lower_bound`.
    - For non-decreasing (weakly increasing) LNDS, use `std::upper_bound`.

    Related: 08_string_algorithms/suffix_automaton.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

std::vector<int> lis_reconstruct(const std::vector<int>& a) {
    int n = static_cast<int>(a.size());
    if (n == 0) return {};
    std::vector<int> tails_val, tails_idx, parent(n, -1);
    for (int i = 0; i < n; ++i) {
        auto it = std::lower_bound(tails_val.begin(), tails_val.end(), a[i]);
        int pos = static_cast<int>(it - tails_val.begin());
        if (it == tails_val.end()) {
            tails_val.push_back(a[i]);
            tails_idx.push_back(i);
        } else {
            *it = a[i];
            tails_idx[pos] = i;
        }
        if (pos > 0) parent[i] = tails_idx[pos - 1];
    }
    std::vector<int> res;
    for (int cur = tails_idx.back(); cur != -1; cur = parent[cur]) {
        res.push_back(a[cur]);
    }
    std::reverse(res.begin(), res.end());
    return res;
}

int lcs_length(const std::string& a, const std::string& b) {
    int n = static_cast<int>(a.size()), m = static_cast<int>(b.size());
    std::vector<int> dp(m + 1, 0), ndp(m + 1, 0);
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) ndp[j] = dp[j - 1] + 1;
            else ndp[j] = std::max(dp[j], ndp[j - 1]);
        }
        std::swap(dp, ndp);
    }
    return dp[m];
}

int edit_distance(const std::string& a, const std::string& b) {
    int n = static_cast<int>(a.size()), m = static_cast<int>(b.size());
    std::vector<int> dp(m + 1), ndp(m + 1);
    for (int j = 0; j <= m; ++j) dp[j] = j;
    for (int i = 1; i <= n; ++i) {
        ndp[0] = i;
        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) ndp[j] = dp[j - 1];
            else ndp[j] = 1 + std::min({dp[j], ndp[j - 1], dp[j - 1]});
        }
        std::swap(dp, ndp);
    }
    return dp[m];
}

int longest_common_substring(const std::string& a, const std::string& b) {
    int n = static_cast<int>(a.size()), m = static_cast<int>(b.size());
    std::vector<int> dp(m + 1, 0);
    int best = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = m; j >= 1; --j) {
            if (a[i - 1] == b[j - 1]) {
                dp[j] = dp[j - 1] + 1;
                best = std::max(best, dp[j]);
            } else {
                dp[j] = 0;
            }
        }
    }
    return best;
}

int main() {
    auto seq = lis_reconstruct({10, 9, 2, 5, 3, 7, 101, 18});
    assert(seq.size() == 4);
    for (size_t i = 1; i < seq.size(); ++i) assert(seq[i - 1] < seq[i]);

    assert(lcs_length("abcde", "ace") == 3);
    assert(edit_distance("kitten", "sitting") == 3);
    assert(longest_common_substring("abcdef", "zcdemf") == 3); // "cde"

    std::cout << "lis_and_lcs tests passed\n";
    return 0;
}
