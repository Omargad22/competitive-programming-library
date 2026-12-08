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

#include <bits/stdc++.h>
using namespace std;

// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;

#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);

#define ll long long
#define ld long double

#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()

#define ON(n, k) ((n) | (1LL << (k)))
#define OFF(n, k) ((n) & ~(1LL << (k)))
#define Flip(n, k) ((n) ^ (1 << (k)))
#define Gray(n) ((n) ^ (n >> 1))
#define isON(n, k) (((n) >> (k)) & 1)

#define fx(s) fixed << setprecision(s)
#define dpp(arr, val) memset(arr, val, sizeof(arr))

#define lcm(a, b) (a / __gcd(a, b)) * b
#define is_power_of_two(n) (n && ((n & n - 1) == 0))

#define endl "\n"

const ll N = 4e5 + 10;
const ll M = 1e2 + 1;
const ll mod = 1e9 + 7;
const ll OO = 0x3f3f3f3f;
const ll Log = 20;
const ll SQ = 317;

int dx[] = {0, 0, 1, -1, 1, 1, -1, -1};
int dy[] = {1, -1, 0, 0, 1, -1, 1, -1};

const double PI = acos(-1);

using cd = complex<double>;
#include <cassert>

struct HLD {
    int n, timer = 0;
    vector<vector<int>> adj;
    vector<int> parent, depth, heavy, head, pos, sz;
    vector<ll> seg; // simple iterative segtree for sum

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

    void build(int root = 0, const vector<ll>& vals = {}) {
        dfs_sz(root, -1);
        dfs_hld(root, root);
        if (!vals.empty()) {
            for (int u = 0; u < n; ++u) seg[n + pos[u]] = vals[u];
            for (int i = n - 1; i > 0; --i) seg[i] = seg[i << 1] + seg[i << 1 | 1];
        }
    }

    void seg_update(int p, ll val) {
        for (seg[p += n] = val; p > 1; p >>= 1) seg[p >> 1] = seg[p] + seg[p ^ 1];
    }

    ll seg_query(int l, int r) const { // inclusive [l, r]
        ll res = 0;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res += seg[l++];
            if (r & 1) res += seg[--r];
        }
        return res;
    }

    void update_node(int u, ll val) { seg_update(pos[u], val); }

    ll query_path(int u, int v) const {
        ll res = 0;
        while (head[u] != head[v]) {
            if (depth[head[u]] > depth[head[v]]) swap(u, v);
            res += seg_query(pos[head[v]], pos[v]);
            v = parent[head[v]];
        }
        if (depth[u] > depth[v]) swap(u, v);
        res += seg_query(pos[u], pos[v]);
        return res;
    }

    ll query_subtree(int u) const {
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

    cout << "heavy_light_decomposition tests passed\n";
    return 0;
}
