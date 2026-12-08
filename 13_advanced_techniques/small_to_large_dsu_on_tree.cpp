/*
    Algorithm: Small-to-Large Merging & DSU on Tree (Sack)

    Description:
    1. Small-to-Large: When merging sets/maps bottom-up on a tree, always merge
       the smaller container into the larger one (`if (a.size() < b.size()) swap(a, b)`),
       guaranteeing O(N log N) (or O(N log^2 N) with std::set/map) total work!
    2. DSU on Tree (Sack): Keeps the heavy child's data structure in place and
       re-adds light children's subtrees in O(N log N) total time without std::set overhead.

    When to Use:
    - Offline subtree distinct-color / frequency / majority queries on trees.

    Time Complexity: O(N log N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - In DSU on Tree, pass `keep = true` for `heavy[u]` and `keep = false` for light children,
      clearing light children's contributions after computing `ans[u]`.

    Related: 05_data_structures/heavy_light_decomposition.cpp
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

// Example: Count distinct colors in every vertex's subtree using DSU on Tree (Sack)
vector<int> subtree_distinct_colors(int n, const vector<vector<int>>& adj,
                                         const vector<int>& color, int max_color) {
    vector<int> sz(n, 0), heavy(n, -1), tin(n), tout(n), order(n);
    int timer = 0;

    auto dfs_sz = [&](auto&& self, int u, int p) -> void {
        tin[u] = timer;
        order[timer++] = u;
        sz[u] = 1;
        int max_c = 0;
        for (int v : adj[u]) {
            if (v == p) continue;
            self(self, v, u);
            sz[u] += sz[v];
            if (sz[v] > max_c) { max_c = sz[v]; heavy[u] = v; }
        }
        tout[u] = timer - 1;
    };
    dfs_sz(dfs_sz, 0, -1);

    vector<int> cnt(max_color + 1, 0), ans(n, 0);
    int distinct = 0;
    auto add_node = [&](int u, int delta) {
        int c = color[u];
        if (delta == 1) { if (++cnt[c] == 1) ++distinct; }
        else { if (--cnt[c] == 0) --distinct; }
    };

    auto dfs_sack = [&](auto&& self, int u, int p, bool keep) -> void {
        for (int v : adj[u]) {
            if (v != p && v != heavy[u]) self(self, v, u, false);
        }
        if (heavy[u] != -1) self(self, heavy[u], u, true);
        for (int v : adj[u]) {
            if (v != p && v != heavy[u]) {
                for (int t = tin[v]; t <= tout[v]; ++t) add_node(order[t], 1);
            }
        }
        add_node(u, 1);
        ans[u] = distinct;
        if (!keep) {
            for (int t = tin[u]; t <= tout[u]; ++t) add_node(order[t], -1);
        }
    };
    dfs_sack(dfs_sack, 0, -1, true);
    return ans;
}

int main() {
    vector<vector<int>> adj = {{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
    vector<int> color = {1, 2, 1, 2, 3};
    auto ans = subtree_distinct_colors(5, adj, color, 3);
    assert((ans == vector<int>{3, 2, 1, 1, 1}));

    cout << "small_to_large_dsu_on_tree tests passed\n";
    return 0;
}
