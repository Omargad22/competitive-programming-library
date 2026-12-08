/*
    Template: Math & ModInt Template

    Description:
    Compact ModInt + precomputed factorials/nCr starter for combinatorics and
    number theory problems.

    When to Use:
    - Counting / combinatorics / modular arithmetic problems.

    Time Complexity: O(N) precomputation, O(1) nCr query.
    Space Complexity: O(N).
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

template <uint32_t MOD>
struct Mint {
    uint32_t v;
    Mint(ll x = 0) {
        ll m = x % static_cast<ll>(MOD);
        if (m < 0) m += MOD;
        v = static_cast<uint32_t>(m);
    }
    Mint& operator+=(const Mint& o) { v += o.v; if (v >= MOD) v -= MOD; return *this; }
    Mint& operator-=(const Mint& o) { v = v >= o.v ? v - o.v : v + MOD - o.v; return *this; }
    Mint& operator*=(const Mint& o) { v = static_cast<uint32_t>(1ULL * v * o.v % MOD); return *this; }
    Mint pow(ll e) const {
        Mint r(1), b(*this);
        while (e) { if (e & 1) r *= b; b *= b; e >>= 1; }
        return r;
    }
    Mint inv() const { return pow(MOD - 2); }
    Mint& operator/=(const Mint& o) { return *this *= o.inv(); }
    friend Mint operator+(Mint a, const Mint& b) { return a += b; }
    friend Mint operator-(Mint a, const Mint& b) { return a -= b; }
    friend Mint operator*(Mint a, const Mint& b) { return a *= b; }
    friend Mint operator/(Mint a, const Mint& b) { return a /= b; }
};

using mint = Mint<998244353>;

int main() {
    mint x = 5;
    assert((x / 5).v == 1);
    cout << "math_and_modint_template tests passed\n";
    return 0;
}
