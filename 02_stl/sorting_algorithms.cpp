/*
    Topic: STL Sorting Algorithms

    Description:
    std::sort (Introsort), std::stable_sort (Merge Sort), std::partial_sort,
    and std::is_sorted.

    When to Use:
    - std::sort: Default O(N log N) worst-case sort.
    - std::stable_sort: When relative order of equal elements must be preserved.
    - std::partial_sort: When only the top K smallest elements are needed in sorted order.

    Time Complexity:
    - sort / stable_sort: O(N log N)
    - partial_sort(begin, begin + K, end): O(N log K)

    Space Complexity: O(log N) for sort; O(N) for stable_sort.

    Edge Cases & Notes:
    - Never violate strict weak ordering in custom comparators.
    - std::sort is NOT stable; use std::stable_sort if tie-breaking by original index matters.

    Related: 01_cpp_fundamentals/custom_comparators.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::vector<int> a = {5, 2, 9, 1, 5, 6};
    std::sort(a.begin(), a.end());
    assert(std::is_sorted(a.begin(), a.end()));
    assert((a == std::vector<int>{1, 2, 5, 5, 6, 9}));

    // stable_sort preserves relative order of ties
    std::vector<std::pair<int, int>> b = {{2, 1}, {1, 1}, {2, 2}, {1, 2}};
    std::stable_sort(b.begin(), b.end(), [](const auto& x, const auto& y) {
        return x.first < y.first;
    });
    assert(b[0].second == 1 && b[1].second == 2);
    assert(b[2].second == 1 && b[3].second == 2);

    // partial_sort: smallest 3 elements in sorted order
    std::vector<int> c = {9, 4, 7, 1, 3, 8, 2};
    std::partial_sort(c.begin(), c.begin() + 3, c.end());
    assert(c[0] == 1 && c[1] == 2 && c[2] == 3);

    std::cout << "sorting_algorithms tests passed\n";
    return 0;
}
