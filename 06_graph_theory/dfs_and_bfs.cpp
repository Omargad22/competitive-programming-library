/*
    Algorithm: DFS, BFS, Connected Components, and Grid Flood Fill

    Description:
    Standard Depth-First Search (DFS), Breadth-First Search (BFS) shortest paths
    on unweighted graphs, connected components counting, and 4-directional grid flood fill.

    When to Use:
    - Reachability, connected components, shortest path in unweighted graphs/grids.

    Time Complexity: O(V + E) (or O(R * C) for grid).
    Space Complexity: O(V + E) (or O(R * C) for grid).

    Edge Cases & Notes:
    - Mark vertices visited WHEN PUSHING to the BFS queue (not when popping) to
      avoid pushing the same vertex multiple times!
    - For deep graphs (N >= 10^5, e.g. path graph), prefer iterative DFS if stack
      limit is small (though Linux judges usually have 256MB+ stack).

    Related: 06_graph_theory/zero_one_bfs_and_multisource_bfs.cpp
*/

#include <cassert>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

std::vector<int> bfs_dist(int n, const std::vector<std::vector<int>>& adj, int src) {
    std::vector<int> dist(n, -1);
    std::queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

int count_components(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<bool> vis(n, false);
    int comps = 0;
    for (int i = 0; i < n; ++i) {
        if (vis[i]) continue;
        ++comps;
        std::vector<int> st = {i};
        vis[i] = true;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : adj[u]) {
                if (!vis[v]) {
                    vis[v] = true;
                    st.push_back(v);
                }
            }
        }
    }
    return comps;
}

int count_grid_islands(std::vector<std::string> grid) {
    int R = static_cast<int>(grid.size());
    if (R == 0) return 0;
    int C = static_cast<int>(grid[0].size());
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    int islands = 0;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (grid[r][c] != '#') continue;
            ++islands;
            std::queue<std::pair<int, int>> q;
            grid[r][c] = '.';
            q.emplace(r, c);
            while (!q.empty()) {
                auto [cr, cc] = q.front();
                q.pop();
                for (int d = 0; d < 4; ++d) {
                    int nr = cr + dr[d], nc = cc + dc[d];
                    if (0 <= nr && nr < R && 0 <= nc && nc < C && grid[nr][nc] == '#') {
                        grid[nr][nc] = '.';
                        q.emplace(nr, nc);
                    }
                }
            }
        }
    }
    return islands;
}

int main() {
    std::vector<std::vector<int>> adj = {{1}, {0, 2}, {1}, {4}, {3}};
    auto d = bfs_dist(5, adj, 0);
    assert((d == std::vector<int>{0, 1, 2, -1, -1}));
    assert(count_components(5, adj) == 2);

    std::vector<std::string> g = {
        "##..",
        "#..#",
        "..##"
    };
    assert(count_grid_islands(g) == 2);

    std::cout << "dfs_and_bfs tests passed\n";
    return 0;
}
