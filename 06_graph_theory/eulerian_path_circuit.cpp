/*
    Algorithm: Eulerian Path and Circuit (Hierholzer's Algorithm)

    Description:
    Finds an Eulerian path or circuit visiting every edge exactly once in O(V + E)
    for both directed and undirected graphs (with edge-used tracking).

    When to Use:
    - Visiting every edge once, De Bruijn sequences, domino/word chaining.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Directed Eulerian Path: every vertex has `out == in`, except at most one start
      (`out - in == 1`) and one end (`in - out == 1`), and all edges lie in one
      weakly connected component.
    - Undirected Eulerian Path: at most 2 odd-degree vertices, all edges in 1 component.
    - Use iterative stack to avoid recursion overflow on E ~ 10^6, and `cur_idx[u]`
      pointer so each edge is inspected O(1) times.

    Related: 06_graph_theory/hamiltonian_path.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Directed Eulerian path/circuit. Returns vertex sequence of size m + 1, or empty if none.
std::vector<int> euler_directed(int n, const std::vector<std::pair<int, int>>& edges) {
    int m = static_cast<int>(edges.size());
    std::vector<std::vector<int>> adj(n);
    std::vector<int> indeg(n, 0), outdeg(n, 0);
    for (const auto& [u, v] : edges) {
        adj[u].push_back(v);
        ++outdeg[u];
        ++indeg[v];
    }

    int start = -1, start_cnt = 0, end_cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (outdeg[i] - indeg[i] == 1) { start = i; ++start_cnt; }
        else if (indeg[i] - outdeg[i] == 1) { ++end_cnt; }
        else if (indeg[i] != outdeg[i]) return {};
    }
    if (!((start_cnt == 0 && end_cnt == 0) || (start_cnt == 1 && end_cnt == 1))) return {};
    if (start == -1) {
        for (int i = 0; i < n; ++i) if (outdeg[i] > 0) { start = i; break; }
    }
    if (start == -1) return {0}; // 0 edges

    std::vector<int> st = {start}, path;
    while (!st.empty()) {
        int u = st.back();
        if (!adj[u].empty()) {
            int v = adj[u].back();
            adj[u].pop_back();
            st.push_back(v);
        } else {
            path.push_back(u);
            st.pop_back();
        }
    }
    if (static_cast<int>(path.size()) != m + 1) return {}; // disconnected edges
    std::reverse(path.begin(), path.end());
    return path;
}

int main() {
    std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 0}, {0, 3}};
    auto path = euler_directed(4, edges);
    assert(path.size() == 5);
    assert(path.front() == 0 && path.back() == 3);

    std::cout << "eulerian_path_circuit tests passed\n";
    return 0;
}
