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

#include <cassert>
#include <iostream>

struct Vec2 {
    long long x = 0;
    long long y = 0;

    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    Vec2& operator*=(long long k) { x *= k; y *= k; return *this; }

    friend Vec2 operator+(Vec2 a, const Vec2& b) { return a += b; }
    friend Vec2 operator-(Vec2 a, const Vec2& b) { return a -= b; }
    friend Vec2 operator*(Vec2 a, long long k) { return a *= k; }

    friend bool operator==(const Vec2& a, const Vec2& b) { return a.x == b.x && a.y == b.y; }
    friend bool operator!=(const Vec2& a, const Vec2& b) { return !(a == b); }
    friend bool operator<(const Vec2& a, const Vec2& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    }

    friend std::ostream& operator<<(std::ostream& os, const Vec2& v) {
        return os << '(' << v.x << ", " << v.y << ')';
    }
};

int main() {
    Vec2 a{1, 2}, b{3, -1};
    assert((a + b) == (Vec2{4, 1}));
    assert((a - b) == (Vec2{-2, 3}));
    assert((b * 3) == (Vec2{9, -3}));
    assert(a < b);

    std::cout << "operator_overloading tests passed\n";
    return 0;
}
