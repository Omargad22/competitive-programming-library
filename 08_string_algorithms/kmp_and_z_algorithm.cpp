/*
    Algorithm: Prefix Function (KMP) & Z-Algorithm

    Description:
    1. Prefix Function `pi[i]`: length of the longest proper prefix of `s[0..i]`
       that is also a suffix of `s[0..i]`.
    2. Z-Algorithm `z[i]`: length of the longest common prefix between `s` and `s[i..]`.
    Both run in O(N) and solve exact pattern matching (`pattern + "#" + text`).

    When to Use:
    - Exact string matching, finding string periods (`n - pi[n-1]` if `n % (n - pi[n-1]) == 0`),
      prefix/suffix border analysis.

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Choose separator `#` not appearing in pattern or text (or use `pi` automaton).
    - `z[0]` is 0 by convention here (sometimes N).

    Related: 08_string_algorithms/aho_corasick.cpp
*/

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

std::vector<int> prefix_function(const std::string& s) {
    int n = static_cast<int>(s.size());
    std::vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

std::vector<int> z_algorithm(const std::string& s) {
    int n = static_cast<int>(s.size());
    std::vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r) z[i] = std::min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

std::vector<int> kmp_find_all(const std::string& text, const std::string& pat) {
    if (pat.empty()) return {};
    auto pi = prefix_function(pat);
    std::vector<int> occ;
    int j = 0;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        while (j > 0 && text[i] != pat[j]) j = pi[j - 1];
        if (text[i] == pat[j]) ++j;
        if (j == static_cast<int>(pat.size())) {
            occ.push_back(i - j + 1);
            j = pi[j - 1];
        }
    }
    return occ;
}

int main() {
    assert((prefix_function("aabaaab") == std::vector<int>{0, 1, 0, 1, 2, 2, 3}));
    assert((z_algorithm("abacaba") == std::vector<int>{0, 0, 1, 0, 3, 0, 1}));
    assert((kmp_find_all("ababcabcabababd", "ababd") == std::vector<int>{10}));
    assert((kmp_find_all("aaaaa", "aa") == std::vector<int>{0, 1, 2, 3}));

    std::cout << "kmp_and_z_algorithm tests passed\n";
    return 0;
}
