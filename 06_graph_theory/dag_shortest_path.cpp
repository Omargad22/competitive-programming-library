/*
    Algorithm: DAG Shortest & Longest Path

    Description:
    Computes single-source shortest (or longest) paths in a Directed Acyclic Graph
    (even with negative edge weights) in O(V + E) time by relaxing edges in
    topological order.

    When to Use:
    - Shortest/longest path or number of paths in any DAG.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Works with negative weights because there are no cycles!
    - Skip unreachable vertices (`dist[u] == INF`).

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

constexpr ll INF = 4e18;

vector<ll> dag_shortest_path(
    int n, const vector<vector<pair<int, ll>>>& adj, int src) {
    vector<int> indeg(n, 0);
    for (int u = 0; u < n; ++u)
        for (auto [v, _] : adj[u]) ++indeg[v];

    queue<int> q;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0) q.push(i);

    vector<int> topo;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo.push_back(u);
        for (auto [v, _] : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }

    vector<ll> dist(n, INF);
    dist[src] = 0;
    for (int u : topo) {
        if (dist[u] >= INF) continue;
        for (auto [v, w] : adj[u]) {
            dist[v] = min(dist[v], dist[u] + w);
        }
    }
    return dist;
}

int main() {
    vector<vector<pair<int, ll>>> adj(4);
    adj[0].emplace_back(1, 5);
    adj[0].emplace_back(2, 2);
    adj[1].emplace_back(3, -4);
    adj[2].emplace_back(1, 1);
    adj[2].emplace_back(3, 6);

    auto dist = dag_shortest_path(4, adj, 0);
    // 0 -> 2 -> 1 -> 3 = 2 + 1 - 4 = -1
    assert((dist == vector<ll>{0, 3, 2, -1}));

    cout << "dag_shortest_path tests passed\n";
    return 0;
}
