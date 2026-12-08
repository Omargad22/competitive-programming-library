/*
    Algorithm: 2D Point, Vector, Dot Product, Cross Product, and Orientation

    Description:
    Exact integer and floating-point 2D geometry primitives:
    - Vector +, -, *, /
    - Dot product: a . b = |a||b|cos(theta)
    - Cross product: a x b = |a||b|sin(theta) (2x signed triangle area)
    - Orientation (CCW = +1, CW = -1, Collinear = 0)

    When to Use:
    - Foundation for all 2D computational geometry algorithms.

    Time Complexity: O(1) per primitive.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Prefer `long long` (or `__int128` for cross products up to 10^18) over `double`
      whenever coordinates are integers!
    - For `double`, use `EPS = 1e-9` and `sgn(x)`.

    Related: 11_computational_geometry/line_and_segment_intersection.cpp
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

struct Point {
    ll x = 0, y = 0;

    Point operator+(const Point& o) const { return {x + o.x, y + o.y}; }
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    Point operator*(ll k) const { return {x * k, y * k}; }
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
    bool operator<(const Point& o) const { return x != o.x ? x < o.x : y < o.y; }

    ll dot(const Point& o) const { return x * o.x + y * o.y; }
    ll cross(const Point& o) const { return x * o.y - y * o.x; }
    ll norm2() const { return x * x + y * y; }
};

// Orientation of (a -> b -> c): +1 CCW, -1 CW, 0 Collinear
int orient(const Point& a, const Point& b, const Point& c) {
    ll v = (b - a).cross(c - a);
    return (v > 0) - (v < 0);
}

int main() {
    Point a{0, 0}, b{4, 0}, c{2, 3};
    assert(orient(a, b, c) == 1);  // CCW
    assert(orient(a, c, b) == -1); // CW
    assert(orient(a, b, {8, 0}) == 0);
    assert((b - a).dot(Point{0, 5}) == 0);
    assert((b - a).cross(c - a) == 12);

    cout << "point_vector_primitives tests passed\n";
    return 0;
}
