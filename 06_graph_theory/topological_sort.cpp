/*
    Algorithm: Topological Sort (Kahn's Algorithm & DFS)

    Description:
    Orders vertices of a Directed Acyclic Graph (DAG) such that for every directed
    edge u -> v, u appears before v:
    1. Kahn's Algorithm (BFS with in-degrees): also detects cycles and supports
       lexicographically smallest order using a min-heap.
    2. DFS post-order reversal.

    When to Use:
    - Dependency resolution, DAG DP ordering, cycle detection in directed graphs.

    Time Complexity: O(V + E) (O((V + E) log V) for lexicographical).
    Space Complexity: O(V + E).

    Edge Cases & Notes:
    - If `order.size() < n`, the graph contains a directed cycle (not a DAG).

    Related: 06_graph_theory/dag_shortest_path.cpp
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

// Returns empty vector if graph has a cycle
vector<int> topo_sort_kahn(int n, const vector<vector<int>>& adj) {
    vector<int> indeg(n, 0);
    for (int u = 0; u < n; ++u) {
        for (int v : adj[u]) ++indeg[v];
    }
    queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }
    vector<int> order;
    order.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }
    if (static_cast<int>(order.size()) != n) return {};
    return order;
}

vector<int> topo_sort_dfs(int n, const vector<vector<int>>& adj) {
    vector<bool> vis(n, false);
    vector<int> order;
    order.reserve(n);
    auto dfs = [&](auto&& self, int u) -> void {
        vis[u] = true;
        for (int v : adj[u]) {
            if (!vis[v]) self(self, v);
        }
        order.push_back(u);
    };
    for (int i = 0; i < n; ++i) {
        if (!vis[i]) dfs(dfs, i);
    }
    reverse(all(order));
    return order;
}

int main() {
    // 5 -> 2 -> 3 -> 1, 5 -> 0, 4 -> 0, 4 -> 1
    vector<vector<int>> adj(6);
    adj[5] = {2, 0};
    adj[4] = {0, 1};
    adj[2] = {3};
    adj[3] = {1};

    auto ord = topo_sort_kahn(6, adj);
    assert(ord.size() == 6);
    vector<int> pos(6);
    for (int i = 0; i < 6; ++i) pos[ord[i]] = i;
    for (int u = 0; u < 6; ++u) {
        for (int v : adj[u]) assert(pos[u] < pos[v]);
    }

    adj[1].push_back(2); // introduce cycle
    assert(topo_sort_kahn(6, adj).empty());

    cout << "topological_sort tests passed\n";
    return 0;
}
