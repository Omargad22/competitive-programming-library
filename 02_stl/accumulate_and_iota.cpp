/*
    Topic: std::accumulate, std::partial_sum, std::iota

    Description:
    Numeric STL helpers from <numeric>:
    - std::iota: fills range with sequentially increasing values.
    - std::accumulate: folds range with sum or custom binary op.
    - std::partial_sum: computes prefix sums in O(N).

    When to Use:
    - Initializing permutation indices `0..N-1` (`iota`).
    - Computing array sums or prefix sums cleanly.

    Time Complexity: O(N).
    Space Complexity: O(1) auxiliary (O(N) for output of partial_sum).

    Edge Cases & Notes:
    - CRITICAL: `std::accumulate(v.begin(), v.end(), 0)` uses `int` as the accumulator!
      If the sum exceeds 2e9, it OVERFLOWS even if assigned to `long long`!
      ALWAYS pass `0LL` as the third argument: `std::accumulate(v.begin(), v.end(), 0LL)`.

    Related: 02_stl/vector_usage.cpp
*/

#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> idx(5);
    std::iota(idx.begin(), idx.end(), 0);
    assert((idx == std::vector<int>{0, 1, 2, 3, 4}));

    std::vector<int> big = {1000000000, 1000000000, 1000000000};
    long long total = std::accumulate(big.begin(), big.end(), 0LL);
    assert(total == 3000000000LL);

    std::vector<int> a = {2, 3, 5, 7};
    std::vector<long long> pref(a.size());
    std::partial_sum(a.begin(), a.end(), pref.begin(), std::plus<long long>());
    assert((pref == std::vector<long long>{2, 5, 10, 17}));

    std::cout << "accumulate_and_iota tests passed\n";
    return 0;
}
