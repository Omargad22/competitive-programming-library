/*
    Algorithm: Lowest Common Ancestor (Binary Lifting)

    Description:
    Precomputes `up[k][u]` (2^k-th ancestor of u) in O(N log N) time to answer:
    - kth_ancestor(u, k) in O(log N).
    - lca(u, v) in O(log N).
    - dist(u, v) in O(log N).

    When to Use:
    - Tree path queries, distance queries, jump pointers on trees.

    Time Complexity: O(N log N) build, O(log N) per query.
    Space Complexity: O(N log N).

    Edge Cases & Notes:
    - Root's parent is itself (`up[0][root] = root`) so jumping past the root stays at root.
    - LOG = 20 handles N up to 10^6.

    Related: 06_graph_theory/euler_tour_and_tree_diameter.cpp, 05_data_structures/heavy_light_decomposition.cpp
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

struct TreeLCA {
    int n, LOG;
    vector<vector<int>> adj, up;
    vector<int> depth;

    explicit TreeLCA(int n_) : n(n_), LOG(1), adj(n_), depth(n_, 0) {
        while ((1 << LOG) <= n) ++LOG;
        up.assign(LOG, vector<int>(n_, 0));
    }

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u, int p) {
        up[0][u] = p;
        for (int k = 1; k < LOG; ++k) {
            up[k][u] = up[k - 1][up[k - 1][u]];
        }
        for (int v : adj[u]) {
            if (v != p) {
                depth[v] = depth[u] + 1;
                dfs(v, u);
            }
        }
    }

    void build(int root = 0) {
        depth[root] = 0;
        dfs(root, root);
    }

    int kth_ancestor(int u, int k) const {
        for (int b = 0; b < LOG; ++b) {
            if (k & (1 << b)) u = up[b][u];
        }
        return u;
    }

    int lca(int u, int v) const {
        if (depth[u] < depth[v]) swap(u, v);
        u = kth_ancestor(u, depth[u] - depth[v]);
        if (u == v) return u;
        for (int b = LOG - 1; b >= 0; --b) {
            if (up[b][u] != up[b][v]) {
                u = up[b][u];
                v = up[b][v];
            }
        }
        return up[0][u];
    }

    int dist(int u, int v) const {
        return depth[u] + depth[v] - 2 * depth[lca(u, v)];
    }
};

int main() {
    TreeLCA tree(6);
    tree.add_edge(0, 1);
    tree.add_edge(0, 2);
    tree.add_edge(1, 3);
    tree.add_edge(1, 4);
    tree.add_edge(4, 5);
    tree.build(0);

    assert(tree.lca(3, 5) == 1);
    assert(tree.lca(3, 2) == 0);
    assert(tree.dist(3, 5) == 3);
    assert(tree.kth_ancestor(5, 2) == 1);

    cout << "lca_binary_lifting tests passed\n";
    return 0;
}
