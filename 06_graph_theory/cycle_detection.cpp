/*
    Algorithm: Cycle Detection (Directed & Undirected Graphs)

    Description:
    1. Directed graph: 3-color DFS (0 = unvisited, 1 = on stack, 2 = done) + cycle extraction.
    2. Undirected graph: DFS tracking parent vertex (edge to visited non-parent => cycle).

    When to Use:
    - Checking if a graph is a DAG or tree, or printing any cycle.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Self-loops (u -> u) and parallel edges in undirected graphs:
      For parallel edges in undirected graphs, track `parent_edge_id` instead of `parent_vertex`.

    Related: 06_graph_theory/topological_sort.cpp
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

bool has_cycle_directed(int n, const vector<vector<int>>& adj,
                        vector<int>* cycle_out = nullptr) {
    vector<int> color(n, 0), parent(n, -1);
    int cyc_start = -1, cyc_end = -1;

    auto dfs = [&](auto&& self, int u) -> bool {
        color[u] = 1;
        for (int v : adj[u]) {
            if (color[v] == 1) {
                cyc_start = v;
                cyc_end = u;
                return true;
            }
            if (color[v] == 0) {
                parent[v] = u;
                if (self(self, v)) return true;
            }
        }
        color[u] = 2;
        return false;
    };

    for (int i = 0; i < n; ++i) {
        if (color[i] == 0 && dfs(dfs, i)) {
            if (cycle_out) {
                cycle_out->clear();
                cycle_out->push_back(cyc_start);
                for (int cur = cyc_end; cur != cyc_start; cur = parent[cur]) {
                    cycle_out->push_back(cur);
                }
                cycle_out->push_back(cyc_start);
                reverse(cycle_out->begin(), cycle_out->end());
            }
            return true;
        }
    }
    return false;
}

bool has_cycle_undirected(int n, const vector<vector<int>>& adj) {
    vector<bool> vis(n, false);
    auto dfs = [&](auto&& self, int u, int p) -> bool {
        vis[u] = true;
        for (int v : adj[u]) {
            if (v == p) continue;
            if (vis[v] || self(self, v, u)) return true;
        }
        return false;
    };
    for (int i = 0; i < n; ++i) {
        if (!vis[i] && dfs(dfs, i, -1)) return true;
    }
    return false;
}

int main() {
    vector<vector<int>> dag = {{1}, {2}, {}};
    assert(!has_cycle_directed(3, dag));

    vector<vector<int>> cyc_g = {{1}, {2}, {0}};
    vector<int> cyc;
    assert(has_cycle_directed(3, cyc_g, &cyc));
    assert(cyc.size() == 4 && cyc.front() == cyc.back());

    vector<vector<int>> tree = {{1, 2}, {0}, {0}};
    assert(!has_cycle_undirected(3, tree));
    tree[1].push_back(2);
    tree[2].push_back(1);
    assert(has_cycle_undirected(3, tree));

    cout << "cycle_detection tests passed\n";
    return 0;
}
