/*
    Algorithm: Max Flow & Min Cut (Dinic's Algorithm)

    Description:
    Dinic's algorithm computes Maximum Flow (and Minimum s-t Cut via residual
    reachability) using BFS level graphs and DFS blocking flows with current-arc
    optimization `ptr[]`.

    When to Use:
    - Max flow / min cut, bipartite matching, project selection (closure), edge-disjoint paths.

    Time Complexity:
    - General networks: O(V^2 * E)
    - Unit-capacity / Bipartite networks: O(E * sqrt(V))

    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Use `long long` for capacities and flow!
    - Always include `ptr[u]` current-arc optimization; without it Dinic degrades to O(V^2 E^2).
    - Min-cut edges: edges (u, v) with original cap > 0 where `level[u] != -1` and `level[v] == -1`.

    Related: 06_graph_theory/min_cost_max_flow.cpp, 06_graph_theory/bipartite_matching_hopcroft_karp.cpp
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

struct Dinic {
    struct Edge {
        int to, rev;
        ll cap;
    };

    static constexpr ll INF = 4e18;
    int n;
    vector<vector<Edge>> adj;
    vector<int> level, ptr;

    explicit Dinic(int n_) : n(n_), adj(n_), level(n_), ptr(n_) {}

    void add_edge(int u, int v, ll cap) {
        adj[u].push_back({v, static_cast<int>(adj[v].size()), cap});
        adj[v].push_back({u, static_cast<int>(adj[u].size()) - 1, 0});
    }

    bool bfs(int s, int t) {
        fill(all(level), -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const auto& e : adj[u]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] != -1;
    }

    ll dfs(int u, int t, ll pushed) {
        if (pushed == 0 || u == t) return pushed;
        for (int& cid = ptr[u]; cid < static_cast<int>(adj[u].size()); ++cid) {
            auto& e = adj[u][cid];
            if (e.cap == 0 || level[e.to] != level[u] + 1) continue;
            ll tr = dfs(e.to, t, min(pushed, e.cap));
            if (tr == 0) continue;
            e.cap -= tr;
            adj[e.to][e.rev].cap += tr;
            return tr;
        }
        return 0;
    }

    ll max_flow(int s, int t) {
        ll flow = 0;
        while (bfs(s, t)) {
            fill(all(ptr), 0);
            while (ll pushed = dfs(s, t, INF)) {
                flow += pushed;
            }
        }
        return flow;
    }
};

int main() {
    Dinic d(4);
    d.add_edge(0, 1, 3);
    d.add_edge(0, 2, 2);
    d.add_edge(1, 2, 1);
    d.add_edge(1, 3, 2);
    d.add_edge(2, 3, 3);
    assert(d.max_flow(0, 3) == 5);

    cout << "max_flow_dinic_edmonds_karp tests passed\n";
    return 0;
}
