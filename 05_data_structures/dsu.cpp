/*
    Algorithm: Disjoint Set Union (DSU / Union-Find)

    Description:
    Maintains a partition of {0, ..., n-1} into disjoint sets supporting:
    - find(x): returns representative of x's set (with path compression).
    - unite(a, b): merges sets of a and b (with union by size).

    When to Use:
    - Dynamic connectivity (edge insertions only), Kruskal's MST, connected components.

    Time Complexity: O(alpha(N)) amortized per operation (~O(1)).
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Iterative `find` with path halving avoids stack overflow on deep trees.
    - `parent_or_size[root]` is `-size`, and for non-roots `>= 0` is parent.

    Related: 05_data_structures/dsu_rollback.cpp, 06_graph_theory/mst_kruskal_prim.cpp
*/

#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

struct DSU {
    std::vector<int> p;
    int components;

    explicit DSU(int n) : p(n, -1), components(n) {}

    int find(int x) {
        while (p[x] >= 0) {
            if (p[p[x]] >= 0) p[x] = p[p[x]]; // path halving
            x = p[x];
        }
        return x;
    }

    bool same(int a, int b) { return find(a) == find(b); }

    int size(int x) { return -p[find(x)]; }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) std::swap(a, b); // a has larger size (more negative)
        p[a] += p[b];
        p[b] = a;
        --components;
        return true;
    }
};

int main() {
    DSU dsu(5);
    assert(dsu.components == 5);
    assert(dsu.unite(0, 1));
    assert(dsu.unite(1, 2));
    assert(!dsu.unite(0, 2));
    assert(dsu.same(0, 2) && dsu.size(0) == 3 && dsu.components == 3);

    std::cout << "dsu tests passed\n";
    return 0;
}
