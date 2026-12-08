/*
    Algorithm: Modular Arithmetic (ModInt)

    Description:
    A clean, zero-overhead ModInt<MOD> wrapper for arithmetic modulo a prime
    (typically 10^9 + 7 or 998244353), supporting +, -, *, /, pow, and inv.

    When to Use:
    - Any counting, combinatorics, or DP problem requiring answers modulo MOD.

    Time Complexity:
    - +, -, *: O(1)
    - pow, inv, /: O(log MOD)

    Space Complexity: O(1)

    Edge Cases & Notes:
    - `inv()` and `/` assume MOD is prime (uses Fermat's Little Theorem).
    - Constructor safely normalizes negative values: `v % MOD` then `+ MOD` if `< 0`.
    - Multiplication casts to `uint64_t` to avoid 32-bit overflow.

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

template <uint32_t MOD>
struct ModInt {
    uint32_t v;

    ModInt(ll x = 0) {
        ll m = x % static_cast<ll>(MOD);
        if (m < 0) m += MOD;
        v = static_cast<uint32_t>(m);
    }

    ModInt& operator+=(const ModInt& o) {
        v += o.v;
        if (v >= MOD) v -= MOD;
        return *this;
    }
    ModInt& operator-=(const ModInt& o) {
        v = (v >= o.v) ? (v - o.v) : (v + MOD - o.v);
        return *this;
    }
    ModInt& operator*=(const ModInt& o) {
        v = static_cast<uint32_t>(static_cast<uint64_t>(v) * o.v % MOD);
        return *this;
    }
    ModInt pow(ll e) const {
        ModInt res(1), base(*this);
        while (e > 0) {
            if (e & 1) res *= base;
            base *= base;
            e >>= 1;
        }
        return res;
    }
    ModInt inv() const {
        assert(v != 0);
        return pow(MOD - 2);
    }
    ModInt& operator/=(const ModInt& o) { return *this *= o.inv(); }

    friend ModInt operator+(ModInt a, const ModInt& b) { return a += b; }
    friend ModInt operator-(ModInt a, const ModInt& b) { return a -= b; }
    friend ModInt operator*(ModInt a, const ModInt& b) { return a *= b; }
    friend ModInt operator/(ModInt a, const ModInt& b) { return a /= b; }
    friend bool operator==(const ModInt& a, const ModInt& b) { return a.v == b.v; }
    friend bool operator!=(const ModInt& a, const ModInt& b) { return a.v != b.v; }
};

using mint = ModInt<1000000007>;

int main() {
    mint a = 1000000000;
    mint b = 1000000000;
    assert((a + b).v == 999999993);
    assert((mint(3) - mint(10)).v == 1000000000);
    assert((mint(6) / mint(2)).v == 3);
    assert((mint(1) / mint(2) * mint(2)).v == 1);
    assert(mint(2).pow(10).v == 1024);

    cout << "modular_arithmetic tests passed\n";
    return 0;
}
