/*
    Topic: std::set and std::multiset

    Description:
    Balanced binary search trees (Red-Black Trees) maintaining sorted unique elements
    (set) or sorted elements with duplicates (multiset).

    When to Use:
    - Dynamic predecessor/successor queries (`lower_bound`, `upper_bound`).
    - Maintaining dynamic min/max with arbitrary deletions.

    Time Complexity: O(log N) per insert, erase, find, lower_bound.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - CRITICAL: NEVER use `std::lower_bound(s.begin(), s.end(), x)` on a set/multiset!
      That takes O(N) because set iterators are bidirectional, not random-access.
      ALWAYS use the member function `s.lower_bound(x)` which is O(log N).
    - CRITICAL: In `std::multiset`, `ms.erase(val)` erases ALL occurrences of `val`!
      To erase ONE occurrence: `auto it = ms.find(val); if (it != ms.end()) ms.erase(it);`.
    - `ms.count(val)` is O(log N + occurrences), not O(log N).

    Related: 02_stl/pbds_ordered_set.cpp
*/

#include <cassert>
#include <iostream>
#include <set>

int main() {
    std::set<int> s = {10, 20, 30, 40};
    auto it = s.lower_bound(25);
    assert(it != s.end() && *it == 30);

    // Predecessor of 25 (< 25)
    assert(it != s.begin() && *std::prev(it) == 20);

    // Multiset single-element erase
    std::multiset<int> ms = {5, 5, 5, 10};
    auto mit = ms.find(5);
    if (mit != ms.end()) ms.erase(mit);
    assert(ms.count(5) == 2);

    // Erase all 5s
    ms.erase(5);
    assert(ms.size() == 1 && *ms.begin() == 10);

    std::cout << "set_and_multiset tests passed\n";
    return 0;
}
