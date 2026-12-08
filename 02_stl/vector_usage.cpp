/*
    Topic: std::vector

    Description:
    Dynamic contiguous array in C++ STL: initialization, reserve(), emplace_back(),
    2D vectors, and memory management.

    When to Use:
    - Default sequence container in 95% of CP problems (cache-friendly, O(1) random access).

    Time Complexity:
    - Access: O(1)
    - push_back / emplace_back: O(1) amortized
    - insert / erase in middle: O(N)

    Space Complexity: O(N)

    Edge Cases & Notes:
    - Avoid `vector<vector<int>>` of size 10^6 x 1 if memory/cache matters; flatten or
      use CSR/array of vectors when possible.
    - `vector<bool>` is a bit-packed specialization (not a real container of bool&);
      prefer `vector<uint8_t>` or `std::bitset` when speed or references are needed.
    - Resizing/pushing invalidates iterators and pointers to elements.

    Related: 02_stl/unique_and_erase.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v;
    v.reserve(100);
    for (int i = 0; i < 10; ++i) v.push_back(i * i);
    assert(v.size() == 10 && v.capacity() >= 100);

    // 2D grid initialization: R x C filled with -1
    int R = 3, C = 4;
    std::vector<std::vector<int>> grid(R, std::vector<int>(C, -1));
    grid[1][2] = 42;
    assert(grid[1][2] == 42 && grid[0][0] == -1);

    // O(1) unordered erase by swapping with back
    std::vector<int> a = {10, 20, 30, 40};
    std::swap(a[1], a.back());
    a.pop_back();
    assert(a.size() == 3 && a[1] == 40);

    std::cout << "vector_usage tests passed\n";
    return 0;
}
