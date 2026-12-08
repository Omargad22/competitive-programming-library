/*
    Topic: Pair and Tuple

    Description:
    Using std::pair and std::tuple for multi-value returns, lexicographical sorting,
    std::tie unpacking, and std::make_tuple / CTAD in C++17.

    When to Use:
    - Returning multiple values from functions (e.g. Extended GCD, Dijkstra states).
    - Quick lexicographical sorting without defining a custom struct.

    Time Complexity: O(K) for K-element tuple comparison/copy.
    Space Complexity: Sum of element sizes.

    Edge Cases & Notes:
    - std::tie(a, b) = p; creates a tuple of lvalue references; std::ignore skips fields.
    - Note that std::pair and std::tuple have no built-in std::hash in C++17;
      for unordered_map, use a custom hash or encode into uint64_t.

    Related: 01_cpp_fundamentals/structured_bindings.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

std::tuple<int, int, long long> min_max_sum(const std::vector<int>& a) {
    int mn = a[0], mx = a[0];
    long long s = 0;
    for (int x : a) {
        mn = std::min(mn, x);
        mx = std::max(mx, x);
        s += x;
    }
    return {mn, mx, s};
}

int main() {
    std::pair<int, int> p1 = {2, 5};
    std::pair<int, int> p2 = {2, 3};
    assert(p2 < p1); // Lexicographical

    int mn, mx;
    long long total;
    std::tie(mn, mx, total) = min_max_sum({5, 1, 9, 3});
    assert(mn == 1 && mx == 9 && total == 18);

    // std::tie for multi-key comparison
    int a1 = 1, b1 = 5, c1 = 2;
    int a2 = 1, b2 = 5, c2 = 3;
    assert(std::tie(a1, b1, c1) < std::tie(a2, b2, c2));

    std::cout << "pair_and_tuple tests passed\n";
    return 0;
}
