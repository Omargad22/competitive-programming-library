/*
    Topic: Operator Overloading

    Description:
    Overloading arithmetic (+, -, *), compound assignment (+=, -=), comparison
    (==, <), and stream (<<) operators cleanly for value types like 2D vectors or ModInt.

    When to Use:
    - Geometry Point/Vec2D types, ModInt, Matrix, BigInt, Fraction.

    Time Complexity: O(1) per arithmetic/comparison operation.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Implement binary `+` in terms of `+=` to avoid code duplication.
    - Mark read-only operators `const` and comparisons `friend` or `const` member
      so symmetric conversions work.

    Related: 03_mathematics/modular_arithmetic.cpp, 11_computational_geometry/point_vector_primitives.cpp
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

struct Vec2 {
    ll x = 0;
    ll y = 0;

    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    Vec2& operator*=(ll k) { x *= k; y *= k; return *this; }

    friend Vec2 operator+(Vec2 a, const Vec2& b) { return a += b; }
    friend Vec2 operator-(Vec2 a, const Vec2& b) { return a -= b; }
    friend Vec2 operator*(Vec2 a, ll k) { return a *= k; }

    friend bool operator==(const Vec2& a, const Vec2& b) { return a.x == b.x && a.y == b.y; }
    friend bool operator!=(const Vec2& a, const Vec2& b) { return !(a == b); }
    friend bool operator<(const Vec2& a, const Vec2& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    }

    friend ostream& operator<<(ostream& os, const Vec2& v) {
        return os << '(' << v.x << ", " << v.y << ')';
    }
};

int main() {
    Vec2 a{1, 2}, b{3, -1};
    assert((a + b) == (Vec2{4, 1}));
    assert((a - b) == (Vec2{-2, 3}));
    assert((b * 3) == (Vec2{9, -3}));
    assert(a < b);

    cout << "operator_overloading tests passed\n";
    return 0;
}
