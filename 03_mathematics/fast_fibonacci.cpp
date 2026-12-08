/*
    Algorithm: Fast Doubling Fibonacci

    Description:
    Computes (F(n), F(n+1)) modulo M in O(log n) time using the identities:
      F(2k)   = F(k) * (2*F(k+1) - F(k))
      F(2k+1) = F(k)^2 + F(k+1)^2

    When to Use:
    - Computing F(n) mod M for n up to 10^18 (faster constant factor than 2x2 matrix).

    Time Complexity: O(log n)
    Space Complexity: O(log n) recursion (or O(1) iterative).

    Edge Cases & Notes:
    - F(0) = 0, F(1) = 1.
    - Handle negative subtraction modulo M: `(2 * b - a + mod) % mod`.

    Related: 03_mathematics/matrix_exponentiation.cpp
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

pair<ll, ll> fast_fib(ll n, ll mod) {
    if (n == 0) return {0, 1 % mod};
    auto [a, b] = fast_fib(n >> 1, mod);
    ll c = a * ((2 * b % mod - a + mod) % mod) % mod;
    ll d = (a * a % mod + b * b % mod) % mod;
    if (n & 1) return {d, (c + d) % mod};
    return {c, d};
}

int main() {
    const ll MOD = 1000000007LL;
    assert(fast_fib(0, MOD).first == 0);
    assert(fast_fib(1, MOD).first == 1);
    assert(fast_fib(10, MOD).first == 55);
    assert(fast_fib(50, MOD).first == (12586269025LL % MOD));

    cout << "fast_fibonacci tests passed\n";
    return 0;
}
