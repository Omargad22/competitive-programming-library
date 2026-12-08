/*
    Algorithm: Linear Sieve & Smallest Prime Factor (SPF)

    Description:
    Computes all primes up to N and the Smallest Prime Factor (spf[x]) for every
    integer x in [2, N] in strictly O(N) time by visiting each composite once via
    its smallest prime factor.

    When to Use:
    - Fast O(log N) prime factorization of many numbers up to N <= 10^7.
    - Computing multiplicative functions (phi, mu, sigma, tau) in O(N).

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - spf[0] = spf[1] = 0.
    - Break condition `i % p == 0` ensures each composite is marked only by its SPF.

    Related: 03_mathematics/prime_factorization.cpp, 03_mathematics/mobius_function.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

struct LinearSieve {
    int n;
    std::vector<int> spf;
    std::vector<int> primes;

    explicit LinearSieve(int max_n) : n(max_n), spf(max_n + 1, 0) {
        for (int i = 2; i <= n; ++i) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
            }
            for (int p : primes) {
                if (p > spf[i] || 1LL * i * p > n) break;
                spf[i * p] = p;
            }
        }
    }

    bool is_prime(int x) const { return x >= 2 && spf[x] == x; }

    std::vector<int> factorize_spf(int x) const {
        std::vector<int> factors;
        while (x > 1) {
            factors.push_back(spf[x]);
            x /= spf[x];
        }
        return factors;
    }
};

int main() {
    LinearSieve ls(100);
    assert(ls.primes.size() == 25);
    assert(ls.is_prime(97) && !ls.is_prime(1) && !ls.is_prime(91));
    assert((ls.factorize_spf(60) == std::vector<int>{2, 2, 3, 5}));

    std::cout << "linear_sieve tests passed\n";
    return 0;
}
