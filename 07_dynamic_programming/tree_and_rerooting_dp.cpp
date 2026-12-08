/*
    Algorithm: Tree DP & Rerooting DP (All-Roots Tree DP)

    Description:
    1. Tree DP: Bottom-up DP on rooted trees (e.g., Maximum Independent Set).
    2. Rerooting DP: Computes `ans[u]` = sum of distances from `u` to all other
       nodes for EVERY node `u` in O(N) using two DFS passes (bottom-up + top-down).

    When to Use:
    - Computing a tree DP value for every possible root in O(N) instead of O(N^2).

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - When rerooting from `u` to child `v`, update `ans[v] = ans[u] - sz[v] + (n - sz[v])`
      (or use prefix/suffix DP arrays when the merge operation is not invertible like `max`).

    Related: 06_graph_theory/euler_tour_and_tree_diameter.cpp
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

// Rerooting DP: sum of distances from each node u to all other nodes
vector<ll> sum_of_distances_all_roots(int n, const vector<vector<int>>& adj) {
    vector<int> sz(n, 0);
    vector<ll> ans(n, 0);

    auto dfs1 = [&](auto&& self, int u, int p, int depth) -> void {
        sz[u] = 1;
        ans[0] += depth;
        for (int v : adj[u]) {
            if (v != p) {
                self(self, v, u, depth + 1);
                sz[u] += sz[v];
            }
        }
    };

    auto dfs2 = [&](auto&& self, int u, int p) -> void {
        for (int v : adj[u]) {
            if (v != p) {
                ans[v] = ans[u] - sz[v] + (n - sz[v]);
                self(self, v, u);
            }
        }
    };

    dfs1(dfs1, 0, -1, 0);
    dfs2(dfs2, 0, -1);
    return ans;
}

int main() {
    // Star graph centered at 0 with 4 leaves (1, 2, 3, 4)
    vector<vector<int>> adj = {{1, 2, 3, 4}, {0}, {0}, {0}, {0}};
    auto ans = sum_of_distances_all_roots(5, adj);
    assert(ans[0] == 4);
    assert(ans[1] == 7 && ans[2] == 7 && ans[3] == 7 && ans[4] == 7);

    cout << "tree_and_rerooting_dp tests passed\n";
    return 0;
}
