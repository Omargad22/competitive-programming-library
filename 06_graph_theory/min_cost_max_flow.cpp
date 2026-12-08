/*
    Algorithm: Min-Cost Max-Flow (SPFA / Bellman-Ford + Successive Shortest Path)

    Description:
    Finds the maximum flow from `s` to `t` with minimum total cost (sum of flow * cost)
    using successive shortest augmenting paths in the residual graph.

    When to Use:
    - Assignment problems, transportation/scheduling with costs, k-disjoint paths of min cost.

    Time Complexity: O(F * E) worst-case, much faster in practice (or O(F * E log V) with Johnson potentials).
    Space Complexity: O(V + E).

    Edge Cases & Notes:
    - Handles negative edge costs (as long as no initial negative cycles exist).
    - Pass `flow_limit` if you only need min-cost flow of a specific amount K.

    Related: 06_graph_theory/max_flow_dinic_edmonds_karp.cpp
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

struct MCMF {
    struct Edge {
        int to, rev;
        ll cap, cost;
    };

    static constexpr ll INF = 4e18;
    int n;
    vector<vector<Edge>> adj;

    explicit MCMF(int n_) : n(n_), adj(n_) {}

    void add_edge(int u, int v, ll cap, ll cost) {
        adj[u].push_back({v, static_cast<int>(adj[v].size()), cap, cost});
        adj[v].push_back({u, static_cast<int>(adj[u].size()) - 1, 0, -cost});
    }

    // Returns {total_flow, total_cost}
    pair<ll, ll> min_cost_max_flow(int s, int t, ll flow_limit = INF) {
        ll flow = 0, cost = 0;
        vector<ll> dist(n);
        vector<int> pv(n), pe(n);
        vector<bool> in_q(n);

        while (flow < flow_limit) {
            fill(all(dist), INF);
            fill(all(in_q), false);
            queue<int> q;
            dist[s] = 0;
            q.push(s);
            in_q[s] = true;

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                in_q[u] = false;
                for (int i = 0; i < static_cast<int>(adj[u].size()); ++i) {
                    const auto& e = adj[u][i];
                    if (e.cap > 0 && dist[u] + e.cost < dist[e.to]) {
                        dist[e.to] = dist[u] + e.cost;
                        pv[e.to] = u;
                        pe[e.to] = i;
                        if (!in_q[e.to]) {
                            q.push(e.to);
                            in_q[e.to] = true;
                        }
                    }
                }
            }
            if (dist[t] >= INF) break;

            ll push = flow_limit - flow;
            for (int v = t; v != s; v = pv[v]) {
                push = min(push, adj[pv[v]][pe[v]].cap);
            }
            flow += push;
            cost += push * dist[t];
            for (int v = t; v != s; v = pv[v]) {
                auto& e = adj[pv[v]][pe[v]];
                e.cap -= push;
                adj[v][e.rev].cap += push;
            }
        }
        return {flow, cost};
    }
};

int main() {
    MCMF mcmf(4);
    mcmf.add_edge(0, 1, 2, 1);
    mcmf.add_edge(0, 2, 1, 2);
    mcmf.add_edge(1, 2, 1, 1);
    mcmf.add_edge(1, 3, 1, 3);
    mcmf.add_edge(2, 3, 2, 1);

    auto [f, c] = mcmf.min_cost_max_flow(0, 3);
    // Path 0->1->2->3 (flow 1, cost 3), 0->1->3 (flow 1, cost 4), 0->2->3 (flow 1, cost 3) => flow 3, cost 10
    assert(f == 3 && c == 10);

    cout << "min_cost_max_flow tests passed\n";
    return 0;
}
