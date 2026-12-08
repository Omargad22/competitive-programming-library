/*
    Topic: XOR Tricks

    Description:
    Useful XOR properties in competitive programming:
    - xor_1_to_n(n): computes 1 ^ 2 ^ ... ^ n in O(1).
    - Range XOR [L, R]: xor_1_to_n(R) ^ xor_1_to_n(L - 1).
    - Finding the two unique elements when every other element appears twice.

    When to Use:
    - Bitwise parity problems, Nim game, O(1) space duplicate/missing element problems.

    Time Complexity: O(1) for xor_1_to_n, O(N) for two_uniques.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - xor_1_to_n(0) = 0; pattern repeats every 4: n, 1, n+1, 0.

    Related: 04_number_systems_and_bitmask/xor_basis.cpp
*/

#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

long long xor_1_to_n(long long n) {
    if (n < 0) return 0;
    switch (n & 3) {
        case 0: return n;
        case 1: return 1;
        case 2: return n + 1;
        default: return 0;
    }
}

std::pair<int, int> find_two_unique(const std::vector<int>& a) {
    int xr = 0;
    for (int x : a) xr ^= x;
    int low_bit = xr & -xr;
    int u = 0, v = 0;
    for (int x : a) {
        if (x & low_bit) u ^= x;
        else v ^= x;
    }
    if (u > v) std::swap(u, v);
    return {u, v};
}

int main() {
    long long acc = 0;
    for (int i = 0; i <= 50; ++i) {
        acc ^= i;
        assert(xor_1_to_n(i) == acc);
    }

    auto [u, v] = find_two_unique({4, 1, 2, 1, 2, 9});
    assert(u == 4 && v == 9);

    std::cout << "xor_tricks tests passed\n";
    return 0;
}
