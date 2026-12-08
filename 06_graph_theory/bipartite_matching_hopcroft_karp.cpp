/*
    Algorithm: Maximum Bipartite Matching (Hopcroft-Karp)

    Description:
    Finds maximum cardinality matching in a bipartite graph (L, R) in O(E sqrt(V))
    time by finding maximal sets of vertex-disjoint shortest augmenting paths via
    BFS + DFS.

    When to Use:
    - Large bipartite matching (V, E up to 2e5), Minimum Vertex Cover (Konig's theorem),
      Maximum Independent Set in bipartite graphs.

    Time Complexity: O(E sqrt(V))
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Left vertices are 0..n_left-1, right vertices are 0..n_right-1.
    - `match_l[u]` stores matched right vertex (or -1), `match_r[v]` stores matched left vertex.

    Related: 06_graph_theory/max_flow_dinic_edmonds_karp.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

struct HopcroftKarp {
    int n_left, n_right;
    std::vector<std::vector<int>> adj;
    std::vector<int> match_l, match_r, dist;

    HopcroftKarp(int nl, int nr)
        : n_left(nl), n_right(nr), adj(nl), match_l(nl, -1), match_r(nr, -1), dist(nl, 0) {}

    void add_edge(int u, int v) { adj[u].push_back(v); }

    bool bfs() {
        std::queue<int> q;
        bool found = false;
        for (int u = 0; u < n_left; ++u) {
            if (match_l[u] == -1) {
                dist[u] = 0;
                q.push(u);
            } else {
                dist[u] = -1;
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                int next_u = match_r[v];
                if (next_u == -1) {
                    found = true;
                } else if (dist[next_u] == -1) {
                    dist[next_u] = dist[u] + 1;
                    q.push(next_u);
                }
            }
        }
        return found;
    }

    bool dfs(int u) {
        for (int v : adj[u]) {
            int next_u = match_r[v];
            if (next_u == -1 || (dist[next_u] == dist[u] + 1 && dfs(next_u))) {
                match_l[u] = v;
                match_r[v] = u;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    }

    int max_matching() {
        int res = 0;
        while (bfs()) {
            for (int u = 0; u < n_left; ++u) {
                if (match_l[u] == -1 && dfs(u)) ++res;
            }
        }
        return res;
    }
};

int main() {
    HopcroftKarp hk(4, 4);
    hk.add_edge(0, 0); hk.add_edge(0, 1);
    hk.add_edge(1, 0);
    hk.add_edge(2, 1); hk.add_edge(2, 2);
    hk.add_edge(3, 2); hk.add_edge(3, 3);
    assert(hk.max_matching() == 4);

    std::cout << "bipartite_matching_hopcroft_karp tests passed\n";
    return 0;
}
