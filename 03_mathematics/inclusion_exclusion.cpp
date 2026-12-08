/*
    Algorithm: Inclusion-Exclusion Principle (PIE)

    Description:
    Computes the size of the union of sets by alternating signs over intersections:
    |A_1 U ... U A_k| = sum |A_i| - sum |A_i \cap A_j| + ...
    Demonstrated with:
    1. Counting integers in [1, N] coprime to X (using prime factors of X).
    2. Derangements D(n): permutations with no fixed points.

    When to Use:
    - Counting elements avoiding a set of forbidden properties (k <= 20).

    Time Complexity: O(2^k) for k prime factors/properties; O(N) for derangements.
    Space Complexity: O(k) or O(N).

    Edge Cases & Notes:
    - Number of distinct prime factors of X <= 10^9 is at most 9 (2^9 = 512).
    - D(0) = 1, D(1) = 0, D(2) = 1, D(3) = 2, D(4) = 9.

    Related: 03_mathematics/mobius_function.cpp
*/

#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

// Count integers in [1, n] coprime to x
long long count_coprime_upto(long long n, long long x) {
    std::vector<long long> primes;
    for (long long p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            primes.push_back(p);
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) primes.push_back(x);

    int k = static_cast<int>(primes.size());
    long long ans = 0;
    for (int mask = 0; mask < (1 << k); ++mask) {
        long long prod = 1;
        int bits = 0;
        for (int i = 0; i < k; ++i) {
            if (mask & (1 << i)) {
                prod *= primes[i];
                ++bits;
            }
        }
        if (bits % 2 == 0) ans += n / prod;
        else ans -= n / prod;
    }
    return ans;
}

std::vector<long long> derangements(int n, long long mod) {
    std::vector<long long> D(n + 1, 0);
    D[0] = 1 % mod;
    if (n >= 1) D[1] = 0;
    for (int i = 2; i <= n; ++i) {
        D[i] = (i - 1) * ((D[i - 1] + D[i - 2]) % mod) % mod;
    }
    return D;
}

int main() {
    long long brute = 0;
    for (int i = 1; i <= 100; ++i) {
        if (std::gcd(i, 30) == 1) ++brute;
    }
    assert(count_coprime_upto(100, 30) == brute);

    auto D = derangements(5, 1000000007LL);
    assert((D == std::vector<long long>{1, 0, 1, 2, 9, 44}));

    std::cout << "inclusion_exclusion tests passed\n";
    return 0;
}
