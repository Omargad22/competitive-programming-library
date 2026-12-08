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

#include <bits/stdc++.h>
using namespace std;

// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;

#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);

#define ll long long
#define ld long double

#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()

#define ON(n, k) ((n) | (1LL << (k)))
#define OFF(n, k) ((n) & ~(1LL << (k)))
#define Flip(n, k) ((n) ^ (1 << (k)))
#define Gray(n) ((n) ^ (n >> 1))
#define isON(n, k) (((n) >> (k)) & 1)

#define fx(s) fixed << setprecision(s)
#define dpp(arr, val) memset(arr, val, sizeof(arr))

#define lcm(a, b) (a / __gcd(a, b)) * b
#define is_power_of_two(n) (n && ((n & n - 1) == 0))

#define endl "\n"

const ll N = 4e5 + 10;
const ll M = 1e2 + 1;
const ll mod = 1e9 + 7;
const ll OO = 0x3f3f3f3f;
const ll Log = 20;
const ll SQ = 317;

int dx[] = {0, 0, 1, -1, 1, 1, -1, -1};
int dy[] = {1, -1, 0, 0, 1, -1, 1, -1};

const double PI = acos(-1);

using cd = complex<double>;
#include <cassert>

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
    assert(abs(expected_coupon_collector(1) - 1.0) < 1e-9);
    assert(abs(expected_coupon_collector(2) - 3.0) < 1e-9);
    assert(abs(expected_coupon_collector(3) - 5.5) < 1e-9);
    assert(abs(expected_fixed_points(100) - 1.0) < 1e-9);

    cout << "probability_and_expected_value tests passed\n";
    return 0;
}
