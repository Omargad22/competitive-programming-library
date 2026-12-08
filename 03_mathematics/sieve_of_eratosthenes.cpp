/*
    Algorithm: Sieve of Eratosthenes & Segmented Sieve

    Description:
    Classic Sieve of Eratosthenes for primes up to N, plus Segmented Sieve
    for finding all primes in an interval [L, R] where R <= 10^12 and R - L <= 10^6.

    When to Use:
    - Classic sieve: N <= 10^7.
    - Segmented sieve: Primes in [L, R] with large R.

    Time Complexity:
    - Classic: O(N log log N)
    - Segmented: O((R - L + 1) log log R + sqrt(R) log log sqrt(R))

    Space Complexity: O(N) classic, O(R - L + sqrt(R)) segmented.

    Edge Cases & Notes:
    - Handle L <= 1 carefully in segmented sieve (1 is not prime!).
    - Start marking multiples of prime p at `max(p * p, ceil(L / p) * p)`.

    Related: 03_mathematics/linear_sieve.cpp
*/

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

std::vector<int> sieve(int n) {
    std::vector<bool> is_prime(n + 1, true);
    if (n >= 0) is_prime[0] = false;
    if (n >= 1) is_prime[1] = false;
    for (int i = 2; 1LL * i * i <= n; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }
    std::vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (is_prime[i]) primes.push_back(i);
    }
    return primes;
}

std::vector<long long> segmented_sieve(long long L, long long R) {
    if (R < 2 || L > R) return {};
    L = std::max(L, 2LL);
    long long lim = static_cast<long long>(std::sqrt(static_cast<double>(R))) + 1;
    std::vector<int> base_primes = sieve(static_cast<int>(lim));

    int len = static_cast<int>(R - L + 1);
    std::vector<bool> is_prime(len, true);

    for (long long p : base_primes) {
        long long start = std::max(p * p, ((L + p - 1) / p) * p);
        for (long long j = start; j <= R; j += p) {
            is_prime[static_cast<size_t>(j - L)] = false;
        }
    }

    std::vector<long long> res;
    for (int i = 0; i < len; ++i) {
        if (is_prime[i]) res.push_back(L + i);
    }
    return res;
}

int main() {
    auto p100 = sieve(100);
    assert(p100.size() == 25 && p100.back() == 97);

    auto seg = segmented_sieve(10, 30);
    assert((seg == std::vector<long long>{11, 13, 17, 19, 23, 29}));
    assert((segmented_sieve(1, 5) == std::vector<long long>{2, 3, 5}));

    std::cout << "sieve_of_eratosthenes tests passed\n";
    return 0;
}
