/*
    Algorithm: Convex Hull (Andrew's Monotonic Chain)

    Description:
    Computes the 2D Convex Hull of N points in O(N log N) time using Andrew's
    Monotonic Chain (sort by x, then y; build lower and upper hulls).

    When to Use:
    - Convex hull, diameter of point set (with Rotating Calipers), minimum enclosing rectangle.

    Time Complexity: O(N log N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Deduplicate identical points first.
    - Use `<= 0` in cross-product check to exclude collinear boundary points
      (change to `< 0` if collinear points on edges should be kept).
    - Handle `n <= 1` cleanly.

    Related: 11_computational_geometry/closest_pair_and_rotating_calipers.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct Point {
    long long x, y;
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    long long cross(const Point& o) const { return x * o.y - y * o.x; }
    bool operator<(const Point& o) const { return x != o.x ? x < o.x : y < o.y; }
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

std::vector<Point> convex_hull(std::vector<Point> pts) {
    std::sort(pts.begin(), pts.end());
    pts.erase(std::unique(pts.begin(), pts.end()), pts.end());
    int n = static_cast<int>(pts.size());
    if (n <= 2) return pts;

    std::vector<Point> hull;
    for (int i = 0; i < n; ++i) {
        while (hull.size() >= 2 &&
               (hull.back() - hull[hull.size() - 2]).cross(pts[i] - hull.back()) <= 0) {
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }
    size_t lower_sz = hull.size();
    for (int i = n - 2; i >= 0; --i) {
        while (hull.size() > lower_sz &&
               (hull.back() - hull[hull.size() - 2]).cross(pts[i] - hull.back()) <= 0) {
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }
    hull.pop_back(); // remove duplicate start point
    return hull;
}

int main() {
    std::vector<Point> pts = {{0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 0}, {0, 0}};
    auto h = convex_hull(pts);
    assert(h.size() == 4);
    assert((h == std::vector<Point>{{0, 0}, {2, 0}, {2, 2}, {0, 2}}));

    std::cout << "convex_hull tests passed\n";
    return 0;
}
