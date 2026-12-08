/*
    Algorithm: Probability & Expected Value (Linearity of Expectation)

    Description:
    Demonstrates computing expected values using Linearity of Expectation
    E[X + Y] = E[X] + E[Y] (even when X and Y are dependent!) and geometric
    distribution / coupon collector style DP.

    When to Use:
    - Expected number of inversions, fixed points, connected components, or steps.
    - Often works modulo 10^9 + 7 / 998244353 using modular inverse.

    Time Complexity: O(N) for Coupon Collector example.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Linearity of expectation does NOT require independence!
    - Coupon Collector: expected trials to collect all N distinct coupons is
      N * H_N = N * sum_{i=1..N} (1 / i).

    Related: 07_dynamic_programming/string_and_probability_dp.cpp
*/

#include <cassert>
#include <cmath>
#include <iostream>

// Expected trials to collect all n coupons (uniformly at random)
double expected_coupon_collector(int n) {
    double ans = 0.0;
    for (int i = 1; i <= n; ++i) {
        ans += static_cast<double>(n) / i;
    }
    return ans;
}

// Expected number of fixed points in a random permutation of size n: always 1!
// By linearity of expectation: sum_{i=1..n} P(p[i] == i) = n * (1/n) = 1.
double expected_fixed_points(int n) {
    return n >= 1 ? 1.0 : 0.0;
}

int main() {
    assert(std::abs(expected_coupon_collector(1) - 1.0) < 1e-9);
    assert(std::abs(expected_coupon_collector(2) - 3.0) < 1e-9);
    assert(std::abs(expected_coupon_collector(3) - 5.5) < 1e-9);
    assert(std::abs(expected_fixed_points(100) - 1.0) < 1e-9);

    std::cout << "probability_and_expected_value tests passed\n";
    return 0;
}
