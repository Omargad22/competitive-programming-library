/*
    Algorithm: Bipartite Graph Checking (2-Coloring)

    Description:
    Checks whether an undirected graph can be 2-colored (equivalently, contains
    no odd-length cycles) using BFS.

    When to Use:
    - 2-coloring, checking if maximum bipartite matching applies, odd cycle detection.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Disconnected graphs: loop over all vertices `0..n-1`.
    - Self-loops immediately make a graph non-bipartite.

    Related: 06_graph_theory/bipartite_matching_hopcroft_karp.cpp
*/

#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

bool is_bipartite(int n, const std::vector<std::vector<int>>& adj,
                  std::vector<int>* color_out = nullptr) {
    std::vector<int> color(n, -1);
    std::queue<int> q;
    for (int s = 0; s < n; ++s) {
        if (color[s] != -1) continue;
        color[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    q.push(v);
                } else if (color[v] == color[u]) {
                    return false;
                }
            }
        }
    }
    if (color_out) *color_out = std::move(color);
    return true;
}

int main() {
    // 4-cycle: bipartite
    std::vector<std::vector<int>> c4 = {{1, 3}, {0, 2}, {1, 3}, {2, 0}};
    std::vector<int> col;
    assert(is_bipartite(4, c4, &col));
    assert(col[0] != col[1] && col[1] != col[2]);

    // 3-cycle: not bipartite
    std::vector<std::vector<int>> c3 = {{1, 2}, {0, 2}, {0, 1}};
    assert(!is_bipartite(3, c3));

    std::cout << "bipartite_check tests passed\n";
    return 0;
}
