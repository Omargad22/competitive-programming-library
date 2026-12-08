/*
    Algorithm: Fast Doubling Fibonacci

    Description:
    Computes (F(n), F(n+1)) modulo M in O(log n) time using the identities:
      F(2k)   = F(k) * (2*F(k+1) - F(k))
      F(2k+1) = F(k)^2 + F(k+1)^2

    When to Use:
    - Computing F(n) mod M for n up to 10^18 (faster constant factor than 2x2 matrix).

    Time Complexity: O(log n)
    Space Complexity: O(log n) recursion (or O(1) iterative).

    Edge Cases & Notes:
    - F(0) = 0, F(1) = 1.
    - Handle negative subtraction modulo M: `(2 * b - a + mod) % mod`.

    Related: 03_mathematics/matrix_exponentiation.cpp
*/

#include <cassert>
#include <iostream>
#include <utility>

std::pair<long long, long long> fast_fib(long long n, long long mod) {
    if (n == 0) return {0, 1 % mod};
    auto [a, b] = fast_fib(n >> 1, mod);
    long long c = a * ((2 * b % mod - a + mod) % mod) % mod;
    long long d = (a * a % mod + b * b % mod) % mod;
    if (n & 1) return {d, (c + d) % mod};
    return {c, d};
}

int main() {
    const long long MOD = 1000000007LL;
    assert(fast_fib(0, MOD).first == 0);
    assert(fast_fib(1, MOD).first == 1);
    assert(fast_fib(10, MOD).first == 55);
    assert(fast_fib(50, MOD).first == (12586269025LL % MOD));

    std::cout << "fast_fibonacci tests passed\n";
    return 0;
}
