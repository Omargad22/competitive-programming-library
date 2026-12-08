/*
    Algorithm: Extended Euclidean Algorithm & Linear Diophantine Equation

    Description:
    Finds integers (x, y) such that a*x + b*y = gcd(a, b).
    Also solves general linear Diophantine equations a*x + b*y = c.

    When to Use:
    - Computing modular inverse when modulus is NOT prime (only requires gcd(a, m) == 1).
    - Solving a*x + b*y = c and finding solutions in a given range.

    Time Complexity: O(log(min(a, b)))
    Space Complexity: O(1) (iterative) or O(log(min(a, b))) (recursive)

    Edge Cases & Notes:
    - a*x + b*y = c has a solution iff c % gcd(a, b) == 0.
    - Handle a == 0 && b == 0 separately for Diophantine equations.

    Related: 03_mathematics/chinese_remainder_theorem.cpp, 03_mathematics/modular_inverse.cpp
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

// Returns {g, x, y} such that a*x + b*y = g = __gcd(|a|, |b|)
tuple<ll, ll, ll> ext_gcd(ll a, ll b) {
    ll x0 = 1, y0 = 0;
    ll x1 = 0, y1 = 1;
    while (b != 0) {
        ll q = a / b;
        a -= q * b; swap(a, b);
        x0 -= q * x1; swap(x0, x1);
        y0 -= q * y1; swap(y0, y1);
    }
    if (a < 0) {
        a = -a;
        x0 = -x0;
        y0 = -y0;
    }
    return {a, x0, y0};
}

// Solves a*x + b*y = c. Returns false if no solution exists.
bool solve_diophantine(ll a, ll b, ll c,
                       ll& x, ll& y, ll& g) {
    if (a == 0 && b == 0) {
        g = 0;
        x = y = 0;
        return c == 0;
    }
    auto [gg, x0, y0] = ext_gcd(a, b);
    g = gg;
    if (c % g != 0) return false;
    x = x0 * (c / g);
    y = y0 * (c / g);
    return true;
}

int main() {
    auto [g, x, y] = ext_gcd(30, 20);
    assert(g == 10 && 30 * x + 20 * y == 10);

    ll dx, dy, dg;
    assert(solve_diophantine(6, 10, 14, dx, dy, dg));
    assert(dg == 2 && 6 * dx + 10 * dy == 14);
    assert(!solve_diophantine(6, 10, 15, dx, dy, dg));

    cout << "extended_euclidean tests passed\n";
    return 0;
}
