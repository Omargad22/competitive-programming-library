/*
    Algorithm: Heavy-Light Decomposition (HLD)

    Description:
    Decomposes a tree into heavy and light chains so any path (u, v) is covered
    by at most O(log N) contiguous segments in Euler-tour order (`pos[]`),
    supporting path updates/queries and subtree updates/queries with a Segment Tree.

    When to Use:
    - Path sum / max / update queries on trees, subtree queries, fast LCA.

    Time Complexity: O(N) decomposition, O(log^2 N) per path query (O(log N) for subtree).
    Space Complexity: O(N).

    Edge Cases & Notes:
    - For edge-weighted trees, store edge weights on the deeper endpoint (`child`)
      and exclude the LCA node itself when querying a path (`pos[u] + 1` at the last step).
    - Iterative or recursive `dfs_sz` / `dfs_hld` (for N <= 10^5).

    Related: 05_data_structures/segment_tree.cpp, 06_graph_theory/lca_binary_lifting.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct HLD {
    int n, timer = 0;
    std::vector<std::vector<int>> adj;
    std::vector<int> parent, depth, heavy, head, pos, sz;
    std::vector<long long> seg; // simple iterative segtree for sum

    explicit HLD(int n_)
        : n(n_), adj(n_), parent(n_, -1), depth(n_, 0),
          heavy(n_, -1), head(n_, 0), pos(n_, 0), sz(n_, 0), seg(2 * n_, 0) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int dfs_sz(int u, int p) {
        parent[u] = p;
        sz[u] = 1;
        int max_c = 0;
        for (int v : adj[u]) {
            if (v == p) continue;
            depth[v] = depth[u] + 1;
            int c_sz = dfs_sz(v, u);
            sz[u] += c_sz;
            if (c_sz > max_c) {
                max_c = c_sz;
                heavy[u] = v;
            }
        }
        return sz[u];
    }

    void dfs_hld(int u, int h) {
        head[u] = h;
        pos[u] = timer++;
        if (heavy[u] != -1) dfs_hld(heavy[u], h);
        for (int v : adj[u]) {
            if (v != parent[u] && v != heavy[u]) {
                dfs_hld(v, v);
            }
        }
    }

    void build(int root = 0, const std::vector<long long>& vals = {}) {
        dfs_sz(root, -1);
        dfs_hld(root, root);
        if (!vals.empty()) {
            for (int u = 0; u < n; ++u) seg[n + pos[u]] = vals[u];
            for (int i = n - 1; i > 0; --i) seg[i] = seg[i << 1] + seg[i << 1 | 1];
        }
    }

    void seg_update(int p, long long val) {
        for (seg[p += n] = val; p > 1; p >>= 1) seg[p >> 1] = seg[p] + seg[p ^ 1];
    }

    long long seg_query(int l, int r) const { // inclusive [l, r]
        long long res = 0;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res += seg[l++];
            if (r & 1) res += seg[--r];
        }
        return res;
    }

    void update_node(int u, long long val) { seg_update(pos[u], val); }

    long long query_path(int u, int v) const {
        long long res = 0;
        while (head[u] != head[v]) {
            if (depth[head[u]] > depth[head[v]]) std::swap(u, v);
            res += seg_query(pos[head[v]], pos[v]);
            v = parent[head[v]];
        }
        if (depth[u] > depth[v]) std::swap(u, v);
        res += seg_query(pos[u], pos[v]);
        return res;
    }

    long long query_subtree(int u) const {
        return seg_query(pos[u], pos[u] + sz[u] - 1);
    }
};

int main() {
    HLD hld(5);
    hld.add_edge(0, 1);
    hld.add_edge(0, 2);
    hld.add_edge(1, 3);
    hld.add_edge(1, 4);
    hld.build(0, {10, 20, 30, 40, 50});

    assert(hld.query_path(3, 2) == 40 + 20 + 10 + 30);
    assert(hld.query_subtree(1) == 20 + 40 + 50);
    hld.update_node(1, 100);
    assert(hld.query_path(3, 4) == 40 + 100 + 50);

    std::cout << "heavy_light_decomposition tests passed\n";
    return 0;
}
