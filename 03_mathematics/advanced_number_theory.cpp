/*
    Algorithm: Advanced Number Theory (BSGS Discrete Log, Primitive Root, Tonelli-Shanks)

    Description:
    1. Baby-Step Giant-Step (BSGS): Finds smallest x >= 0 such that a^x == b (mod m)
       for coprime a, m in O(sqrt(m)).
    2. Primitive Root modulo prime p: Finds smallest g whose multiplicative order is p - 1.
    3. Tonelli-Shanks: Computes square root modulo prime p (x^2 == n mod p) in O(log^2 p).

    When to Use:
    - Solving a^x == b (mod m), NTT modulus primitive root, quadratic residues mod p.

    Time Complexity:
    - BSGS: O(sqrt(m))
    - Primitive Root: O(g * log(p) * #prime_factors(p-1))
    - Tonelli-Shanks: O(log^2 p)

    Space Complexity: O(sqrt(m)) for BSGS.

    Edge Cases & Notes:
    - BSGS assumes gcd(a, m) == 1 (return 0 if b == 1 % m).
    - Tonelli-Shanks returns -1 if n is not a quadratic residue mod p.

    Related: 03_mathematics/modular_arithmetic.cpp
*/

#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <vector>

long long mod_pow(long long a, long long e, long long mod) {
    a = (a % mod + mod) % mod;
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = static_cast<long long>((__int128)r * a % mod);
        a = static_cast<long long>((__int128)a * a % mod);
        e >>= 1;
    }
    return r;
}

// Finds smallest x >= 0 with a^x == b (mod m), assuming gcd(a, m) == 1. Returns -1 if none.
long long discrete_log(long long a, long long b, long long m) {
    a %= m; b %= m;
    if (m == 1 || b == 1) return 0;
    long long n = static_cast<long long>(std::sqrt(static_cast<double>(m))) + 1;
    std::unordered_map<long long, long long> rhs;
    long long cur = b;
    for (long long q = 0; q <= n; ++q) {
        rhs[cur] = q;
        cur = static_cast<long long>((__int128)cur * a % m);
    }
    long long an = mod_pow(a, n, m);
    cur = 1;
    for (long long p = 1; p <= n; ++p) {
        cur = static_cast<long long>((__int128)cur * an % m);
        auto it = rhs.find(cur);
        if (it != rhs.end()) return p * n - it->second;
    }
    return -1;
}

// Finds smallest primitive root modulo prime p
int primitive_root(int p) {
    if (p == 2) return 1;
    int phi = p - 1, tmp = phi;
    std::vector<int> factors;
    for (int d = 2; d * d <= tmp; ++d) {
        if (tmp % d == 0) {
            factors.push_back(d);
            while (tmp % d == 0) tmp /= d;
        }
    }
    if (tmp > 1) factors.push_back(tmp);

    for (int g = 2; g < p; ++g) {
        bool ok = true;
        for (int f : factors) {
            if (mod_pow(g, phi / f, p) == 1) {
                ok = false;
                break;
            }
        }
        if (ok) return g;
    }
    return -1;
}

// Returns x such that x^2 == n (mod p) for odd prime p, or -1 if none
long long tonelli_shanks(long long n, long long p) {
    n = (n % p + p) % p;
    if (n == 0) return 0;
    if (p == 2) return n;
    if (mod_pow(n, (p - 1) / 2, p) != 1) return -1;
    if (p % 4 == 3) return mod_pow(n, (p + 1) / 4, p);

    long long q = p - 1;
    int s = 0;
    while ((q & 1) == 0) { q >>= 1; ++s; }
    long long z = 2;
    while (mod_pow(z, (p - 1) / 2, p) != p - 1) ++z;

    long long m = s, c = mod_pow(z, q, p);
    long long t = mod_pow(n, q, p), r = mod_pow(n, (q + 1) / 2, p);
    while (t != 1) {
        int i = 1;
        long long tt = t * t % p;
        while (tt != 1) { tt = tt * tt % p; ++i; }
        long long b = mod_pow(c, 1LL << (m - i - 1), p);
        m = i;
        c = b * b % p;
        t = t * c % p;
        r = r * b % p;
    }
    return r;
}

int main() {
    // 2^x == 3 (mod 11) => 2^8 = 256 == 3 (mod 11)
    assert(discrete_log(2, 3, 11) == 8);

    // Primitive root of 998244353 is 3
    assert(primitive_root(998244353) == 3);

    // x^2 == 5 (mod 11) => 4^2 = 16 == 5
    long long r = tonelli_shanks(5, 11);
    assert(r != -1 && (r * r) % 11 == 5);
    assert(tonelli_shanks(2, 11) == -1);

    std::cout << "advanced_number_theory tests passed\n";
    return 0;
}
