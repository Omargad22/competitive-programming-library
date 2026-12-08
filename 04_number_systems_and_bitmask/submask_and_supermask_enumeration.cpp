/*
    Algorithm: Submask and Supermask Enumeration

    Description:
    1. Enumerating all submasks `s` of a given `mask` in descending order:
       `for (int s = mask; ; s = (s - 1) & mask)`
       Iterating over all masks and all their submasks takes O(3^n) total!
    2. Enumerating all supermasks `s` of `mask` within `n` bits:
       `for (int s = mask; s < (1 << n); s = (s + 1) | mask)`

    When to Use:
    - Subset DP transitions where we split `mask` into `sub` and `mask ^ sub` (n <= 15 => 3^15 = 1.4e7).

    Time Complexity: O(3^n) across all masks and submasks; O(2^popcount(mask)) for one mask.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Remember to break after processing `s == 0` in submask enumeration (otherwise `(0 - 1) & mask == mask` loops forever!).

    Related: 04_number_systems_and_bitmask/sos_dp.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    int mask = 0b1011; // 3 bits set => 2^3 = 8 submasks
    std::vector<int> subs;
    for (int s = mask; ; s = (s - 1) & mask) {
        subs.push_back(s);
        if (s == 0) break;
    }
    assert(subs.size() == 8);
    assert(subs.front() == 0b1011 && subs.back() == 0);

    // Supermasks of 0b101 in 4 bits => 1 bit free => 2^1 = 2 supermasks
    int n = 4, base = 0b1010;
    std::vector<int> sups;
    for (int s = base; s < (1 << n); s = (s + 1) | base) {
        sups.push_back(s);
    }
    // 0b1010 has 2 zero bits => 2^2 = 4 supermasks
    assert(sups.size() == 4);
    assert((sups == std::vector<int>{0b1010, 0b1011, 0b1110, 0b1111}));

    std::cout << "submask_and_supermask_enumeration tests passed\n";
    return 0;
}
