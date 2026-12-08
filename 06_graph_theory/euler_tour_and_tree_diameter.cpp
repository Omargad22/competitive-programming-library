/*
    Algorithm: Euler Tour (Subtree Flattening) & Tree Diameter

    Description:
    1. Euler Tour: Maps each vertex u to an entry/exit interval [tin[u], tout[u]]
       so every subtree becomes a contiguous array range (for BIT/SegTree).
    2. Tree Diameter: Finds the longest path in a tree (and its endpoints) using
       two BFS/DFS passes in O(N).

    When to Use:
    - Subtree sum/update queries (Euler Tour + Fenwick/SegTree).
    - Tree center, radius, and diameter queries.

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Two-BFS tree diameter ONLY works for non-negative edge weights! For negative
      edge weights, use Tree DP.

    Related: 06_graph_theory/lca_binary_lifting.cpp, 07_dynamic_programming/tree_and_rerooting_dp.cpp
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

struct EulerTour {
    int n, timer = 0;
    vector<int> tin, tout, order;

    EulerTour(int n_, const vector<vector<int>>& adj, int root = 0)
        : n(n_), tin(n_, 0), tout(n_, 0) {
        order.reserve(n_);
        dfs(root, -1, adj);
    }

    void dfs(int u, int p, const vector<vector<int>>& adj) {
        tin[u] = timer++;
        order.push_back(u);
        for (int v : adj[u]) {
            if (v != p) dfs(v, u, adj);
        }
        tout[u] = timer - 1; // inclusive subtree range [tin[u], tout[u]]
    }

    bool is_ancestor(int u, int v) const {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }
};

// Returns {diameter_length, u, v}
tuple<int, int, int> tree_diameter(int n, const vector<vector<int>>& adj) {
    auto bfs_farthest = [&](int src) -> pair<int, int> {
        vector<int> d(n, -1);
        queue<int> q;
        d[src] = 0;
        q.push(src);
        int far = src;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (d[u] > d[far]) far = u;
            for (int v : adj[u]) {
                if (d[v] == -1) {
                    d[v] = d[u] + 1;
                    q.push(v);
                }
            }
        }
        return {far, d[far]};
    };
    auto [u, _] = bfs_farthest(0);
    auto [v, diam] = bfs_farthest(u);
    return {diam, u, v};
}

int main() {
    vector<vector<int>> adj(5);
    auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    add(0, 1); add(0, 2); add(1, 3); add(1, 4);

    EulerTour et(5, adj, 0);
    assert(et.is_ancestor(1, 3) && et.is_ancestor(1, 4) && !et.is_ancestor(1, 2));
    assert(et.tout[1] - et.tin[1] + 1 == 3);

    auto [diam, u, v] = tree_diameter(5, adj);
    assert(diam == 3);
    (void)u; (void)v;

    cout << "euler_tour_and_tree_diameter tests passed\n";
    return 0;
}
