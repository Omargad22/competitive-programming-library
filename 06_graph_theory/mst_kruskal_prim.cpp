/*
    Algorithm: Minimum Spanning Tree (Kruskal's & Prim's)

    Description:
    1. Kruskal's Algorithm: Sorts edges by weight and greedily adds edges that
       connect different DSU components.
    2. Prim's Algorithm: Grows MST from vertex 0 using a min-heap.

    When to Use:
    - Kruskal: Sparse graphs, or when edges are already given as an edge list.
    - Prim: Dense graphs (O(V^2) without heap) or adjacency-list graphs.

    Time Complexity:
    - Kruskal: O(E log E)
    - Prim (binary heap): O((V + E) log V)

    Space Complexity: O(V + E).

    Edge Cases & Notes:
    - If graph is disconnected, MST does not exist (Kruskal adds < V - 1 edges);
      both return `INF` / `-1` or handle Minimum Spanning Forest.
    - Use `long long` for total MST weight.

    Related: 05_data_structures/dsu.cpp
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

struct Edge {
    int u, v;
    ll w;
    bool operator<(const Edge& o) const { return w < o.w; }
};

struct DSU {
    vector<int> p;
    explicit DSU(int n) : p(n, -1) {}
    int find(int x) { return p[x] < 0 ? x : (p[x] = find(p[x])); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) swap(a, b);
        p[a] += p[b]; p[b] = a;
        return true;
    }
};

// Returns MST weight, or -1 if graph is disconnected
ll kruskal_mst(int n, vector<Edge> edges) {
    sort(all(edges));
    DSU dsu(n);
    ll total = 0;
    int taken = 0;
    for (const auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            total += e.w;
            ++taken;
        }
    }
    return taken == n - 1 ? total : -1;
}

ll prim_mst(int n, const vector<vector<pair<int, ll>>>& adj) {
    if (n == 0) return 0;
    vector<bool> vis(n, false);
    using P = pair<ll, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    pq.emplace(0, 0);
    ll total = 0;
    int taken = 0;
    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();
        if (vis[u]) continue;
        vis[u] = true;
        total += w;
        ++taken;
        for (auto [v, ew] : adj[u]) {
            if (!vis[v]) pq.emplace(ew, v);
        }
    }
    return taken == n ? total : -1;
}

int main() {
    vector<Edge> edges = {
        {0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}
    };
    vector<vector<pair<int, ll>>> adj(4);
    for (const auto& e : edges) {
        adj[e.u].emplace_back(e.v, e.w);
        adj[e.v].emplace_back(e.u, e.w);
    }
    // MST: (0,2)=1, (1,2)=2, (1,3)=5 => 8
    assert(kruskal_mst(4, edges) == 8);
    assert(prim_mst(4, adj) == 8);

    cout << "mst_kruskal_prim tests passed\n";
    return 0;
}
