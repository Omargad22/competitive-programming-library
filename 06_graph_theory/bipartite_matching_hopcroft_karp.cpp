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

struct HopcroftKarp {
    int n_left, n_right;
    vector<vector<int>> adj;
    vector<int> match_l, match_r, dist;

    HopcroftKarp(int nl, int nr)
        : n_left(nl), n_right(nr), adj(nl), match_l(nl, -1), match_r(nr, -1), dist(nl, 0) {}

    void add_edge(int u, int v) { adj[u].push_back(v); }

    bool bfs() {
        queue<int> q;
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

    cout << "bipartite_matching_hopcroft_karp tests passed\n";
    return 0;
}
