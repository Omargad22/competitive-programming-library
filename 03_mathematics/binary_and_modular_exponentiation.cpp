/*
    Algorithm: Binary Exponentiation & Modular Exponentiation

    Description:
    Computes a^e and (a^e) % mod in O(log e) multiplications by squaring.
    Includes __int128 modular multiplication for large 64-bit moduli.

    When to Use:
    - Fast integer powers, modular powers, Miller-Rabin primality test.

    Time Complexity: O(log e)
    Space Complexity: O(1)

    Edge Cases & Notes:
    - 0^0 = 1 by convention in combinatorics.
    - When `mod > 2^31`, `(a * b) % mod` overflows 64-bit signed int; use `__int128`
      (available on 64-bit GCC/Clang).
    - Always reduce `a %= mod` first.

    Related: 03_mathematics/modular_arithmetic.cpp
*/

#include <cassert>
#include <cstdint>
#include <iostream>

long long bin_pow(long long a, long long e) {
    long long res = 1;
    while (e > 0) {
        if (e & 1) res *= a;
        a *= a;
        e >>= 1;
    }
    return res;
}

long long mod_pow(long long a, long long e, long long mod) {
    assert(mod > 0);
    if (mod == 1) return 0;
    a = ((a % mod) + mod) % mod;
    long long res = 1;
    while (e > 0) {
        if (e & 1) res = static_cast<long long>((__int128)res * a % mod);
        a = static_cast<long long>((__int128)a * a % mod);
        e >>= 1;
    }
    return res;
}

int main() {
    assert(bin_pow(2, 10) == 1024);
    assert(bin_pow(0, 0) == 1);
    assert(mod_pow(2, 100, 1000000007LL) == 976371285LL);
    assert(mod_pow(1234567890123LL, 456789LL, 1000000000000000003LL) >= 0);
    assert(mod_pow(5, 0, 1) == 0);

    std::cout << "binary_and_modular_exponentiation tests passed\n";
    return 0;
}
