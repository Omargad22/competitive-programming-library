/*
    Topic: next_permutation, prev_permutation, and nth_element

    Description:
    - std::next_permutation: Generates the next lexicographical permutation in-place.
    - std::nth_element: Quickselect algorithm placing the k-th smallest element at
      position k with all smaller elements before it and larger after it.

    When to Use:
    - Brute-forcing all N! permutations (N <= 10).
    - Finding median or k-th order statistic in O(N) average time without full sorting.

    Time Complexity:
    - next_permutation: O(N) worst-case, O(1) amortized across all N! permutations.
    - nth_element: O(N) average.

    Space Complexity: O(1).

    Edge Cases & Notes:
    - Always `std::sort` before iterating all permutations with `do { ... } while (std::next_permutation(...))`.
    - `nth_element` mutates the array; elements before `nth` are NOT sorted relative to each other.

    Related: 02_stl/sorting_algorithms.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> p = {1, 2, 3};
    int count = 0;
    do {
        ++count;
    } while (std::next_permutation(p.begin(), p.end()));
    assert(count == 6);
    assert((p == std::vector<int>{1, 2, 3})); // wraps back to sorted

    std::vector<int> a = {9, 1, 7, 3, 5, 2, 8};
    int k = 3; // 0-indexed 3rd smallest (value 5)
    std::nth_element(a.begin(), a.begin() + k, a.end());
    assert(a[k] == 5);
    for (int i = 0; i < k; ++i) assert(a[i] <= a[k]);
    for (size_t i = k + 1; i < a.size(); ++i) assert(a[i] >= a[k]);

    std::cout << "permutations_and_nth_element tests passed\n";
    return 0;
}
