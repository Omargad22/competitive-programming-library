/*
    Topic: STL Binary Search (binary_search, lower_bound, upper_bound, equal_range)

    Description:
    Standard binary search functions on sorted random-access ranges:
    - binary_search: existence check (bool)
    - lower_bound: first element >= x
    - upper_bound: first element > x
    - equal_range: pair {lower_bound, upper_bound}

    When to Use:
    - Counting occurrences of x in sorted array: `upper_bound - lower_bound`.
    - Counting elements in [L, R]: `upper_bound(R) - lower_bound(L)`.

    Time Complexity: O(log N) on random-access iterators (vector, array, deque).
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Range MUST be sorted according to the same comparator!
    - For std::set / std::map, ALWAYS use member `s.lower_bound(x)`, NOT `std::lower_bound`.

    Related: 09_searching_and_sorting/binary_and_ternary_search.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> a = {1, 2, 4, 4, 4, 7, 9};

    assert(std::binary_search(a.begin(), a.end(), 4));
    assert(!std::binary_search(a.begin(), a.end(), 5));

    auto lb = std::lower_bound(a.begin(), a.end(), 4);
    auto ub = std::upper_bound(a.begin(), a.end(), 4);
    assert(lb - a.begin() == 2);
    assert(ub - a.begin() == 5);
    assert(ub - lb == 3); // frequency of 4

    // Count elements in [2, 7]
    auto cnt_range = std::upper_bound(a.begin(), a.end(), 7) -
                     std::lower_bound(a.begin(), a.end(), 2);
    assert(cnt_range == 5);

    std::cout << "binary_search_stl tests passed\n";
    return 0;
}
