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

bool is_bipartite(int n, const vector<vector<int>>& adj,
                  vector<int>* color_out = nullptr) {
    vector<int> color(n, -1);
    queue<int> q;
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
    if (color_out) *color_out = move(color);
    return true;
}

int main() {
    // 4-cycle: bipartite
    vector<vector<int>> c4 = {{1, 3}, {0, 2}, {1, 3}, {2, 0}};
    vector<int> col;
    assert(is_bipartite(4, c4, &col));
    assert(col[0] != col[1] && col[1] != col[2]);

    // 3-cycle: not bipartite
    vector<vector<int>> c3 = {{1, 2}, {0, 2}, {0, 1}};
    assert(!is_bipartite(3, c3));

    cout << "bipartite_check tests passed\n";
    return 0;
}
