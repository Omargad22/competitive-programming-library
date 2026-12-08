/*
    Algorithm: Circle Geometry & Half-Plane Intersection

    Description:
    1. Circle-Circle intersection points (handling disjoint, tangent, and concentric).
    2. Half-Plane Intersection in O(N log N): finds the convex polygon formed by
       the intersection of N directed half-planes (to the left of each directed line).

    When to Use:
    - Circle intersections, visibility polygons, 2D linear programming / kernel of polygon.

    Time Complexity: O(1) for circle intersection; O(N log N) for Half-Plane Intersection.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Add a large bounding box (e.g., [-1e9, 1e9]) if the half-plane intersection
      might be unbounded.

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

struct P {
    double x, y;
    P operator+(const P& o) const { return {x + o.x, y + o.y}; }
    P operator-(const P& o) const { return {x - o.x, y - o.y}; }
    P operator*(double k) const { return {x * k, y * k}; }
    double cross(const P& o) const { return x * o.y - y * o.x; }
    double norm() const { return hypot(x, y); }
};

// Returns number of intersection points (0, 1, 2, or -1 if identical circles)
int circle_circle_intersect(P c1, double r1, P c2, double r2, P& p1, P& p2) {
    double d = (c2 - c1).norm();
    const double EPS = 1e-9;
    if (d < EPS && abs(r1 - r2) < EPS) return -1;
    if (d > r1 + r2 + EPS || d < abs(r1 - r2) - EPS) return 0;
    double a = (r1 * r1 - r2 * r2 + d * d) / (2 * d);
    double h2 = max(0.0, r1 * r1 - a * a);
    double h = sqrt(h2);
    P dir = (c2 - c1) * (1.0 / d);
    P mid = c1 + dir * a;
    P perp{-dir.y, dir.x};
    p1 = mid + perp * h;
    p2 = mid - perp * h;
    return h < EPS ? 1 : 2;
}

struct HalfPlane {
    P p, v; // point on line, direction vector (valid region is to the LEFT of v)
    double ang;
    HalfPlane(P p_, P v_) : p(p_), v(v_), ang(atan2(v.y, v.x)) {}
    bool out(const P& q) const { return v.cross(q - p) < -1e-9; }
};

P intersect_hp(const HalfPlane& a, const HalfPlane& b) {
    double t = (b.p - a.p).cross(b.v) / a.v.cross(b.v);
    return a.p + a.v * t;
}

vector<P> half_plane_intersection(vector<HalfPlane> hps) {
    const double EPS = 1e-9;
    sort(all(hps), [&](const HalfPlane& a, const HalfPlane& b) {
        if (abs(a.ang - b.ang) > EPS) return a.ang < b.ang;
        return a.v.cross(b.p - a.p) > 0; // tighter half-plane comes later
    });

    deque<HalfPlane> dq;
    for (const auto& hp : hps) {
        if (!dq.empty() && abs(dq.back().ang - hp.ang) <= EPS) continue;
        while (dq.size() >= 2 && hp.out(intersect_hp(dq[dq.size() - 2], dq.back()))) {
            dq.pop_back();
        }
        while (dq.size() >= 2 && hp.out(intersect_hp(dq[0], dq[1]))) {
            dq.pop_front();
        }
        dq.push_back(hp);
    }
    while (dq.size() >= 3 && dq.front().out(intersect_hp(dq[dq.size() - 2], dq.back()))) {
        dq.pop_back();
    }
    if (dq.size() < 3) return {};
    vector<P> poly;
    for (size_t i = 0; i < dq.size(); ++i) {
        poly.push_back(intersect_hp(dq[i], dq[(i + 1) % dq.size()]));
    }
    return poly;
}

int main() {
    P i1, i2;
    assert(circle_circle_intersect({0, 0}, 5, {8, 0}, 5, i1, i2) == 2);
    assert(abs(i1.x - 4.0) < 1e-9 && abs(abs(i1.y) - 3.0) < 1e-9);

    // Unit square [0, 1] x [0, 1] via 4 half-planes
    vector<HalfPlane> sq = {
        HalfPlane({0, 0}, {1, 0}),  // y >= 0
        HalfPlane({1, 0}, {0, 1}),  // x <= 1
        HalfPlane({1, 1}, {-1, 0}), // y <= 1
        HalfPlane({0, 1}, {0, -1})  // x >= 0
    };
    auto poly = half_plane_intersection(sq);
    assert(poly.size() == 4);

    cout << "circle_and_half_plane tests passed\n";
    return 0;
}
