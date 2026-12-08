/*
    Algorithm: Offline Dynamic Connectivity (Divide & Conquer on Queries + Rollback DSU)

    Description:
    Handles offline edge additions, edge deletions, and connectivity queries over
    T time steps by placing each edge's active time interval [l, r] into a Segment
    Tree over time, then doing a DFS over the Segment Tree with Rollback DSU.

    When to Use:
    - Dynamic graph connectivity (add edge, remove edge, count components / same component)
      when queries are offline.

    Time Complexity: O((T + M) log T * log N)
    Space Complexity: O(N + M log T)

    Edge Cases & Notes:
    - Edges still active at the end of time get `r = T - 1`.
    - Always rollback to `snap` when exiting a Segment Tree node!

    Related: 05_data_structures/dsu_rollback.cpp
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

struct RollbackDSU {
    vector<int> p;
    vector<pair<int, int>> hist;
    int comps;
    explicit RollbackDSU(int n) : p(n, -1), comps(n) {}
    int find(int x) const { while (p[x] >= 0) x = p[x]; return x; }
    int snap() const { return static_cast<int>(hist.size()); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (p[a] > p[b]) swap(a, b);
        hist.emplace_back(b, p[b]);
        p[a] += p[b]; p[b] = a;
        --comps;
    }
    void rollback(int s) {
        while (static_cast<int>(hist.size()) > s) {
            auto [b, pb] = hist.back(); hist.pop_back();
            p[p[b]] -= pb; p[b] = pb; ++comps;
        }
    }
};

struct OfflineDynConn {
    int n, T;
    vector<vector<pair<int, int>>> seg;
    vector<bool> is_query;
    vector<int> ans;

    OfflineDynConn(int n_, int T_) : n(n_), T(T_), seg(4 * max(1, T_)), is_query(T_, false), ans(T_, -1) {}

    void add_interval(int node, int tl, int tr, int l, int r, pair<int, int> e) {
        if (l > r || r < tl || tr < l) return;
        if (l <= tl && tr <= r) { seg[node].push_back(e); return; }
        int tm = (tl + tr) / 2;
        add_interval(node * 2, tl, tm, l, r, e);
        add_interval(node * 2 + 1, tm + 1, tr, l, r, e);
    }

    void add_edge_life(int l, int r, int u, int v) {
        if (l <= r) add_interval(1, 0, T - 1, l, r, {u, v});
    }

    void dfs(int node, int tl, int tr, RollbackDSU& dsu) {
        int s = dsu.snap();
        for (auto [u, v] : seg[node]) dsu.unite(u, v);
        if (tl == tr) {
            if (is_query[tl]) ans[tl] = dsu.comps;
        } else {
            int tm = (tl + tr) / 2;
            dfs(node * 2, tl, tm, dsu);
            dfs(node * 2 + 1, tm + 1, tr, dsu);
        }
        dsu.rollback(s);
    }

    void solve() {
        RollbackDSU dsu(n);
        dfs(1, 0, T - 1, dsu);
    }
};

int main() {
    // T = 5 time steps:
    // t=0: add (0,1), t=1: query (comps=3), t=2: add (1,2), t=3: remove (0,1), t=4: query (comps=3)
    OfflineDynConn odc(4, 5);
    odc.add_edge_life(0, 2, 0, 1); // active [0, 2]
    odc.add_edge_life(2, 4, 1, 2); // active [2, 4]
    odc.is_query[1] = true;
    odc.is_query[2] = true;
    odc.is_query[4] = true;
    odc.solve();

    assert(odc.ans[1] == 3);
    assert(odc.ans[2] == 2);
    assert(odc.ans[4] == 3);

    cout << "offline_dynamic_connectivity tests passed\n";
    return 0;
}
