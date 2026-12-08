/*
    Algorithm: Parallel Binary Search

    Description:
    Simultaneously binary searches the answer for Q offline queries over T time steps
    by performing a Divide & Conquer over the answer range [lo, hi], advancing/rolling
    back the data structure (e.g., DSU or BIT) so each time step is applied O(log T) times.

    When to Use:
    - Q queries each asking "at which earliest operation t does condition X become true?"
      (e.g., Meteor Shower, earliest time two vertices connect in DSU).

    Time Complexity: O((T + Q) * log T * T_op)
    Space Complexity: O(N + Q + T)

    Edge Cases & Notes:
    - Include an extra answer bucket `T + 1` (or `-1`) for queries that are never satisfied.
    - Maintain a pointer `cur_t` that moves forward/backward or resets per level.

    Related: 05_data_structures/dsu.cpp, 13_advanced_techniques/offline_dynamic_connectivity.cpp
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

struct DSU {
    vector<int> p;
    explicit DSU(int n) : p(n, -1) {}
    int find(int x) { return p[x] < 0 ? x : (p[x] = find(p[x])); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (p[a] > p[b]) swap(a, b);
        p[a] += p[b]; p[b] = a;
    }
};

// Given edges added at times 1..M, for each query (u, v) find earliest time u and v connect
vector<int> parallel_binary_search_dsu(
    int n, const vector<pair<int, int>>& edges,
    const vector<pair<int, int>>& queries) {
    int m = static_cast<int>(edges.size());
    int q = static_cast<int>(queries.size());
    vector<int> lo(q, 1), hi(q, m + 1), ans(q, -1);

    // Iterative level-by-level PBS: O(log M) sweeps over edges 1..M
    for (int iter = 0; iter < 20; ++iter) {
        vector<vector<int>> buckets(m + 2);
        bool any = false;
        for (int i = 0; i < q; ++i) {
            if (lo[i] <= hi[i]) {
                int mid = (lo[i] + hi[i]) / 2;
                buckets[mid].push_back(i);
                any = true;
            }
        }
        if (!any) break;

        DSU dsu(n);
        for (int t = 1; t <= m + 1; ++t) {
            if (t <= m) dsu.unite(edges[t - 1].first, edges[t - 1].second);
            for (int qi : buckets[t]) {
                if (dsu.find(queries[qi].first) == dsu.find(queries[qi].second)) {
                    ans[qi] = (t <= m) ? t : -1;
                    hi[qi] = t - 1;
                } else {
                    lo[qi] = t + 1;
                }
            }
        }
    }
    return ans;
}

int main() {
    vector<pair<int, int>> edges = {{0, 1}, {2, 3}, {1, 2}};
    vector<pair<int, int>> qs = {{0, 1}, {0, 3}, {0, 4}};
    auto ans = parallel_binary_search_dsu(5, edges, qs);
    assert((ans == vector<int>{1, 3, -1}));

    cout << "parallel_binary_search tests passed\n";
    return 0;
}
