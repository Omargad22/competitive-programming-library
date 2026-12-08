/*
    Algorithm: Modular Inverse (Fermat, Extended GCD, and O(N) Batch Inverse)

    Description:
    Three methods to compute modular multiplicative inverse of a modulo m:
    1. Fermat's Little Theorem: a^(p-2) mod p (when p is prime).
    2. Extended Euclidean Algorithm: works for ANY m with gcd(a, m) == 1.
    3. Linear-time batch inverse of 1..N mod p: inv[i] = (p - p/i) * inv[p % i] % p.

    When to Use:
    - Single inverse mod prime -> Fermat.
    - Single inverse mod composite -> Extended GCD.
    - Precomputing 1..N inverses -> O(N) batch inverse.

    Time Complexity:
    - Fermat / ExtGCD: O(log m)
    - Batch 1..N: O(N)

    Space Complexity: O(1) single, O(N) batch.

    Edge Cases & Notes:
    - Inverse of `a` mod `m` exists iff `gcd(a, m) == 1`.
    - Never compute inverse of 0.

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

ll mod_pow(ll a, ll e, ll mod) {
    a = (a % mod + mod) % mod;
    ll res = 1;
    while (e > 0) {
        if (e & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        e >>= 1;
    }
    return res;
}

ll mod_inv_prime(ll a, ll p) {
    assert(a % p != 0);
    return mod_pow(a, p - 2, p);
}

// Works for any m > 1 with __gcd(a, m) == 1; returns -1 if inverse doesn't exist
ll mod_inv_general(ll a, ll m) {
    ll b = m, x0 = 1, x1 = 0;
    a = (a % m + m) % m;
    while (b != 0) {
        ll q = a / b;
        a -= q * b; swap(a, b);
        x0 -= q * x1; swap(x0, x1);
    }
    if (a != 1) return -1;
    if (x0 < 0) x0 += m;
    return x0;
}

// Precompute inv[1..n] mod prime p in O(n)
vector<ll> batch_mod_inv(int n, ll p) {
    vector<ll> inv(n + 1, 0);
    if (n >= 1) inv[1] = 1;
    for (int i = 2; i <= n; ++i) {
        inv[i] = p - (p / i) * inv[p % i] % p;
    }
    return inv;
}

int main() {
    const ll MOD = 1000000007LL;
    assert((3LL * mod_inv_prime(3, MOD)) % MOD == 1);
    assert((7LL * mod_inv_general(7, 26)) % 26 == 1);
    assert(mod_inv_general(6, 9) == -1);

    auto inv = batch_mod_inv(100, MOD);
    for (int i = 1; i <= 100; ++i) {
        assert((i * inv[i]) % MOD == 1);
    }

    cout << "modular_inverse tests passed\n";
    return 0;
}
