/*
    Algorithm: Chinese Remainder Theorem (General CRT, Non-Coprime Supported)

    Description:
    Solves a system of congruences: x == r_i (mod m_i) for i = 0..k-1.
    Returns {r, M} such that x == r (mod M) is the unique solution mod lcm(m_i),
    or {0, -1} if no solution exists.

    When to Use:
    - Combining remainders modulo different (even non-coprime) moduli.
    - Computing nCr mod composite M (via prime power factorization + CRT).

    Time Complexity: O(k * log(lcm(m_i)))
    Space Complexity: O(1)

    Edge Cases & Notes:
    - Uses `__int128` during intermediate steps to prevent 64-bit overflow when
      multiplying `k * m1`.
    - Handles m_i = 1 and negative remainders r_i cleanly.

    Related: 03_mathematics/extended_euclidean.cpp
*/

#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

long long ext_gcd_crt(long long a, long long b, long long& x, long long& y) {
    long long x0 = 1, y0 = 0, x1 = 0, y1 = 1;
    while (b != 0) {
        long long q = a / b;
        a -= q * b; std::swap(a, b);
        x0 -= q * x1; std::swap(x0, x1);
        y0 -= q * y1; std::swap(y0, y1);
    }
    x = x0;
    y = y0;
    return a;
}

// Returns {remainder, modulus}, or {0, -1} if inconsistent
std::pair<long long, long long> crt(const std::vector<long long>& r,
                                    const std::vector<long long>& m) {
    assert(r.size() == m.size());
    long long r0 = 0, m0 = 1;
    for (size_t i = 0; i < r.size(); ++i) {
        long long r1 = (r[i] % m[i] + m[i]) % m[i];
        long long m1 = m[i];
        long long p, q;
        long long g = ext_gcd_crt(m0, m1, p, q);
        if ((r1 - r0) % g != 0) return {0, -1};

        long long lcm_mod = (m0 / g) * m1;
        long long diff = (r1 - r0) / g;
        long long step = static_cast<long long>((__int128)diff * p % (m1 / g));
        r0 = static_cast<long long>((r0 + (__int128)step * m0) % lcm_mod);
        if (r0 < 0) r0 += lcm_mod;
        m0 = lcm_mod;
    }
    return {r0, m0};
}

int main() {
    // x == 2 (mod 3), x == 3 (mod 5), x == 2 (mod 7) => x == 23 (mod 105)
    auto [r1, m1] = crt({2, 3, 2}, {3, 5, 7});
    assert(m1 == 105 && r1 == 23);

    // Non-coprime consistent: x == 3 (mod 6), x == 5 (mod 8) => x == 21 (mod 24)
    auto [r2, m2] = crt({3, 5}, {6, 8});
    assert(m2 == 24 && r2 == 21);

    // Inconsistent: x == 1 (mod 4), x == 2 (mod 6)
    auto [r3, m3] = crt({1, 2}, {4, 6});
    assert(m3 == -1);

    std::cout << "chinese_remainder_theorem tests passed\n";
    return 0;
}
