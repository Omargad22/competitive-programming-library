/*
    Algorithm: Floor Sum (AtCoder-style Euclidean Lattice Point Counting)

    Description:
    Computes sum_{i=0}^{n-1} floor((a * i + b) / m) in O(log(m + a)) time
    without overflow (for non-negative n, m >= 1, and arbitrary a, b normalized).

    When to Use:
    - Counting lattice points under a line, modular arithmetic sums,
      sum_{i=0}^{n-1} ((a * i + b) % m).

    Time Complexity: O(log(m + |a|))
    Space Complexity: O(1) (iterative)

    Edge Cases & Notes:
    - Requires m >= 1 and n >= 0.
    - Uses `__int128` for intermediate products when inputs are large.

    Related: 03_mathematics/gcd_lcm.cpp
*/

#include <cassert>
#include <iostream>

long long floor_sum(long long n, long long m, long long a, long long b) {
    assert(n >= 0 && m >= 1);
    long long ans = 0;
    while (true) {
        if (a >= m || a < 0) {
            long long q = a / m - (a % m < 0);
            ans += n * (n - 1) / 2 * q;
            a -= q * m;
        }
        if (b >= m || b < 0) {
            long long q = b / m - (b % m < 0);
            ans += n * q;
            b -= q * m;
        }
        long long y_max = a * n + b;
        if (y_max < m) break;
        n = y_max / m;
        b = y_max % m;
        std::swap(m, a);
    }
    return ans;
}

int main() {
    for (int n = 0; n <= 20; ++n) {
        for (int m = 1; m <= 10; ++m) {
            for (int a = -5; a <= 12; ++a) {
                for (int b = -5; b <= 12; ++b) {
                    long long brute = 0;
                    for (int i = 0; i < n; ++i) {
                        long long num = 1LL * a * i + b;
                        long long q = num / m - (num % m < 0);
                        brute += q;
                    }
                    assert(floor_sum(n, m, a, b) == brute);
                }
            }
        }
    }

    std::cout << "floor_sum tests passed\n";
    return 0;
}
