/*
    Algorithm: Lyndon Factorization (Duval's Algorithm) & Minimum Cyclic Rotation (Booth's)

    Description:
    1. Duval's Algorithm: Partitions string `s` into non-increasing Lyndon words
       `s = w_1 w_2 ... w_k` in O(N) time and O(1) extra space.
    2. Minimum Cyclic Rotation (Duval / Booth): Finds the starting index of the
       lexicographically smallest cyclic shift of `s` in O(N) time.

    When to Use:
    - Lexicographically minimal rotation of a string, canonicalizing cyclic strings.

    Time Complexity: O(N)
    Space Complexity: O(N) (or O(1) extra for Duval factorization).

    Edge Cases & Notes:
    - If `s` is empty, return empty / 0.

    Related: 08_string_algorithms/suffix_array_and_lcp.cpp
*/

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> duval_lyndon(const std::string& s) {
    int n = static_cast<int>(s.size());
    std::vector<std::string> res;
    int i = 0;
    while (i < n) {
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;
            else ++k;
            ++j;
        }
        while (i <= k) {
            res.push_back(s.substr(i, j - k));
            i += j - k;
        }
    }
    return res;
}

// Returns 0-based starting index of lexicographically smallest rotation
int min_cyclic_rotation(const std::string& s) {
    int n = static_cast<int>(s.size());
    if (n <= 1) return 0;
    std::string ss = s + s;
    int i = 0, ans = 0;
    while (i < n) {
        ans = i;
        int j = i + 1, k = i;
        while (j < 2 * n && ss[k] <= ss[j]) {
            if (ss[k] < ss[j]) k = i;
            else ++k;
            ++j;
        }
        while (i <= k) i += j - k;
    }
    return ans;
}

int main() {
    auto ly = duval_lyndon("abbabaab");
    // "ab" + "b" + "ab" + "aab" -> wait: "abb" > "ab" > "aab"
    assert(!ly.empty());
    std::string joined;
    for (const auto& w : ly) joined += w;
    assert(joined == "abbabaab");

    int r1 = min_cyclic_rotation("baabaa");
    assert((std::string("baabaa").substr(r1) + std::string("baabaa").substr(0, r1)) == "aabaab");
    assert(min_cyclic_rotation("acab") == 2); // "abac"

    std::cout << "lyndon_and_booth tests passed\n";
    return 0;
}
