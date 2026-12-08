/*
    Topic: Bitmask Basics

    Description:
    Representing subsets of {0, ..., n-1} as integers in [0, 2^n - 1],
    set operations (union, intersection, complement, difference), and iterating
    over set bits in O(popcount).

    When to Use:
    - Subset brute force for n <= 20.
    - Bitmask DP for n <= 20.

    Time Complexity: O(2^n) to iterate all masks, O(popcount(mask)) to iterate set bits.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Use `1ULL << n` when `n >= 31` to avoid 32-bit signed overflow.
    - `for (int m = mask; m > 0; m &= m - 1)` iterates only set bits via `__builtin_ctz(m)`.

    Related: 01_cpp_fundamentals/bit_manipulation.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    int n = 4;
    int all = (1 << n) - 1;
    int A = (1 << 0) | (1 << 2); // {0, 2}
    int B = (1 << 1) | (1 << 2); // {1, 2}

    assert((A | B) == ((1 << 0) | (1 << 1) | (1 << 2))); // union
    assert((A & B) == (1 << 2));                         // intersection
    assert((A & ~B) == (1 << 0));                        // difference A \ B
    assert((all ^ A) == ((1 << 1) | (1 << 3)));          // complement

    // Iterate set bits of A in O(popcount(A))
    std::vector<int> elems;
    for (int m = A; m > 0; m &= (m - 1)) {
        elems.push_back(__builtin_ctz(m));
    }
    assert((elems == std::vector<int>{0, 2}));

    std::cout << "bitmask_basics tests passed\n";
    return 0;
}
