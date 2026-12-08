/*
    Algorithm: Wilson's Theorem, Fermat's Little Theorem, and Factorial Mod P

    Description:
    - Fermat's Little Theorem: a^(p-1) == 1 (mod p) for prime p and p \nmid a.
    - Wilson's Theorem: (p - 1)! == -1 (mod p) iff p is prime.
    - Factorial mod p stripping powers of p in O(p log_p n).

    When to Use:
    - Computing n! mod p (without powers of p) when n is huge (10^18) and p is small (<= 10^6).
    - Computing nCr mod p when n >= p.

    Time Complexity: O(p + log_p n) for fact_mod_p.
    Space Complexity: O(p).

    Edge Cases & Notes:
    - For n >= p, n! % p == 0 directly. `fact_mod_p` computes n! with all factors of p removed.

    Related: 03_mathematics/combinatorics_ncr_npr.cpp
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

ll mod_pow(ll a, ll e, ll mod) {
    a %= mod;
    ll res = 1;
    while (e > 0) {
        if (e & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        e >>= 1;
    }
    return res;
}

// Computes (n! without factors of p) % p in O(p + log_p n)
ll fact_mod_p(ll n, int p) {
    vector<ll> f(p, 1);
    for (int i = 1; i < p; ++i) f[i] = f[i - 1] * i % p;

    ll res = 1;
    while (n > 1) {
        // Wilson's theorem: (p-1)! == -1 (mod p)
        if ((n / p) & 1) res = (p - res) % p;
        res = res * f[n % p] % p;
        n /= p;
    }
    return res;
}

int main() {
    // Wilson's theorem check for prime p = 13
    ll f12 = 1;
    for (int i = 1; i <= 12; ++i) f12 = (f12 * i) % 13;
    assert(f12 == 12); // -1 mod 13

    // Fermat's Little Theorem
    assert(mod_pow(5, 13 - 1, 13) == 1);

    // 7! = 5040 = 5 * 1008; 1008 % 5 = 3
    assert(fact_mod_p(7, 5) == 3);

    cout << "wilsons_and_fermats_theorems tests passed\n";
    return 0;
}
