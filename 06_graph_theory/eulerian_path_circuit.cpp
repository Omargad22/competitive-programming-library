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

// Directed Eulerian path/circuit. Returns vertex sequence of size m + 1, or empty if none.
vector<int> euler_directed(int n, const vector<pair<int, int>>& edges) {
    int m = static_cast<int>(edges.size());
    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0), outdeg(n, 0);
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

    vector<int> st = {start}, path;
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
    reverse(all(path));
    return path;
}

int main() {
    vector<pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 0}, {0, 3}};
    auto path = euler_directed(4, edges);
    assert(path.size() == 5);
    assert(path.front() == 0 && path.back() == 3);

    cout << "eulerian_path_circuit tests passed\n";
    return 0;
}
