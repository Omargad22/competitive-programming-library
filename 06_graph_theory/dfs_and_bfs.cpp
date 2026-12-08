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

vector<int> bfs_dist(int n, const vector<vector<int>>& adj, int src) {
    vector<int> dist(n, -1);
    queue<int> q;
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

int count_components(int n, const vector<vector<int>>& adj) {
    vector<bool> vis(n, false);
    int comps = 0;
    for (int i = 0; i < n; ++i) {
        if (vis[i]) continue;
        ++comps;
        vector<int> st = {i};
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

int count_grid_islands(vector<string> grid) {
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
            queue<pair<int, int>> q;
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
    vector<vector<int>> adj = {{1}, {0, 2}, {1}, {4}, {3}};
    auto d = bfs_dist(5, adj, 0);
    assert((d == vector<int>{0, 1, 2, -1, -1}));
    assert(count_components(5, adj) == 2);

    vector<string> g = {
        "##..",
        "#..#",
        "..##"
    };
    assert(count_grid_islands(g) == 2);

    cout << "dfs_and_bfs tests passed\n";
    return 0;
}
