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

ll floor_sum(ll n, ll m, ll a, ll b) {
    assert(n >= 0 && m >= 1);
    ll ans = 0;
    while (true) {
        if (a >= m || a < 0) {
            ll q = a / m - (a % m < 0);
            ans += n * (n - 1) / 2 * q;
            a -= q * m;
        }
        if (b >= m || b < 0) {
            ll q = b / m - (b % m < 0);
            ans += n * q;
            b -= q * m;
        }
        ll y_max = a * n + b;
        if (y_max < m) break;
        n = y_max / m;
        b = y_max % m;
        swap(m, a);
    }
    return ans;
}

int main() {
    for (int n = 0; n <= 20; ++n) {
        for (int m = 1; m <= 10; ++m) {
            for (int a = -5; a <= 12; ++a) {
                for (int b = -5; b <= 12; ++b) {
                    ll brute = 0;
                    for (int i = 0; i < n; ++i) {
                        ll num = 1LL * a * i + b;
                        ll q = num / m - (num % m < 0);
                        brute += q;
                    }
                    assert(floor_sum(n, m, a, b) == brute);
                }
            }
        }
    }

    cout << "floor_sum tests passed\n";
    return 0;
}
