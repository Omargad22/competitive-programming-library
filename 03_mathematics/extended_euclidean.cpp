/*
    Algorithm: Extended Euclidean Algorithm & Linear Diophantine Equation

    Description:
    Finds integers (x, y) such that a*x + b*y = gcd(a, b).
    Also solves general linear Diophantine equations a*x + b*y = c.

    When to Use:
    - Computing modular inverse when modulus is NOT prime (only requires gcd(a, m) == 1).
    - Solving a*x + b*y = c and finding solutions in a given range.

    Time Complexity: O(log(min(a, b)))
    Space Complexity: O(1) (iterative) or O(log(min(a, b))) (recursive)

    Edge Cases & Notes:
    - a*x + b*y = c has a solution iff c % gcd(a, b) == 0.
    - Handle a == 0 && b == 0 separately for Diophantine equations.

    Related: 03_mathematics/chinese_remainder_theorem.cpp, 03_mathematics/modular_inverse.cpp
*/

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <tuple>

// Returns {g, x, y} such that a*x + b*y = g = gcd(|a|, |b|)
std::tuple<long long, long long, long long> ext_gcd(long long a, long long b) {
    long long x0 = 1, y0 = 0;
    long long x1 = 0, y1 = 1;
    while (b != 0) {
        long long q = a / b;
        a -= q * b; std::swap(a, b);
        x0 -= q * x1; std::swap(x0, x1);
        y0 -= q * y1; std::swap(y0, y1);
    }
    if (a < 0) {
        a = -a;
        x0 = -x0;
        y0 = -y0;
    }
    return {a, x0, y0};
}

// Solves a*x + b*y = c. Returns false if no solution exists.
bool solve_diophantine(long long a, long long b, long long c,
                       long long& x, long long& y, long long& g) {
    if (a == 0 && b == 0) {
        g = 0;
        x = y = 0;
        return c == 0;
    }
    auto [gg, x0, y0] = ext_gcd(a, b);
    g = gg;
    if (c % g != 0) return false;
    x = x0 * (c / g);
    y = y0 * (c / g);
    return true;
}

int main() {
    auto [g, x, y] = ext_gcd(30, 20);
    assert(g == 10 && 30 * x + 20 * y == 10);

    long long dx, dy, dg;
    assert(solve_diophantine(6, 10, 14, dx, dy, dg));
    assert(dg == 2 && 6 * dx + 10 * dy == 14);
    assert(!solve_diophantine(6, 10, 15, dx, dy, dg));

    std::cout << "extended_euclidean tests passed\n";
    return 0;
}
