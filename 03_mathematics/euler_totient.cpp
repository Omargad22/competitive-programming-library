/*
    Algorithm: Euler's Totient Function (Phi)

    Description:
    Computes phi(n), the count of integers in [1, n] coprime to n:
    1. Single phi(n) in O(sqrt(n)).
    2. Sieve phi[1..N] in O(N log log N) or O(N).

    When to Use:
    - Euler's theorem: a^phi(m) == 1 (mod m) when gcd(a, m) == 1.
    - Counting coprime pairs, power tower reductions (a^b mod m).

    Time Complexity: O(sqrt(N)) single, O(N log log N) sieve.
    Space Complexity: O(1) single, O(N) sieve.

    Edge Cases & Notes:
    - phi(1) = 1.
    - Divisor sum property: sum_{d | n} phi(d) = n.

    Related: 03_mathematics/mobius_function.cpp
*/

#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

long long phi_single(long long n) {
    long long res = n;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            res -= res / p;
        }
    }
    if (n > 1) res -= res / n;
    return res;
}

std::vector<int> phi_sieve(int n) {
    std::vector<int> phi(n + 1);
    std::iota(phi.begin(), phi.end(), 0);
    for (int i = 2; i <= n; ++i) {
        if (phi[i] == i) {
            for (int j = i; j <= n; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }
    return phi;
}

int main() {
    assert(phi_single(1) == 1);
    assert(phi_single(9) == 6);
    assert(phi_single(12) == 4);

    auto phi = phi_sieve(50);
    for (int i = 1; i <= 50; ++i) {
        assert(phi[i] == phi_single(i));
    }

    std::cout << "euler_totient tests passed\n";
    return 0;
}
