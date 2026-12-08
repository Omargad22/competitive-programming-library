/*
    Algorithm: Virtual Tree (Auxiliary Tree)

    Description:
    Given a subset of K marked vertices in a tree of size N, builds a compressed
    tree of size <= 2*K containing all marked vertices and their pairwise LCAs
    in O(K log K) time.

    When to Use:
    - Tree DP / distance queries on subsets of vertices where sum(K) <= 2e5.

    Time Complexity: O(N log N) precomputation, O(K log K) per query set.
    Space Complexity: O(N log N) precomputation, O(K) per virtual tree.

    Edge Cases & Notes:
    - Sort marked vertices by `tin[u]`, deduplicate, insert `lca(a[i], a[i+1])`,
      re-sort by `tin`, and deduplicate again.
    - Connect using a stack maintaining the rightmost root-to-leaf chain.

    Related: 06_graph_theory/lca_binary_lifting.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct VirtualTreeHelper {
    int n, LOG, timer = 0;
    std::vector<std::vector<int>> adj, up;
    std::vector<int> tin, tout, depth;

    explicit VirtualTreeHelper(int n_) : n(n_), LOG(1), adj(n_), tin(n_), tout(n_), depth(n_, 0) {
        while ((1 << LOG) <= n) ++LOG;
        up.assign(LOG, std::vector<int>(n_, 0));
    }

    void add_edge(int u, int v) { adj[u].push_back(v); adj[v].push_back(u); }

    void dfs(int u, int p) {
        tin[u] = timer++;
        up[0][u] = p;
        for (int k = 1; k < LOG; ++k) up[k][u] = up[k - 1][up[k - 1][u]];
        for (int v : adj[u]) {
            if (v != p) { depth[v] = depth[u] + 1; dfs(v, u); }
        }
        tout[u] = timer - 1;
    }

    void init(int root = 0) { dfs(root, root); }

    bool is_anc(int u, int v) const { return tin[u] <= tin[v] && tout[v] <= tout[u]; }

    int lca(int u, int v) const {
        if (is_anc(u, v)) return u;
        if (is_anc(v, u)) return v;
        for (int k = LOG - 1; k >= 0; --k) {
            if (!is_anc(up[k][u], v)) u = up[k][u];
        }
        return up[0][u];
    }

    // Returns {root, list_of_{parent, child}_directed_edges}
    std::pair<int, std::vector<std::pair<int, int>>> build_virtual_tree(std::vector<int> nodes) const {
        if (nodes.empty()) return {-1, {}};
        auto cmp = [&](int a, int b) { return tin[a] < tin[b]; };
        std::sort(nodes.begin(), nodes.end(), cmp);
        nodes.erase(std::unique(nodes.begin(), nodes.end()), nodes.end());

        int k = static_cast<int>(nodes.size());
        for (int i = 0; i + 1 < k; ++i) nodes.push_back(lca(nodes[i], nodes[i + 1]));
        std::sort(nodes.begin(), nodes.end(), cmp);
        nodes.erase(std::unique(nodes.begin(), nodes.end()), nodes.end());

        std::vector<std::pair<int, int>> edges;
        std::vector<int> st = {nodes[0]};
        for (size_t i = 1; i < nodes.size(); ++i) {
            int u = nodes[i];
            while (!is_anc(st.back(), u)) st.pop_back();
            edges.emplace_back(st.back(), u);
            st.push_back(u);
        }
        return {nodes[0], edges};
    }
};

int main() {
    VirtualTreeHelper vt(7);
    vt.add_edge(0, 1); vt.add_edge(0, 2);
    vt.add_edge(1, 3); vt.add_edge(1, 4);
    vt.add_edge(2, 5); vt.add_edge(2, 6);
    vt.init(0);

    auto [root, edges] = vt.build_virtual_tree({3, 4, 6});
    // LCAs add 1 and 0 -> virtual tree has {0, 1, 3, 4, 6} -> 4 edges
    assert(root == 0 && edges.size() == 4);

    std::cout << "virtual_tree tests passed\n";
    return 0;
}
