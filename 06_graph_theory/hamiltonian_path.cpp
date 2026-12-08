/*
    Algorithm: Hamiltonian Path (Bitmask DP)

    Description:
    Checks/counts Hamiltonian paths (visiting every vertex in a graph exactly once)
    for N <= 20 using bitmask DP `dp[mask][u]`.

    When to Use:
    - Hamiltonian path / cycle existence or counting for N <= 20.

    Time Complexity: O(N^2 * 2^N)
    Space Complexity: O(N * 2^N)

    Edge Cases & Notes:
    - Hamiltonian path is NP-complete in general; only feasible via DP for N <= 20
      (or special graphs like tournaments / DAGs).

    Related: 04_number_systems_and_bitmask/bitmask_dp.cpp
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

// Counts number of Hamiltonian paths from vertex 0 to vertex n - 1
ll count_hamiltonian_paths(int n, const vector<vector<int>>& adj, ll mod) {
    if (n == 1) return 1;
    int full = (1 << n) - 1;
    vector<vector<ll>> dp(1 << n, vector<ll>(n, 0));
    dp[1][0] = 1;

    for (int mask = 1; mask <= full; ++mask) {
        if (!(mask & 1)) continue;
        for (int u = 0; u < n; ++u) {
            if (dp[mask][u] == 0) continue;
            for (int v : adj[u]) {
                if (mask & (1 << v)) continue;
                int nmask = mask | (1 << v);
                dp[nmask][v] = (dp[nmask][v] + dp[mask][u]) % mod;
            }
        }
    }
    return dp[full][n - 1];
}

int main() {
    // Complete graph K_4: paths from 0 to 3 visiting {1, 2} in any order => 2! = 2
    vector<vector<int>> k4(4);
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (i != j) k4[i].push_back(j);

    assert(count_hamiltonian_paths(4, k4, 1000000007LL) == 2);

    cout << "hamiltonian_path tests passed\n";
    return 0;
}
