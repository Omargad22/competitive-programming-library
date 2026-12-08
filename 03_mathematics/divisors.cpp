/*
    Algorithm: Divisor Generation, Number of Divisors (tau), Sum of Divisors (sigma)

    Description:
    1. Enumerating all divisors of n in O(sqrt(n)) (sorted).
    2. Computing number of divisors tau(n) and sum of divisors sigma(n).
    3. Sieve for divisor counts/sums for all 1..N in O(N log N).

    When to Use:
    - Iterating over divisors of n (note: max divisors for n <= 10^9 is 1344,
      for n <= 10^18 is ~103680).

    Time Complexity: O(sqrt(N)) single, O(N log N) sieve.
    Space Complexity: O(d(N)) single, O(N) sieve.

    Edge Cases & Notes:
    - Avoid pushing `d` twice when `d * d == n`.

    Related: 03_mathematics/prime_factorization.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

std::vector<long long> get_divisors(long long n) {
    std::vector<long long> small, large;
    for (long long d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            small.push_back(d);
            if (d * d != n) large.push_back(n / d);
        }
    }
    std::reverse(large.begin(), large.end());
    small.insert(small.end(), large.begin(), large.end());
    return small;
}

long long count_divisors(long long n) {
    long long ans = 1;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; ++e; }
            ans *= (e + 1);
        }
    }
    if (n > 1) ans *= 2;
    return ans;
}

long long sum_divisors(long long n) {
    long long ans = 1;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            long long term = 1, cur = 1;
            while (n % p == 0) {
                n /= p;
                cur *= p;
                term += cur;
            }
            ans *= term;
        }
    }
    if (n > 1) ans *= (1 + n);
    return ans;
}

int main() {
    auto d12 = get_divisors(12);
    assert((d12 == std::vector<long long>{1, 2, 3, 4, 6, 12}));
    assert(count_divisors(36) == 9);
    assert(sum_divisors(12) == 28);
    assert(get_divisors(1) == std::vector<long long>{1});

    std::cout << "divisors tests passed\n";
    return 0;
}
