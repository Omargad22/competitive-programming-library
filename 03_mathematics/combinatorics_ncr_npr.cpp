/*
    Algorithm: Combinatorics (nCr, nPr, Stars & Bars, Lucas' Theorem)

    Description:
    Precomputes factorials and inverse factorials modulo a prime P in O(N),
    enabling O(1) nCr(n, r) and nPr(n, r) queries. Also includes Lucas' Theorem
    for large n, r with small prime P.

    When to Use:
    - Counting problems modulo 10^9 + 7 or 998244353 with N <= 10^7.
    - Lucas' Theorem when n <= 10^18 and prime P <= 10^6.

    Time Complexity: O(N + log P) precomputation, O(1) per nCr/nPr query.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Returns 0 if r < 0 or r > n.
    - N must be < MOD so all 1..N are invertible modulo MOD.

    Related: 03_mathematics/pascal_triangle_and_catalan.cpp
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

struct Comb {
    int n;
    ll mod;
    vector<ll> fact, inv_fact;

    static ll mod_pow(ll a, ll e, ll m) {
        a %= m;
        ll res = 1;
        while (e > 0) {
            if (e & 1) res = res * a % m;
            a = a * a % m;
            e >>= 1;
        }
        return res;
    }

    Comb(int max_n, ll p) : n(max_n), mod(p), fact(max_n + 1, 1), inv_fact(max_n + 1, 1) {
        for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i % mod;
        inv_fact[n] = mod_pow(fact[n], mod - 2, mod);
        for (int i = n - 1; i >= 0; --i) inv_fact[i] = inv_fact[i + 1] * (i + 1) % mod;
    }

    ll nCr(int N, int R) const {
        if (R < 0 || R > N) return 0;
        return fact[N] * inv_fact[R] % mod * inv_fact[N - R] % mod;
    }

    ll nPr(int N, int R) const {
        if (R < 0 || R > N) return 0;
        return fact[N] * inv_fact[N - R] % mod;
    }

    // Number of ways to put k indistinguishable balls into n distinguishable bins
    ll stars_and_bars(int balls, int bins) const {
        if (bins <= 0 || balls < 0) return 0;
        return nCr(balls + bins - 1, bins - 1);
    }

    ll lucas(ll N, ll R) const {
        if (R < 0 || R > N) return 0;
        ll res = 1;
        while (N > 0 || R > 0) {
            res = res * nCr(static_cast<int>(N % mod), static_cast<int>(R % mod)) % mod;
            N /= mod;
            R /= mod;
        }
        return res;
    }
};

int main() {
    Comb C(100, 1000000007LL);
    assert(C.nCr(5, 2) == 10);
    assert(C.nCr(5, 6) == 0);
    assert(C.nPr(5, 2) == 20);
    assert(C.stars_and_bars(3, 3) == 10);

    Comb C_small(10, 5);
    assert(C_small.lucas(10, 3) == (120 % 5));

    cout << "combinatorics_ncr_npr tests passed\n";
    return 0;
}
