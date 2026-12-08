/*
    Algorithm: Bridges, Articulation Points, and Biconnected Components (Tarjan)

    Description:
    Finds all Bridges (cut-edges) and Articulation Points (cut-vertices) in an
    undirected graph in O(V + E) time using DFS entry times `tin[]` and `low[]`.

    When to Use:
    - Network reliability, 2-edge-connected components (Bridge Tree),
      biconnected components (Block-Cut Tree).

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Track `parent_edge_id` (not `parent_vertex`) so parallel edges between (u, v)
      are NOT falsely classified as bridges!
    - Root vertex is an articulation point iff it has >= 2 DFS tree children.

    Related: 06_graph_theory/scc_kosaraju_tarjan.cpp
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

struct BridgesAndCutPoints {
    int n, timer = 0;
    vector<vector<pair<int, int>>> adj; // {v, edge_id}
    vector<int> tin, low;
    vector<bool> is_cut;
    vector<int> bridges; // edge IDs

    explicit BridgesAndCutPoints(int n_) : n(n_), adj(n_), tin(n_, -1), low(n_, 0), is_cut(n_, false) {}

    int edge_cnt = 0;
    void add_edge(int u, int v) {
        adj[u].emplace_back(v, edge_cnt);
        adj[v].emplace_back(u, edge_cnt);
        ++edge_cnt;
    }

    void dfs(int u, int pe) {
        tin[u] = low[u] = timer++;
        int children = 0;
        for (auto [v, eid] : adj[u]) {
            if (eid == pe) continue;
            if (tin[v] != -1) {
                low[u] = min(low[u], tin[v]);
            } else {
                ++children;
                dfs(v, eid);
                low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) bridges.push_back(eid);
                if (pe != -1 && low[v] >= tin[u]) is_cut[u] = true;
            }
        }
        if (pe == -1 && children > 1) is_cut[u] = true;
    }

    void run() {
        for (int i = 0; i < n; ++i) {
            if (tin[i] == -1) dfs(i, -1);
        }
    }
};

int main() {
    // Triangle 0-1-2, bridge 2-3, triangle 3-4-5
    BridgesAndCutPoints g(6);
    g.add_edge(0, 1); g.add_edge(1, 2); g.add_edge(2, 0);
    g.add_edge(2, 3); // eid = 3
    g.add_edge(3, 4); g.add_edge(4, 5); g.add_edge(5, 3);
    g.run();

    assert((g.bridges == vector<int>{3}));
    assert(!g.is_cut[0] && !g.is_cut[1] && g.is_cut[2] && g.is_cut[3] && !g.is_cut[4]);

    cout << "bridges_and_articulation_points tests passed\n";
    return 0;
}
