/*
    Algorithm: Chinese Remainder Theorem (General CRT, Non-Coprime Supported)

    Description:
    Solves a system of congruences: x == r_i (mod m_i) for i = 0..k-1.
    Returns {r, M} such that x == r (mod M) is the unique solution mod lcm(m_i),
    or {0, -1} if no solution exists.

    When to Use:
    - Combining remainders modulo different (even non-coprime) moduli.
    - Computing nCr mod composite M (via prime power factorization + CRT).

    Time Complexity: O(k * log(lcm(m_i)))
    Space Complexity: O(1)

    Edge Cases & Notes:
    - Uses `__int128` during intermediate steps to prevent 64-bit overflow when
      multiplying `k * m1`.
    - Handles m_i = 1 and negative remainders r_i cleanly.

    Related: 03_mathematics/extended_euclidean.cpp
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

ll ext_gcd_crt(ll a, ll b, ll& x, ll& y) {
    ll x0 = 1, y0 = 0, x1 = 0, y1 = 1;
    while (b != 0) {
        ll q = a / b;
        a -= q * b; swap(a, b);
        x0 -= q * x1; swap(x0, x1);
        y0 -= q * y1; swap(y0, y1);
    }
    x = x0;
    y = y0;
    return a;
}

// Returns {remainder, modulus}, or {0, -1} if inconsistent
pair<ll, ll> crt(const vector<ll>& r,
                                    const vector<ll>& m) {
    assert(r.size() == m.size());
    ll r0 = 0, m0 = 1;
    for (size_t i = 0; i < r.size(); ++i) {
        ll r1 = (r[i] % m[i] + m[i]) % m[i];
        ll m1 = m[i];
        ll p, q;
        ll g = ext_gcd_crt(m0, m1, p, q);
        if ((r1 - r0) % g != 0) return {0, -1};

        ll lcm_mod = (m0 / g) * m1;
        ll diff = (r1 - r0) / g;
        ll step = static_cast<ll>((__int128)diff * p % (m1 / g));
        r0 = static_cast<ll>((r0 + (__int128)step * m0) % lcm_mod);
        if (r0 < 0) r0 += lcm_mod;
        m0 = lcm_mod;
    }
    return {r0, m0};
}

int main() {
    // x == 2 (mod 3), x == 3 (mod 5), x == 2 (mod 7) => x == 23 (mod 105)
    auto [r1, m1] = crt({2, 3, 2}, {3, 5, 7});
    assert(m1 == 105 && r1 == 23);

    // Non-coprime consistent: x == 3 (mod 6), x == 5 (mod 8) => x == 21 (mod 24)
    auto [r2, m2] = crt({3, 5}, {6, 8});
    assert(m2 == 24 && r2 == 21);

    // Inconsistent: x == 1 (mod 4), x == 2 (mod 6)
    auto [r3, m3] = crt({1, 2}, {4, 6});
    assert(m3 == -1);

    cout << "chinese_remainder_theorem tests passed\n";
    return 0;
}
