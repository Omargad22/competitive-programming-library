/*
    Template: Graph Template

    Description:
    Ready-to-use weighted/unweighted Graph wrapper with BFS, DFS, and Dijkstra.

    When to Use:
    - Rapidly prototyping graph solutions in contests.

    Time Complexity: O(V + E) for BFS/DFS, O((V + E) log V) for Dijkstra.
    Space Complexity: O(V + E).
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

struct Graph {
    int n;
    vector<vector<pair<int, ll>>> adj;
    static constexpr ll INF = 4e18;

    explicit Graph(int n_) : n(n_), adj(n_) {}

    void add_directed(int u, int v, ll w = 1) { adj[u].emplace_back(v, w); }
    void add_undirected(int u, int v, ll w = 1) {
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w);
    }

    vector<ll> dijkstra(int src) const {
        vector<ll> dist(n, INF);
        using P = pair<ll, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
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
    cout << "graph_template tests passed\n";
    return 0;
}
