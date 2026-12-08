/*
    Algorithm: Floyd-Warshall (All-Pairs Shortest Paths)

    Description:
    Computes shortest paths between all pairs of vertices (i, j) in O(V^3) time.
    Also detects negative cycles (if dist[i][i] < 0 for any i).

    When to Use:
    - All-pairs shortest paths with V <= 400-500.
    - Transitive closure (can use `bitset` for O(V^3 / 64)).

    Time Complexity: O(V^3)
    Space Complexity: O(V^2)

    Edge Cases & Notes:
    - Loop order MUST be `k` (intermediate) outermost, then `i`, then `j`!
    - Guard `if (d[i][k] < INF && d[k][j] < INF)` to avoid INF + negative overflow.
    - Initialize `d[i][i] = 0` and take `min(d[u][v], w)` for parallel edges.

    Related: 06_graph_theory/bellman_ford.cpp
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

bool floyd_warshall(int n, vector<vector<ll>>& d) {
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            if (d[i][k] >= INF) continue;
            for (int j = 0; j < n; ++j) {
                if (d[k][j] < INF) {
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
                }
            }
        }
    }
    for (int i = 0; i < n; ++i) {
        if (d[i][i] < 0) return false; // negative cycle exists
    }
    return true;
}

int main() {
    int n = 4;
    vector<vector<ll>> d(n, vector<ll>(n, INF));
    for (int i = 0; i < n; ++i) d[i][i] = 0;
    d[0][1] = 3;
    d[1][2] = 2;
    d[0][2] = 10;
    d[2][3] = -1;

    assert(floyd_warshall(n, d));
    assert(d[0][2] == 5);
    assert(d[0][3] == 4);

    cout << "floyd_warshall tests passed\n";
    return 0;
}
