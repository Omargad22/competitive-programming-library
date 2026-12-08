/*
    Algorithm: Wilson's Theorem, Fermat's Little Theorem, and Factorial Mod P

    Description:
    - Fermat's Little Theorem: a^(p-1) == 1 (mod p) for prime p and p \nmid a.
    - Wilson's Theorem: (p - 1)! == -1 (mod p) iff p is prime.
    - Factorial mod p stripping powers of p in O(p log_p n).

    When to Use:
    - Computing n! mod p (without powers of p) when n is huge (10^18) and p is small (<= 10^6).
    - Computing nCr mod p when n >= p.

    Time Complexity: O(p + log_p n) for fact_mod_p.
    Space Complexity: O(p).

    Edge Cases & Notes:
    - For n >= p, n! % p == 0 directly. `fact_mod_p` computes n! with all factors of p removed.

    Related: 03_mathematics/combinatorics_ncr_npr.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

long long mod_pow(long long a, long long e, long long mod) {
    a %= mod;
    long long res = 1;
    while (e > 0) {
        if (e & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        e >>= 1;
    }
    return res;
}

// Computes (n! without factors of p) % p in O(p + log_p n)
long long fact_mod_p(long long n, int p) {
    std::vector<long long> f(p, 1);
    for (int i = 1; i < p; ++i) f[i] = f[i - 1] * i % p;

    long long res = 1;
    while (n > 1) {
        // Wilson's theorem: (p-1)! == -1 (mod p)
        if ((n / p) & 1) res = (p - res) % p;
        res = res * f[n % p] % p;
        n /= p;
    }
    return res;
}

int main() {
    // Wilson's theorem check for prime p = 13
    long long f12 = 1;
    for (int i = 1; i <= 12; ++i) f12 = (f12 * i) % 13;
    assert(f12 == 12); // -1 mod 13

    // Fermat's Little Theorem
    assert(mod_pow(5, 13 - 1, 13) == 1);

    // 7! = 5040 = 5 * 1008; 1008 % 5 = 3
    assert(fact_mod_p(7, 5) == 3);

    std::cout << "wilsons_and_fermats_theorems tests passed\n";
    return 0;
}
