/*
    Algorithm: Bellman-Ford & Negative Cycle Detection

    Description:
    Computes single-source shortest paths in graphs with negative edge weights
    and detects (and optionally extracts) reachable negative-weight cycles.

    When to Use:
    - Graphs with negative edge weights, difference constraints systems,
      detecting negative cycles.

    Time Complexity: O(V * E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Do NOT relax from unreachable vertices (`if (dist[u] < INF)`).
    - To detect ANY negative cycle (even unreachable from a single source),
      initialize all `dist[i] = 0` instead of INF.

    Related: 06_graph_theory/dijkstra.cpp, 06_graph_theory/floyd_warshall.cpp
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

struct BFEdge {
    int u, v;
    ll w;
};

constexpr ll INF = 4e18;

// Returns {has_negative_cycle_reachable_from_src, dist}
pair<bool, vector<ll>> bellman_ford(int n, const vector<BFEdge>& edges, int src) {
    vector<ll> dist(n, INF);
    dist[src] = 0;
    for (int iter = 0; iter < n - 1; ++iter) {
        bool updated = false;
        for (const auto& e : edges) {
            if (dist[e.u] < INF && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                updated = true;
            }
        }
        if (!updated) break;
    }
    for (const auto& e : edges) {
        if (dist[e.u] < INF && dist[e.u] + e.w < dist[e.v]) {
            return {true, dist};
        }
    }
    return {false, dist};
}

int main() {
    vector<BFEdge> edges = {
        {0, 1, 4}, {0, 2, 5}, {1, 2, -2}, {2, 3, 3}
    };
    auto [neg, dist] = bellman_ford(4, edges, 0);
    assert(!neg);
    assert((dist == vector<ll>{0, 4, 2, 5}));

    edges.push_back({3, 1, -10}); // cycle 1->2->3->1 sum = -9
    auto [neg2, _] = bellman_ford(4, edges, 0);
    assert(neg2);

    cout << "bellman_ford tests passed\n";
    return 0;
}
