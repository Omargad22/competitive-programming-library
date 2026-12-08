/*
    Algorithm: Modular Inverse (Fermat, Extended GCD, and O(N) Batch Inverse)

    Description:
    Three methods to compute modular multiplicative inverse of a modulo m:
    1. Fermat's Little Theorem: a^(p-2) mod p (when p is prime).
    2. Extended Euclidean Algorithm: works for ANY m with gcd(a, m) == 1.
    3. Linear-time batch inverse of 1..N mod p: inv[i] = (p - p/i) * inv[p % i] % p.

    When to Use:
    - Single inverse mod prime -> Fermat.
    - Single inverse mod composite -> Extended GCD.
    - Precomputing 1..N inverses -> O(N) batch inverse.

    Time Complexity:
    - Fermat / ExtGCD: O(log m)
    - Batch 1..N: O(N)

    Space Complexity: O(1) single, O(N) batch.

    Edge Cases & Notes:
    - Inverse of `a` mod `m` exists iff `gcd(a, m) == 1`.
    - Never compute inverse of 0.

    Related: 03_mathematics/extended_euclidean.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

long long mod_pow(long long a, long long e, long long mod) {
    a = (a % mod + mod) % mod;
    long long res = 1;
    while (e > 0) {
        if (e & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        e >>= 1;
    }
    return res;
}

long long mod_inv_prime(long long a, long long p) {
    assert(a % p != 0);
    return mod_pow(a, p - 2, p);
}

// Works for any m > 1 with gcd(a, m) == 1; returns -1 if inverse doesn't exist
long long mod_inv_general(long long a, long long m) {
    long long b = m, x0 = 1, x1 = 0;
    a = (a % m + m) % m;
    while (b != 0) {
        long long q = a / b;
        a -= q * b; std::swap(a, b);
        x0 -= q * x1; std::swap(x0, x1);
    }
    if (a != 1) return -1;
    if (x0 < 0) x0 += m;
    return x0;
}

// Precompute inv[1..n] mod prime p in O(n)
std::vector<long long> batch_mod_inv(int n, long long p) {
    std::vector<long long> inv(n + 1, 0);
    if (n >= 1) inv[1] = 1;
    for (int i = 2; i <= n; ++i) {
        inv[i] = p - (p / i) * inv[p % i] % p;
    }
    return inv;
}

int main() {
    const long long MOD = 1000000007LL;
    assert((3LL * mod_inv_prime(3, MOD)) % MOD == 1);
    assert((7LL * mod_inv_general(7, 26)) % 26 == 1);
    assert(mod_inv_general(6, 9) == -1);

    auto inv = batch_mod_inv(100, MOD);
    for (int i = 1; i <= 100; ++i) {
        assert((i * inv[i]) % MOD == 1);
    }

    std::cout << "modular_inverse tests passed\n";
    return 0;
}
