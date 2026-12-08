/*
    Algorithm: GCD and LCM (Euclidean Algorithm)

    Description:
    Computes the Greatest Common Divisor (GCD) and Least Common Multiple (LCM)
    of two integers using the Euclidean algorithm.

    When to Use:
    - Simplifying fractions, checking coprimality, Diophantine equations, LCM queries.

    Time Complexity: O(log(min(a, b)))
    Space Complexity: O(1)

    Edge Cases & Notes:
    - gcd(0, 0) = 0, gcd(a, 0) = |a|.
    - Always compute lcm(a, b) as `(a / gcd(a, b)) * b` to avoid intermediate overflow!
    - C++17 provides `std::gcd` and `std::lcm` in `<numeric>`.

    Related: 03_mathematics/extended_euclidean.cpp
*/

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <numeric>

long long gcd_ll(long long a, long long b) {
    a = std::llabs(a);
    b = std::llabs(b);
    while (b != 0) {
        a %= b;
        std::swap(a, b);
    }
    return a;
}

long long lcm_ll(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    return (std::llabs(a) / gcd_ll(a, b)) * std::llabs(b);
}

int main() {
    assert(gcd_ll(48, 18) == 6);
    assert(gcd_ll(-48, 18) == 6);
    assert(gcd_ll(0, 7) == 7);
    assert(gcd_ll(0, 0) == 0);

    assert(lcm_ll(12, 18) == 36);
    assert(lcm_ll(0, 5) == 0);
    assert(std::gcd(48LL, 18LL) == 6);
    assert(std::lcm(12LL, 18LL) == 36);

    std::cout << "gcd_lcm tests passed\n";
    return 0;
}
