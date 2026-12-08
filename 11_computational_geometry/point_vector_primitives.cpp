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

#include <cassert>
#include <cmath>
#include <iostream>

struct Point {
    long long x = 0, y = 0;

    Point operator+(const Point& o) const { return {x + o.x, y + o.y}; }
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    Point operator*(long long k) const { return {x * k, y * k}; }
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
    bool operator<(const Point& o) const { return x != o.x ? x < o.x : y < o.y; }

    long long dot(const Point& o) const { return x * o.x + y * o.y; }
    long long cross(const Point& o) const { return x * o.y - y * o.x; }
    long long norm2() const { return x * x + y * y; }
};

// Orientation of (a -> b -> c): +1 CCW, -1 CW, 0 Collinear
int orient(const Point& a, const Point& b, const Point& c) {
    long long v = (b - a).cross(c - a);
    return (v > 0) - (v < 0);
}

int main() {
    Point a{0, 0}, b{4, 0}, c{2, 3};
    assert(orient(a, b, c) == 1);  // CCW
    assert(orient(a, c, b) == -1); // CW
    assert(orient(a, b, {8, 0}) == 0);
    assert((b - a).dot(Point{0, 5}) == 0);
    assert((b - a).cross(c - a) == 12);

    std::cout << "point_vector_primitives tests passed\n";
    return 0;
}
