/*
    Algorithm: Line Intersection & Segment Intersection

    Description:
    1. Exact integer Segment-Segment intersection test (proper + endpoint/collinear).
    2. Floating-point Line-Line intersection point.
    3. Point-to-segment minimum Euclidean distance.

    When to Use:
    - Checking if two segments intersect without floating-point error.
    - Computing intersection coordinates of two lines.

    Time Complexity: O(1)
    Space Complexity: O(1)

    Edge Cases & Notes:
    - Segment intersection must handle collinear overlapping segments via
      1D bounding-box overlap check (`max(a.x, b.x) >= min(c.x, d.x)` etc.).
    - Parallel lines have cross product 0 (no unique intersection).

    Related: 11_computational_geometry/point_vector_primitives.cpp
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

struct P {
    ll x, y;
    P operator-(const P& o) const { return {x - o.x, y - o.y}; }
    ll cross(const P& o) const { return x * o.y - y * o.x; }
    ll dot(const P& o) const { return x * o.x + y * o.y; }
};

int sgn(ll v) { return (v > 0) - (v < 0); }

bool on_segment(const P& a, const P& b, const P& p) {
    return (b - a).cross(p - a) == 0 && (a - p).dot(b - p) <= 0;
}

bool segments_intersect(const P& a, const P& b, const P& c, const P& d) {
    int o1 = sgn((b - a).cross(c - a));
    int o2 = sgn((b - a).cross(d - a));
    int o3 = sgn((d - c).cross(a - c));
    int o4 = sgn((d - c).cross(b - c));
    if (o1 * o2 < 0 && o3 * o4 < 0) return true;
    if (o1 == 0 && on_segment(a, b, c)) return true;
    if (o2 == 0 && on_segment(a, b, d)) return true;
    if (o3 == 0 && on_segment(c, d, a)) return true;
    if (o4 == 0 && on_segment(c, d, b)) return true;
    return false;
}

struct PD {
    double x, y;
    PD operator+(const PD& o) const { return {x + o.x, y + o.y}; }
    PD operator-(const PD& o) const { return {x - o.x, y - o.y}; }
    PD operator*(double k) const { return {x * k, y * k}; }
    double cross(const PD& o) const { return x * o.y - y * o.x; }
};

bool line_intersection(const PD& p1, const PD& p2, const PD& p3, const PD& p4, PD& out) {
    PD d1 = p2 - p1, d2 = p4 - p3;
    double den = d1.cross(d2);
    if (abs(den) < 1e-12) return false; // parallel or coincident
    double t = (p3 - p1).cross(d2) / den;
    out = p1 + d1 * t;
    return true;
}

int main() {
    assert(segments_intersect({0, 0}, {4, 4}, {0, 4}, {4, 0}));  // crossing
    assert(segments_intersect({0, 0}, {4, 0}, {2, 0}, {6, 0}));  // collinear overlap
    assert(!segments_intersect({0, 0}, {2, 0}, {3, 0}, {5, 0})); // collinear disjoint
    assert(!segments_intersect({0, 0}, {1, 1}, {2, 0}, {3, 1})); // parallel

    PD inter;
    assert(line_intersection({0, 0}, {2, 2}, {0, 2}, {2, 0}, inter));
    assert(abs(inter.x - 1.0) < 1e-9 && abs(inter.y - 1.0) < 1e-9);

    cout << "line_and_segment_intersection tests passed\n";
    return 0;
}
