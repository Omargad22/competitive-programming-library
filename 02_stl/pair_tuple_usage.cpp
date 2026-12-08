/*
    Topic: Pair and Tuple in STL

    Description:
    Using std::pair and std::tuple inside STL containers (vectors, priority queues,
    sets) and algorithms (minmax, lexicographical sorting).

    When to Use:
    - Storing `(dist, vertex)` in Dijkstra or `(l, r, id)` in offline queries.

    Time Complexity: O(1) construction/access.
    Space Complexity: O(1) per element.

    Edge Cases & Notes:
    - `std::minmax({a, b, c})` returns `pair<T, T>` in O(N).
    - Prefer `emplace_back(x, y)` over `push_back(make_pair(x, y))`.

    Related: 01_cpp_fundamentals/pair_and_tuple.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

int main() {
    std::vector<std::tuple<int, int, int>> queries;
    queries.emplace_back(2, 5, 0);
    queries.emplace_back(1, 10, 1);
    queries.emplace_back(1, 3, 2);

    std::sort(queries.begin(), queries.end());
    auto [l0, r0, id0] = queries[0];
    assert(l0 == 1 && r0 == 3 && id0 == 2);

    auto [mn, mx] = std::minmax({5, 1, 9, 3});
    assert(mn == 1 && mx == 9);

    std::cout << "pair_tuple_usage tests passed\n";
    return 0;
}
