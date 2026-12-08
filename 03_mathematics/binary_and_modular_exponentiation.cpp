/*
    Algorithm: Binary Exponentiation & Modular Exponentiation

    Description:
    Computes a^e and (a^e) % mod in O(log e) multiplications by squaring.
    Includes __int128 modular multiplication for large 64-bit moduli.

    When to Use:
    - Fast integer powers, modular powers, Miller-Rabin primality test.

    Time Complexity: O(log e)
    Space Complexity: O(1)

    Edge Cases & Notes:
    - 0^0 = 1 by convention in combinatorics.
    - When `mod > 2^31`, `(a * b) % mod` overflows 64-bit signed int; use `__int128`
      (available on 64-bit GCC/Clang).
    - Always reduce `a %= mod` first.

    Related: 03_mathematics/modular_arithmetic.cpp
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

ll bin_pow(ll a, ll e) {
    ll res = 1;
    while (e > 0) {
        if (e & 1) res *= a;
        a *= a;
        e >>= 1;
    }
    return res;
}

ll mod_pow(ll a, ll e, ll mod) {
    assert(mod > 0);
    if (mod == 1) return 0;
    a = ((a % mod) + mod) % mod;
    ll res = 1;
    while (e > 0) {
        if (e & 1) res = static_cast<ll>((__int128)res * a % mod);
        a = static_cast<ll>((__int128)a * a % mod);
        e >>= 1;
    }
    return res;
}

int main() {
    assert(bin_pow(2, 10) == 1024);
    assert(bin_pow(0, 0) == 1);
    assert(mod_pow(2, 100, 1000000007LL) == 976371285LL);
    assert(mod_pow(1234567890123LL, 456789LL, 1000000000000000003LL) >= 0);
    assert(mod_pow(5, 0, 1) == 0);

    cout << "binary_and_modular_exponentiation tests passed\n";
    return 0;
}
