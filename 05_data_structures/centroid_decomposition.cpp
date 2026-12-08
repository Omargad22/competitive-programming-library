/*
    Algorithm: Centroid Decomposition

    Description:
    Recursively finds the centroid of each tree component (a vertex whose removal
    leaves all subtrees of size <= N/2) and builds the Centroid Tree of height O(log N).

    When to Use:
    - Counting paths of length K in a tree, dynamic nearest marked vertex queries
      (every path in the original tree passes through the LCA in the centroid tree).

    Time Complexity: O(N log N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - `removed[c] = true` isolates `c` before recursing into its neighbors.
    - Centroid parent `c_parent[root] = -1`.

    Related: 05_data_structures/heavy_light_decomposition.cpp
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

struct CentroidDecomposition {
    int n;
    vector<vector<int>> adj;
    vector<int> sz, c_parent;
    vector<bool> removed;

    explicit CentroidDecomposition(int n_)
        : n(n_), adj(n_), sz(n_, 0), c_parent(n_, -1), removed(n_, false) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int get_sz(int u, int p) {
        sz[u] = 1;
        for (int v : adj[u]) {
            if (v != p && !removed[v]) sz[u] += get_sz(v, u);
        }
        return sz[u];
    }

    int get_centroid(int u, int p, int total) {
        for (int v : adj[u]) {
            if (v != p && !removed[v] && sz[v] * 2 > total) {
                return get_centroid(v, u, total);
            }
        }
        return u;
    }

    int build(int entry = 0, int p_centroid = -1) {
        int total = get_sz(entry, -1);
        int c = get_centroid(entry, -1, total);
        removed[c] = true;
        c_parent[c] = p_centroid;
        for (int v : adj[c]) {
            if (!removed[v]) build(v, c);
        }
        return c;
    }
};

int main() {
    // Path graph 0 - 1 - 2 - 3 - 4
    CentroidDecomposition cd(5);
    for (int i = 0; i < 4; ++i) cd.add_edge(i, i + 1);
    int root = cd.build(0);
    assert(root == 2);
    assert(cd.c_parent[2] == -1);
    assert(cd.c_parent[0] != -1 && cd.c_parent[4] != -1);

    cout << "centroid_decomposition tests passed\n";
    return 0;
}
