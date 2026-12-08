/*
    Topic: std::unique and Erase-Remove Idiom

    Description:
    Removing consecutive duplicates (`std::unique`) and removing elements matching
    a value/predicate (`std::remove` / `std::remove_if`) followed by `erase`.

    When to Use:
    - Deduplicating a sorted vector in O(N).
    - Filtering elements in-place without allocating a new vector.

    Time Complexity: O(N).
    Space Complexity: O(1).

    Edge Cases & Notes:
    - `std::unique` only removes CONSECUTIVE duplicates; sort first to deduplicate globally.
    - `std::unique` and `std::remove` do NOT shrink the vector; you MUST call `v.erase(it, v.end())`.

    Related: 02_stl/coordinate_compression.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v = {4, 2, 4, 1, 2, 3, 1};
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    assert((v == std::vector<int>{1, 2, 3, 4}));

    // Erase-remove_if: remove even numbers
    v.erase(std::remove_if(v.begin(), v.end(), [](int x) { return x % 2 == 0; }), v.end());
    assert((v == std::vector<int>{1, 3}));

    std::cout << "unique_and_erase tests passed\n";
    return 0;
}
