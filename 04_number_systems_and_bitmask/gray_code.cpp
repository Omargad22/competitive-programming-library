/*
    Algorithm: Gray Code & Inverse Gray Code

    Description:
    Gray code orders 0 .. 2^n - 1 such that any two consecutive numbers (and wraparound)
    differ by exactly 1 bit:
      gray(i) = i ^ (i >> 1)
    Inverse Gray code recovers i from gray(i) in O(log(bits)) via prefix XOR.

    When to Use:
    - Generating all subsets while flipping only 1 element per step (O(1) incremental update).
    - Towers of Hanoi / Hamiltonian cycle on hypercube Q_n.

    Time Complexity: O(1) for gray(i), O(log W) for inverse.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Use `uint64_t` for n > 30.

    Related: 04_number_systems_and_bitmask/bitmask_basics.cpp
*/

#include <cassert>
#include <cstdint>
#include <iostream>

uint64_t to_gray(uint64_t n) {
    return n ^ (n >> 1);
}

uint64_t from_gray(uint64_t g) {
    uint64_t n = 0;
    for (; g; g >>= 1) n ^= g;
    return n;
}

int main() {
    int bits = 4;
    int lim = 1 << bits;
    for (int i = 0; i < lim; ++i) {
        uint64_t g1 = to_gray(i);
        uint64_t g2 = to_gray((i + 1) % lim);
        assert(__builtin_popcountll(g1 ^ g2) == 1);
        assert(from_gray(g1) == static_cast<uint64_t>(i));
    }

    std::cout << "gray_code tests passed\n";
    return 0;
}
