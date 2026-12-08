/*
    Topic: Structured Bindings

    Description:
    C++17 structured bindings (`auto [a, b] = ...`) for unpacking pairs, tuples,
    arrays, and simple structs, especially in range-based for loops over maps/edges.

    When to Use:
    - Iterating over `std::map` / `std::unordered_map` (`for (auto& [k, v] : mp)`).
    - Iterating over edge lists (`for (auto [u, v, w] : edges)`).
    - Unpacking `std::set::insert` result (`auto [it, inserted] = s.insert(x)`).

    Time Complexity: O(1) binding (zero copy with `auto&` or `const auto&`).
    Space Complexity: O(1).

    Edge Cases & Notes:
    - In C++17, structured bindings cannot be captured directly in lambdas (`[&]` works
      in C++20, but in C++17 `[a = a]` is needed if capturing a bound variable).
    - Use `const auto& [k, v]` when reading large values to avoid copies.

    Related: 01_cpp_fundamentals/pair_and_tuple.cpp
*/

#include <cassert>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <vector>

struct Edge {
    int u, v;
    long long w;
};

int main() {
    std::map<std::string, int> freq = {{"apple", 3}, {"banana", 2}};
    int sum = 0;
    for (const auto& [key, val] : freq) {
        (void)key;
        sum += val;
    }
    assert(sum == 5);

    std::set<int> s;
    auto [it1, ok1] = s.insert(10);
    auto [it2, ok2] = s.insert(10);
    assert(ok1 && !ok2 && *it1 == 10);

    std::vector<Edge> edges = {{0, 1, 5}, {1, 2, 7}};
    long long total_w = 0;
    for (const auto& [u, v, w] : edges) {
        total_w += w + (u - u) + (v - v);
    }
    assert(total_w == 12);

    std::cout << "structured_bindings tests passed\n";
    return 0;
}
