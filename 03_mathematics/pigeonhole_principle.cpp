/*
    Algorithm: Pigeonhole Principle (Zero-Sum Subarray Modulo N)

    Description:
    Given N integers, there ALWAYS exists a non-empty contiguous subarray whose
    sum is divisible by N (by Pigeonhole Principle on the N+1 prefix sums mod N).

    When to Use:
    - Existence proofs, guaranteed subarray mod N, birthday-paradox style bounds.

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Normalize negative prefix sums modulo N: `((sum % N) + N) % N`.
    - Prefix sum 0 at index 0 handles subarrays starting at index 0.

    Related: 03_mathematics/inclusion_exclusion.cpp
*/

#include <cassert>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

// Returns 0-based inclusive range [l, r] whose sum is divisible by n
std::pair<int, int> find_divisible_subarray(const std::vector<long long>& a) {
    int n = static_cast<int>(a.size());
    assert(n > 0);
    std::vector<int> first_seen(n, -1);
    first_seen[0] = 0; // prefix length 0
    long long pref = 0;
    for (int i = 0; i < n; ++i) {
        pref = ((pref + a[i]) % n + n) % n;
        if (first_seen[pref] != -1) {
            return {first_seen[pref], i};
        }
        first_seen[pref] = i + 1;
    }
    return {-1, -1}; // unreachable by Pigeonhole Principle
}

int main() {
    std::vector<long long> a = {4, 7, -2, 9, 1};
    auto [l, r] = find_divisible_subarray(a);
    assert(l >= 0 && l <= r);
    long long s = 0;
    for (int i = l; i <= r; ++i) s += a[i];
    assert(s % static_cast<long long>(a.size()) == 0);

    std::cout << "pigeonhole_principle tests passed\n";
    return 0;
}
