/*
    Template: Computational Geometry Template

    Description:
    Compact 2D integer/double Point & orientation starter for geometry problems.

    When to Use:
    - Any 2D computational geometry problem.

    Time Complexity: O(1) per primitive.
    Space Complexity: O(1).
*/

#include <cassert>
#include <iostream>

struct Pt {
    long long x = 0, y = 0;
    Pt operator+(const Pt& o) const { return {x + o.x, y + o.y}; }
    Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
    long long dot(const Pt& o) const { return x * o.x + y * o.y; }
    long long cross(const Pt& o) const { return x * o.y - y * o.x; }
};

int main() {
    Pt a{1, 2}, b{3, 4};
    assert((a + b).x == 4 && a.cross(b) == -2);
    std::cout << "geometry_template tests passed\n";
    return 0;
}
