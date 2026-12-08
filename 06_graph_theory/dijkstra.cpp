/*
    Algorithm: Dijkstra's Shortest Path

    Description:
    Finds single-source shortest paths from `src` to all vertices in a graph
    with non-negative edge weights using a binary min-heap.

    When to Use:
    - Shortest paths in directed or undirected graphs with edge weights >= 0.

    Time Complexity: O((V + E) log V)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Does NOT work with negative edge weights.
    - Always check `if (d > dist[u]) continue;` to skip stale heap entries!
    - Use `long long` for distances (INF = 4e18).

    Related: 06_graph_theory/bellman_ford.cpp, 06_graph_theory/zero_one_bfs_and_multisource_bfs.cpp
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

constexpr ll INF = 4e18;

vector<ll> dijkstra(int n,
                                const vector<vector<pair<int, ll>>>& adj,
                                int src,
                                vector<int>* parent_out = nullptr) {
    vector<ll> dist(n, INF);
    vector<int> parent(n, -1);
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
                parent[v] = u;
                pq.emplace(dist[v], v);
            }
        }
    }
    if (parent_out) *parent_out = move(parent);
    return dist;
}

int main() {
    vector<vector<pair<int, ll>>> adj(4);
    adj[0].emplace_back(1, 4);
    adj[0].emplace_back(2, 1);
    adj[2].emplace_back(1, 2);
    adj[1].emplace_back(3, 1);
    adj[2].emplace_back(3, 5);

    auto dist = dijkstra(4, adj, 0);
    assert((dist == vector<ll>{0, 3, 1, 4}));

    cout << "dijkstra tests passed\n";
    return 0;
}
