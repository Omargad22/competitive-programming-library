/*
    Algorithm: Centroid Decomposition

    Description:
    Recursively finds the centroid of each tree component (a vertex whose removal
    leaves all subtrees of size <= N/2) and builds the Centroid Tree of height O(log N).

    When to Use:
    - Counting paths of length K in a tree, dynamic nearest marked vertex queries
      (every path in the original tree passes through the LCA in the centroid tree).

    Time Complexity: O(N log N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - `removed[c] = true` isolates `c` before recursing into its neighbors.
    - Centroid parent `c_parent[root] = -1`.

    Related: 05_data_structures/heavy_light_decomposition.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

struct CentroidDecomposition {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> sz, c_parent;
    std::vector<bool> removed;

    explicit CentroidDecomposition(int n_)
        : n(n_), adj(n_), sz(n_, 0), c_parent(n_, -1), removed(n_, false) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int get_sz(int u, int p) {
        sz[u] = 1;
        for (int v : adj[u]) {
            if (v != p && !removed[v]) sz[u] += get_sz(v, u);
        }
        return sz[u];
    }

    int get_centroid(int u, int p, int total) {
        for (int v : adj[u]) {
            if (v != p && !removed[v] && sz[v] * 2 > total) {
                return get_centroid(v, u, total);
            }
        }
        return u;
    }

    int build(int entry = 0, int p_centroid = -1) {
        int total = get_sz(entry, -1);
        int c = get_centroid(entry, -1, total);
        removed[c] = true;
        c_parent[c] = p_centroid;
        for (int v : adj[c]) {
            if (!removed[v]) build(v, c);
        }
        return c;
    }
};

int main() {
    // Path graph 0 - 1 - 2 - 3 - 4
    CentroidDecomposition cd(5);
    for (int i = 0; i < 4; ++i) cd.add_edge(i, i + 1);
    int root = cd.build(0);
    assert(root == 2);
    assert(cd.c_parent[2] == -1);
    assert(cd.c_parent[0] != -1 && cd.c_parent[4] != -1);

    std::cout << "centroid_decomposition tests passed\n";
    return 0;
}
