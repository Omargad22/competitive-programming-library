/*
    Algorithm: Polygon Algorithms (Shoelace Area & Point in Polygon)

    Description:
    1. Shoelace Formula: Computes 2x signed area of any simple polygon in O(N)
       using exact integer arithmetic.
    2. Point in Polygon (Ray Casting / Winding): Tests if a point P is inside,
       on the boundary, or outside an arbitrary simple polygon in O(N).

    When to Use:
    - Computing polygon area (and Pick's theorem for lattice points).
    - Testing point containment in non-convex polygons.

    Time Complexity: O(N)
    Space Complexity: O(1)

    Edge Cases & Notes:
    - `area2` is `2 * Area` (exact integer!). Divide by 2.0 only at the end.
    - Ray casting carefully checks boundary (`on_segment`) before parity count.

    Related: 11_computational_geometry/convex_hull.cpp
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

struct Pt {
    ll x, y;
    Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
    ll cross(const Pt& o) const { return x * o.y - y * o.x; }
    ll dot(const Pt& o) const { return x * o.x + y * o.y; }
};

ll polygon_area2(const vector<Pt>& poly) {
    ll s = 0;
    int n = static_cast<int>(poly.size());
    for (int i = 0; i < n; ++i) {
        s += poly[i].cross(poly[(i + 1) % n]);
    }
    return llabs(s);
}

// Returns: 1 = strictly inside, 0 = on boundary, -1 = outside
int point_in_polygon(const vector<Pt>& poly, const Pt& p) {
    int n = static_cast<int>(poly.size());
    bool inside = false;
    for (int i = 0; i < n; ++i) {
        Pt a = poly[i], b = poly[(i + 1) % n];
        if ((b - a).cross(p - a) == 0 && (a - p).dot(b - p) <= 0) return 0;
        if ((a.y > p.y) != (b.y > p.y)) {
            // Check if ray to +inf in x intersects segment ab
            double ix = a.x + static_cast<double>(p.y - a.y) * (b.x - a.x) / (b.y - a.y);
            if (p.x < ix) inside = !inside;
        }
    }
    return inside ? 1 : -1;
}

int main() {
    // Non-convex L-shaped polygon: area = 3
    vector<Pt> poly = {{0, 0}, {2, 0}, {2, 1}, {1, 1}, {1, 2}, {0, 2}};
    assert(polygon_area2(poly) == 6);
    assert(point_in_polygon(poly, {1, 1}) == 0);  // boundary vertex
    assert(point_in_polygon(poly, {2, 2}) == -1); // outside
    // Inside check: (0,0)-(2,0)-(2,1)-(1,1)-(1,2)-(0,2), scale by 2 to test integer point (1,1) inside
    vector<Pt> poly2 = {{0, 0}, {4, 0}, {4, 2}, {2, 2}, {2, 4}, {0, 4}};
    assert(point_in_polygon(poly2, {1, 1}) == 1);
    assert(point_in_polygon(poly2, {3, 3}) == -1);

    cout << "polygon_algorithms tests passed\n";
    return 0;
}
