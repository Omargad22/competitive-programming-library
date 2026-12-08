/*
    Topic: Useful C++ Tricks

    Description:
    Practical C++17 idioms for competitive programming: std::clamp, std::exchange,
    ceil_div for positive/negative integers, chmin/chmax helpers, and std::all_of/any_of.

    When to Use:
    - Clean DP transitions (`chmin`, `chmax`).
    - Exact integer ceiling division without floating-point precision errors.

    Time Complexity: O(1) for scalar helpers; O(N) for range predicates.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - `(a + b - 1) / b` ONLY works for `a >= 0, b > 0` and can overflow `a + b`.
      Safer positive ceil_div: `a / b + (a % b != 0)` (or handle signs explicitly).
    - Never use `std::pow` for integer powers (precision issues); use binary exponentiation.

    Related: 03_mathematics/integer_sqrt.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

template <class T>
bool chmin(T& a, const T& b) {
    return b < a ? (a = b, true) : false;
}

template <class T>
bool chmax(T& a, const T& b) {
    return a < b ? (a = b, true) : false;
}

long long ceil_div(long long a, long long b) {
    assert(b != 0);
    long long q = a / b;
    long long r = a % b;
    if (r != 0 && ((r > 0) == (b > 0))) ++q;
    return q;
}

long long floor_div(long long a, long long b) {
    assert(b != 0);
    long long q = a / b;
    long long r = a % b;
    if (r != 0 && ((r > 0) != (b > 0))) --q;
    return q;
}

int main() {
    int x = 10;
    assert(chmin(x, 7) && x == 7);
    assert(!chmin(x, 9) && x == 7);
    assert(chmax(x, 12) && x == 12);

    assert(ceil_div(7, 3) == 3);
    assert(ceil_div(-7, 3) == -2);
    assert(floor_div(-7, 3) == -3);
    assert(floor_div(7, -3) == -3);

    assert(std::clamp(15, 0, 10) == 10);

    int prev = std::exchange(x, 99);
    assert(prev == 12 && x == 99);

    std::vector<int> v = {2, 4, 6};
    assert(std::all_of(v.begin(), v.end(), [](int e) { return e % 2 == 0; }));

    std::cout << "useful_cpp_tricks tests passed\n";
    return 0;
}
