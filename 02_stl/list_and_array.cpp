/*
    Topic: std::list and std::array

    Description:
    - std::list: Doubly-linked list with O(1) splice and O(1) iterator-based erase.
    - std::array: Fixed-size stack-allocated array with zero overhead over C arrays.

    When to Use:
    - std::list: LRU cache, O(1) middle insertion/deletion with stored iterators,
      O(1) list concatenation (`splice`).
    - std::array: Fixed small dimensions (e.g., `array<int, 3>`, `array<long long, 26>`),
      usable as `std::map` keys or in `std::vector<std::array<int, 3>>`.

    Time Complexity:
    - std::list: O(1) insert/erase/splice with iterator, O(N) random access.
    - std::array: O(1) random access.

    Space Complexity: O(N).

    Edge Cases & Notes:
    - Prefer `std::array<int, 3>` over `std::tuple<int, int, int>` when elements share
      the same type (cleaner indexing `a[0], a[1], a[2]`).

    Related: 02_stl/vector_usage.cpp
*/

#include <array>
#include <cassert>
#include <iostream>
#include <list>
#include <vector>

int main() {
    std::list<int> l1 = {1, 2, 3};
    std::list<int> l2 = {10, 20};
    auto it = std::next(l1.begin()); // points to 2
    // Splice l2 into l1 before `it` in O(1)
    l1.splice(it, l2);
    assert(l2.empty());
    assert((std::vector<int>(l1.begin(), l1.end()) == std::vector<int>{1, 10, 20, 2, 3}));

    std::array<int, 3> pt = {4, 5, 6};
    assert(pt.size() == 3 && pt[2] == 6);

    std::cout << "list_and_array tests passed\n";
    return 0;
}
