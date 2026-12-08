/*
    Algorithm: Disjoint Set Union (DSU / Union-Find)

    Description:
    Maintains a partition of {0, ..., n-1} into disjoint sets supporting:
    - find(x): returns representative of x's set (with path compression).
    - unite(a, b): merges sets of a and b (with union by size).

    When to Use:
    - Dynamic connectivity (edge insertions only), Kruskal's MST, connected components.

    Time Complexity: O(alpha(N)) amortized per operation (~O(1)).
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Iterative `find` with path halving avoids stack overflow on deep trees.
    - `parent_or_size[root]` is `-size`, and for non-roots `>= 0` is parent.

    Related: 05_data_structures/dsu_rollback.cpp, 06_graph_theory/mst_kruskal_prim.cpp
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
    vector<int> parent, sz;
    int components;

    explicit DSU(int n) : parent(n), sz(n, 1), components(n) {
        iota(all(parent), 0);
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // path halving
            x = parent[x];
        }
        return x;
    }

    bool same(int a, int b) { return find(a) == find(b); }

    int size(int x) { return sz[find(x)]; }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        --components;
        return true;
    }
};

int main() {
    DSU dsu(5);
    assert(dsu.components == 5);
    assert(dsu.unite(0, 1));
    assert(dsu.unite(1, 2));
    assert(!dsu.unite(0, 2));
    assert(dsu.same(0, 2) && dsu.size(0) == 3 && dsu.components == 3);

    cout << "dsu tests passed\n";
    return 0;
}
