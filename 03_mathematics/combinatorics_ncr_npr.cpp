/*
    Algorithm: Combinatorics (nCr, nPr, Stars & Bars, Lucas' Theorem)

    Description:
    Precomputes factorials and inverse factorials modulo a prime P in O(N),
    enabling O(1) nCr(n, r) and nPr(n, r) queries. Also includes Lucas' Theorem
    for large n, r with small prime P.

    When to Use:
    - Counting problems modulo 10^9 + 7 or 998244353 with N <= 10^7.
    - Lucas' Theorem when n <= 10^18 and prime P <= 10^6.

    Time Complexity: O(N + log P) precomputation, O(1) per nCr/nPr query.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Returns 0 if r < 0 or r > n.
    - N must be < MOD so all 1..N are invertible modulo MOD.

    Related: 03_mathematics/pascal_triangle_and_catalan.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

struct Comb {
    int n;
    long long mod;
    std::vector<long long> fact, inv_fact;

    static long long mod_pow(long long a, long long e, long long m) {
        a %= m;
        long long res = 1;
        while (e > 0) {
            if (e & 1) res = res * a % m;
            a = a * a % m;
            e >>= 1;
        }
        return res;
    }

    Comb(int max_n, long long p) : n(max_n), mod(p), fact(max_n + 1, 1), inv_fact(max_n + 1, 1) {
        for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i % mod;
        inv_fact[n] = mod_pow(fact[n], mod - 2, mod);
        for (int i = n - 1; i >= 0; --i) inv_fact[i] = inv_fact[i + 1] * (i + 1) % mod;
    }

    long long nCr(int N, int R) const {
        if (R < 0 || R > N) return 0;
        return fact[N] * inv_fact[R] % mod * inv_fact[N - R] % mod;
    }

    long long nPr(int N, int R) const {
        if (R < 0 || R > N) return 0;
        return fact[N] * inv_fact[N - R] % mod;
    }

    // Number of ways to put k indistinguishable balls into n distinguishable bins
    long long stars_and_bars(int balls, int bins) const {
        if (bins <= 0 || balls < 0) return 0;
        return nCr(balls + bins - 1, bins - 1);
    }

    long long lucas(long long N, long long R) const {
        if (R < 0 || R > N) return 0;
        long long res = 1;
        while (N > 0 || R > 0) {
            res = res * nCr(static_cast<int>(N % mod), static_cast<int>(R % mod)) % mod;
            N /= mod;
            R /= mod;
        }
        return res;
    }
};

int main() {
    Comb C(100, 1000000007LL);
    assert(C.nCr(5, 2) == 10);
    assert(C.nCr(5, 6) == 0);
    assert(C.nPr(5, 2) == 20);
    assert(C.stars_and_bars(3, 3) == 10);

    Comb C_small(10, 5);
    assert(C_small.lucas(10, 3) == (120 % 5));

    std::cout << "combinatorics_ncr_npr tests passed\n";
    return 0;
}
