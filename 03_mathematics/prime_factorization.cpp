/*
    Algorithm: Prime Factorization (Trial Division + Miller-Rabin & Pollard's Rho)

    Description:
    1. Trial division in O(sqrt(N)) for N <= 10^14.
    2. Deterministic 64-bit Miller-Rabin primality test + Pollard's Rho factorization
       for arbitrary 64-bit integers N <= 10^18.

    When to Use:
    - Single N <= 10^14 -> Trial division.
    - Single or multiple N up to 10^18 -> Miller-Rabin + Pollard's Rho.

    Time Complexity:
    - Trial division: O(sqrt(N))
    - Pollard's Rho: O(N^(1/4)) expected

    Space Complexity: O(log N) recursion / factor list.

    Edge Cases & Notes:
    - Handle n <= 1 and even numbers explicitly.
    - Uses `__int128` for overflow-free 64-bit modular multiplication.

    Related: 03_mathematics/linear_sieve.cpp
*/

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

using u64 = uint64_t;
using u128 = __uint128_t;

u64 mul_mod(u64 a, u64 b, u64 m) {
    return static_cast<u64>(static_cast<u128>(a) * b % m);
}

u64 pow_mod(u64 a, u64 e, u64 m) {
    u64 r = 1;
    a %= m;
    while (e) {
        if (e & 1) r = mul_mod(r, a, m);
        a = mul_mod(a, a, m);
        e >>= 1;
    }
    return r;
}

bool is_prime_64(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1;
    int s = __builtin_ctzll(d);
    d >>= s;
    // Deterministic bases for all 64-bit integers
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a % n == 0) continue;
        u64 x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mul_mod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

u64 pollard_rho(u64 n) {
    if ((n & 1ULL) == 0) return 2;
    for (u64 c = 1; ; ++c) {
        auto f = [&](u64 x) { return (mul_mod(x, x, n) + c) % n; };
        u64 x = 2, y = 2, d = 1;
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            u64 diff = x > y ? x - y : y - x;
            d = std::gcd(diff, n);
        }
        if (d < n) return d;
    }
}

void factorize_64_rec(u64 n, std::vector<u64>& out) {
    if (n <= 1) return;
    if (is_prime_64(n)) {
        out.push_back(n);
        return;
    }
    u64 d = pollard_rho(n);
    factorize_64_rec(d, out);
    factorize_64_rec(n / d, out);
}

std::vector<std::pair<u64, int>> factorize_64(u64 n) {
    std::vector<u64> primes;
    factorize_64_rec(n, primes);
    std::sort(primes.begin(), primes.end());
    std::vector<std::pair<u64, int>> res;
    for (u64 p : primes) {
        if (res.empty() || res.back().first != p) res.emplace_back(p, 1);
        else ++res.back().second;
    }
    return res;
}

std::vector<std::pair<long long, int>> factorize_trial(long long n) {
    std::vector<std::pair<long long, int>> res;
    for (long long d = 2; d * d <= n; ++d) {
        if (n % d == 0) {
            int cnt = 0;
            while (n % d == 0) {
                n /= d;
                ++cnt;
            }
            res.emplace_back(d, cnt);
        }
    }
    if (n > 1) res.emplace_back(n, 1);
    return res;
}

int main() {
    assert(is_prime_64(1000000007ULL));
    assert(is_prime_64(1000000000000000003ULL));
    assert(!is_prime_64(561ULL)); // Carmichael number

    auto f1 = factorize_trial(360);
    assert((f1 == std::vector<std::pair<long long, int>>{{2, 3}, {3, 2}, {5, 1}}));

    u64 big = 1000000007ULL * 1000000009ULL;
    auto f2 = factorize_64(big);
    assert((f2 == std::vector<std::pair<u64, int>>{{1000000007ULL, 1}, {1000000009ULL, 1}}));

    std::cout << "prime_factorization tests passed\n";
    return 0;
}
