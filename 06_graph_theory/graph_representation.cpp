/*
    Topic: Graph Representation (Adjacency List, Edge List, CSR / Forward Star)

    Description:
    Three standard graph representations in C++ CP:
    1. Adjacency List (`vector<vector<int>>` / `vector<vector<pair<int, long long>>>`).
    2. Edge List (`vector<Edge>`) for Kruskal / Bellman-Ford.
    3. Compressed Sparse Row (CSR) for ultra-fast cache-friendly traversal when V, E ~ 10^6.

    When to Use:
    - Adjacency List: default for 95% of graph problems.
    - CSR: tight memory/time limits with millions of edges.

    Time Complexity: O(V + E) construction and full traversal.
    Space Complexity: O(V + E).

    Edge Cases & Notes:
    - Handle 0-based vs 1-based vertex indexing consistently.
    - For undirected graphs, add both (u, v) and (v, u).

    Related: 06_graph_theory/dfs_and_bfs.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

struct CSRGraph {
    int n;
    std::vector<int> head, to, nxt;

    CSRGraph(int n_, int m_reserve = 0) : n(n_), head(n_, -1) {
        to.reserve(m_reserve);
        nxt.reserve(m_reserve);
    }

    void add_edge(int u, int v) {
        to.push_back(v);
        nxt.push_back(head[u]);
        head[u] = static_cast<int>(to.size()) - 1;
    }

    int degree(int u) const {
        int cnt = 0;
        for (int e = head[u]; e != -1; e = nxt[e]) ++cnt;
        return cnt;
    }
};

int main() {
    CSRGraph g(4, 4);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    g.add_edge(1, 3);
    assert(g.degree(0) == 2);
    assert(g.degree(1) == 1);
    assert(g.degree(3) == 0);

    std::cout << "graph_representation tests passed\n";
    return 0;
}
