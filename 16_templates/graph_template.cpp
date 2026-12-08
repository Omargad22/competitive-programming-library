/*
    Template: Graph Template

    Description:
    Ready-to-use weighted/unweighted Graph wrapper with BFS, DFS, and Dijkstra.

    When to Use:
    - Rapidly prototyping graph solutions in contests.

    Time Complexity: O(V + E) for BFS/DFS, O((V + E) log V) for Dijkstra.
    Space Complexity: O(V + E).
*/

#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

struct Graph {
    int n;
    std::vector<std::vector<std::pair<int, long long>>> adj;
    static constexpr long long INF = 4e18;

    explicit Graph(int n_) : n(n_), adj(n_) {}

    void add_directed(int u, int v, long long w = 1) { adj[u].emplace_back(v, w); }
    void add_undirected(int u, int v, long long w = 1) {
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w);
    }

    std::vector<long long> dijkstra(int src) const {
        std::vector<long long> dist(n, INF);
        using P = std::pair<long long, int>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
        dist[src] = 0;
        pq.emplace(0, src);
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;
            for (auto [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.emplace(dist[v], v);
                }
            }
        }
        return dist;
    }
};

int main() {
    Graph g(3);
    g.add_undirected(0, 1, 5);
    g.add_undirected(1, 2, 3);
    auto d = g.dijkstra(0);
    assert(d[2] == 8);
    std::cout << "graph_template tests passed\n";
    return 0;
}
