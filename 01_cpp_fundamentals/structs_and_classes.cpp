/*
    Topic: Structs and Classes

    Description:
    Lightweight POD-like structs for competitive programming: aggregate initialization,
    member initializers, and methods without unnecessary OOP boilerplate.

    When to Use:
    - Representing edges, events, intervals, 2D points, or Segment Tree nodes.

    Time Complexity: O(1) construction/access.
    Space Complexity: Sum of member sizes (+ alignment padding).

    Edge Cases & Notes:
    - Order members from largest alignment to smallest (e.g., long long before int/bool)
      to minimize struct padding when storing millions of elements.

    Related: 01_cpp_fundamentals/operator_overloading.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct Edge {
    long long w;
    int u;
    int v;

    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

struct Interval {
    int l = 0;
    int r = 0;
    int id = -1;

    int length() const { return r - l + 1; }
    bool contains(int x) const { return l <= x && x <= r; }
};

int main() {
    std::vector<Edge> edges = {{10, 0, 1}, {3, 1, 2}, {7, 0, 2}};
    std::sort(edges.begin(), edges.end());
    assert(edges[0].w == 3 && edges[1].w == 7 && edges[2].w == 10);

    Interval iv{2, 8, 0};
    assert(iv.length() == 7);
    assert(iv.contains(5) && !iv.contains(9));

    std::cout << "structs_and_classes tests passed\n";
    return 0;
}
