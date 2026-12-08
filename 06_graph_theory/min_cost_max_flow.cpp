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

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

struct MCMF {
    struct Edge {
        int to, rev;
        long long cap, cost;
    };

    static constexpr long long INF = 4e18;
    int n;
    std::vector<std::vector<Edge>> adj;

    explicit MCMF(int n_) : n(n_), adj(n_) {}

    void add_edge(int u, int v, long long cap, long long cost) {
        adj[u].push_back({v, static_cast<int>(adj[v].size()), cap, cost});
        adj[v].push_back({u, static_cast<int>(adj[u].size()) - 1, 0, -cost});
    }

    // Returns {total_flow, total_cost}
    std::pair<long long, long long> min_cost_max_flow(int s, int t, long long flow_limit = INF) {
        long long flow = 0, cost = 0;
        std::vector<long long> dist(n);
        std::vector<int> pv(n), pe(n);
        std::vector<bool> in_q(n);

        while (flow < flow_limit) {
            std::fill(dist.begin(), dist.end(), INF);
            std::fill(in_q.begin(), in_q.end(), false);
            std::queue<int> q;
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

            long long push = flow_limit - flow;
            for (int v = t; v != s; v = pv[v]) {
                push = std::min(push, adj[pv[v]][pe[v]].cap);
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

    std::cout << "min_cost_max_flow tests passed\n";
    return 0;
}
