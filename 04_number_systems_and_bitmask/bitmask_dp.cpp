/*
    Algorithm: Bitmask DP (Traveling Salesperson Problem / Minimum Hamiltonian Cycle)

    Description:
    Finds the minimum cost Hamiltonian cycle visiting all N vertices starting and
    ending at vertex 0 using state `dp[mask][u]`.

    When to Use:
    - Graph/permutation problems with N <= 20 where order of remaining elements
      doesn't matter beyond the set of visited elements and the last element.

    Time Complexity: O(N^2 * 2^N)
    Space Complexity: O(N * 2^N)

    Edge Cases & Notes:
    - Initialize `dp` with INF (e.g., 1e18), careful not to overflow INF + w.
    - For N = 1, answer is 0 (or self-loop if required).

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

ll tsp_min_cycle(const vector<vector<ll>>& dist) {
    int n = static_cast<int>(dist.size());
    if (n <= 1) return 0;
    const ll INF = 4e18;
    int full = (1 << n) - 1;
    vector<vector<ll>> dp(1 << n, vector<ll>(n, INF));
    dp[1][0] = 0;

    for (int mask = 1; mask <= full; ++mask) {
        if (!(mask & 1)) continue; // always start at 0
        for (int u = 0; u < n; ++u) {
            if (dp[mask][u] >= INF) continue;
            for (int v = 0; v < n; ++v) {
                if (mask & (1 << v)) continue;
                int nmask = mask | (1 << v);
                dp[nmask][v] = min(dp[nmask][v], dp[mask][u] + dist[u][v]);
            }
        }
    }

    ll ans = INF;
    for (int u = 1; u < n; ++u) {
        ans = min(ans, dp[full][u] + dist[u][0]);
    }
    return ans;
}

int main() {
    vector<vector<ll>> dist = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };
    // Optimal tour: 0 -> 1 -> 3 -> 2 -> 0 = 10 + 25 + 30 + 15 = 80
    assert(tsp_min_cycle(dist) == 80);

    cout << "bitmask_dp tests passed\n";
    return 0;
}
