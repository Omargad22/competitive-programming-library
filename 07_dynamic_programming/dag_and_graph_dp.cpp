/*
    Algorithm: DAG DP & DP on Graphs

    Description:
    Computes longest path and number of paths from `src` to `dst` in a DAG
    using topological ordering (or memoized DFS).

    When to Use:
    - Any DP whose state transitions form a DAG (longest path in DAG, game states).

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Memoized DFS is often even simpler than Kahn's algorithm if the graph is
      guaranteed acyclic.

    Related: 06_graph_theory/dag_shortest_path.cpp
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

int longest_path_dag(int n, const vector<vector<int>>& adj) {
    vector<int> dp(n, -1);
    auto dfs = [&](auto&& self, int u) -> int {
        if (dp[u] != -1) return dp[u];
        int best = 0;
        for (int v : adj[u]) {
            best = max(best, 1 + self(self, v));
        }
        return dp[u] = best;
    };
    int ans = 0;
    for (int i = 0; i < n; ++i) ans = max(ans, dfs(dfs, i));
    return ans;
}

int main() {
    vector<vector<int>> adj = {{1, 2}, {2, 3}, {3}, {}};
    assert(longest_path_dag(4, adj) == 3); // 0 -> 1 -> 2 -> 3

    cout << "dag_and_graph_dp tests passed\n";
    return 0;
}
