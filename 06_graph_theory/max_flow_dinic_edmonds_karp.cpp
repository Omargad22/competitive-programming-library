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

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

struct Dinic {
    struct Edge {
        int to, rev;
        long long cap;
    };

    static constexpr long long INF = 4e18;
    int n;
    std::vector<std::vector<Edge>> adj;
    std::vector<int> level, ptr;

    explicit Dinic(int n_) : n(n_), adj(n_), level(n_), ptr(n_) {}

    void add_edge(int u, int v, long long cap) {
        adj[u].push_back({v, static_cast<int>(adj[v].size()), cap});
        adj[v].push_back({u, static_cast<int>(adj[u].size()) - 1, 0});
    }

    bool bfs(int s, int t) {
        std::fill(level.begin(), level.end(), -1);
        level[s] = 0;
        std::queue<int> q;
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

    long long dfs(int u, int t, long long pushed) {
        if (pushed == 0 || u == t) return pushed;
        for (int& cid = ptr[u]; cid < static_cast<int>(adj[u].size()); ++cid) {
            auto& e = adj[u][cid];
            if (e.cap == 0 || level[e.to] != level[u] + 1) continue;
            long long tr = dfs(e.to, t, std::min(pushed, e.cap));
            if (tr == 0) continue;
            e.cap -= tr;
            adj[e.to][e.rev].cap += tr;
            return tr;
        }
        return 0;
    }

    long long max_flow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            std::fill(ptr.begin(), ptr.end(), 0);
            while (long long pushed = dfs(s, t, INF)) {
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

    std::cout << "max_flow_dinic_edmonds_karp tests passed\n";
    return 0;
}
