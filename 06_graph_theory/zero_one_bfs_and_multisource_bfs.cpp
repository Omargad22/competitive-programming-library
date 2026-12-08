/*
    Algorithm: 0-1 BFS and Multi-Source BFS

    Description:
    1. 0-1 BFS: Finds shortest paths in graphs with edge weights in {0, 1} using a
       std::deque (push_front for 0-weight edges, push_back for 1-weight edges) in O(V + E).
    2. Multi-Source BFS: Initializes the queue with all sources at distance 0 to
       find the minimum distance from ANY source to every vertex in O(V + E).

    When to Use:
    - 0-1 BFS: Grid problems with free moves (cost 0) and turn/wall-break moves (cost 1).
    - Multi-Source BFS: Nearest exit/fire/hospital on a graph or grid.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - In 0-1 BFS, a vertex may be relaxed multiple times if reached via 1-edge then 0-edge,
      so check `if (d > dist[u]) continue;` (or `dist[u] + w < dist[v]`).

    Related: 06_graph_theory/dfs_and_bfs.cpp, 06_graph_theory/dijkstra.cpp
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

vector<int> zero_one_bfs(int n, const vector<vector<pair<int, int>>>& adj,
                              int src) {
    const int INF = 1e9;
    vector<int> dist(n, INF);
    deque<int> dq;
    dist[src] = 0;
    dq.push_front(src);

    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
    return dist;
}

vector<int> multi_source_bfs(int n, const vector<vector<int>>& adj,
                                  const vector<int>& sources) {
    vector<int> dist(n, -1);
    queue<int> q;
    for (int s : sources) {
        if (dist[s] == -1) {
            dist[s] = 0;
            q.push(s);
        }
    }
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

int main() {
    vector<vector<pair<int, int>>> adj01(4);
    adj01[0].emplace_back(1, 1);
    adj01[0].emplace_back(2, 0);
    adj01[2].emplace_back(1, 0);
    adj01[1].emplace_back(3, 1);
    assert((zero_one_bfs(4, adj01, 0) == vector<int>{0, 0, 0, 1}));

    vector<vector<int>> adj = {{1}, {0, 2}, {1, 3}, {2}};
    assert((multi_source_bfs(4, adj, {0, 3}) == vector<int>{0, 1, 1, 0}));

    cout << "zero_one_bfs_and_multisource_bfs tests passed\n";
    return 0;
}
