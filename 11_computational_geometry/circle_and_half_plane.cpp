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

#include <algorithm>
#include <cassert>
#include <cmath>
#include <deque>
#include <iostream>
#include <vector>

struct P {
    double x, y;
    P operator+(const P& o) const { return {x + o.x, y + o.y}; }
    P operator-(const P& o) const { return {x - o.x, y - o.y}; }
    P operator*(double k) const { return {x * k, y * k}; }
    double cross(const P& o) const { return x * o.y - y * o.x; }
    double norm() const { return std::hypot(x, y); }
};

// Returns number of intersection points (0, 1, 2, or -1 if identical circles)
int circle_circle_intersect(P c1, double r1, P c2, double r2, P& p1, P& p2) {
    double d = (c2 - c1).norm();
    const double EPS = 1e-9;
    if (d < EPS && std::abs(r1 - r2) < EPS) return -1;
    if (d > r1 + r2 + EPS || d < std::abs(r1 - r2) - EPS) return 0;
    double a = (r1 * r1 - r2 * r2 + d * d) / (2 * d);
    double h2 = std::max(0.0, r1 * r1 - a * a);
    double h = std::sqrt(h2);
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
    HalfPlane(P p_, P v_) : p(p_), v(v_), ang(std::atan2(v.y, v.x)) {}
    bool out(const P& q) const { return v.cross(q - p) < -1e-9; }
};

P intersect_hp(const HalfPlane& a, const HalfPlane& b) {
    double t = (b.p - a.p).cross(b.v) / a.v.cross(b.v);
    return a.p + a.v * t;
}

std::vector<P> half_plane_intersection(std::vector<HalfPlane> hps) {
    const double EPS = 1e-9;
    std::sort(hps.begin(), hps.end(), [&](const HalfPlane& a, const HalfPlane& b) {
        if (std::abs(a.ang - b.ang) > EPS) return a.ang < b.ang;
        return a.v.cross(b.p - a.p) > 0; // tighter half-plane comes later
    });

    std::deque<HalfPlane> dq;
    for (const auto& hp : hps) {
        if (!dq.empty() && std::abs(dq.back().ang - hp.ang) <= EPS) continue;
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
    std::vector<P> poly;
    for (size_t i = 0; i < dq.size(); ++i) {
        poly.push_back(intersect_hp(dq[i], dq[(i + 1) % dq.size()]));
    }
    return poly;
}

int main() {
    P i1, i2;
    assert(circle_circle_intersect({0, 0}, 5, {8, 0}, 5, i1, i2) == 2);
    assert(std::abs(i1.x - 4.0) < 1e-9 && std::abs(std::abs(i1.y) - 3.0) < 1e-9);

    // Unit square [0, 1] x [0, 1] via 4 half-planes
    std::vector<HalfPlane> sq = {
        HalfPlane({0, 0}, {1, 0}),  // y >= 0
        HalfPlane({1, 0}, {0, 1}),  // x <= 1
        HalfPlane({1, 1}, {-1, 0}), // y <= 1
        HalfPlane({0, 1}, {0, -1})  // x >= 0
    };
    auto poly = half_plane_intersection(sq);
    assert(poly.size() == 4);

    std::cout << "circle_and_half_plane tests passed\n";
    return 0;
}
