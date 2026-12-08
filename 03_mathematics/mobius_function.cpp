/*
    Algorithm: Mobius Function (mu) & Mobius Inversion

    Description:
    Computes mu[1..N] via Linear Sieve in O(N):
      mu(1) = 1
      mu(n) = 0 if n has a squared prime factor
      mu(n) = (-1)^k if n is a product of k distinct primes.
    Identity: sum_{d | n} mu(d) = [n == 1].

    When to Use:
    - Counting coprime pairs/tuples: sum_{1<=i,j<=n} [gcd(i,j)==1] = sum_{d=1..n} mu(d) * floor(n/d)^2.
    - GCD convolution / Mobius inversion on multiplicative functions.

    Time Complexity: O(N) precomputation, O(sqrt(N)) query with harmonic lemma.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Combine with prefix sums of `mu` and harmonic lemma (floor(n/d) takes O(sqrt(n)) values)
      for O(sqrt(n)) queries.

    Related: 03_mathematics/linear_sieve.cpp, 03_mathematics/euler_totient.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

std::vector<int> mobius_sieve(int n) {
    std::vector<int> mu(n + 1, 0), primes;
    std::vector<bool> is_comp(n + 1, false);
    mu[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!is_comp[i]) {
            primes.push_back(i);
            mu[i] = -1;
        }
        for (int p : primes) {
            if (1LL * i * p > n) break;
            is_comp[i * p] = true;
            if (i % p == 0) {
                mu[i * p] = 0;
                break;
            } else {
                mu[i * p] = -mu[i];
            }
        }
    }
    return mu;
}

// Count pairs (x, y) in [1, n] x [1, m] with gcd(x, y) == 1 in O(min(n, m))
long long count_coprime_pairs(int n, int m, const std::vector<int>& mu) {
    int lim = std::min(n, m);
    long long ans = 0;
    for (int d = 1; d <= lim; ++d) {
        ans += 1LL * mu[d] * (n / d) * (m / d);
    }
    return ans;
}

int main() {
    auto mu = mobius_sieve(50);
    assert(mu[1] == 1 && mu[2] == -1 && mu[4] == 0 && mu[6] == 1 && mu[30] == -1);

    // Brute-force check for coprime pairs in [1..10] x [1..12]
    long long brute = 0;
    for (int i = 1; i <= 10; ++i)
        for (int j = 1; j <= 12; ++j)
            if (std::gcd(i, j) == 1) ++brute;
    assert(count_coprime_pairs(10, 12, mu) == brute);

    std::cout << "mobius_function tests passed\n";
    return 0;
}
