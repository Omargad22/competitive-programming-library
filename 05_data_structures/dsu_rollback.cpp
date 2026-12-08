/*
    Algorithm: DSU with Rollback

    Description:
    Disjoint Set Union using union-by-size WITHOUT path compression, storing
    an undo stack so recent unite() operations can be rolled back to a snapshot.

    When to Use:
    - Offline Dynamic Connectivity (Divide & Conquer on Queries / Segment Tree over time).
    - Bipartite checking with rollback.

    Time Complexity: O(log N) per find/unite, O(1) per rollback.
    Space Complexity: O(N + U) where U is number of unites on the stack.

    Edge Cases & Notes:
    - NEVER use path compression in DSU with Rollback! Path compression breaks
      O(1) rollback and destroys the O(log N) worst-case bound.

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

struct RollbackDSU {
    vector<int> p;
    vector<pair<int, int>> history;
    int components;

    explicit RollbackDSU(int n) : p(n, -1), components(n) {}

    int find(int x) const {
        while (p[x] >= 0) x = p[x];
        return x;
    }

    int snapshot() const { return static_cast<int>(history.size()); }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) swap(a, b);
        history.emplace_back(b, p[b]);
        p[a] += p[b];
        p[b] = a;
        --components;
        return true;
    }

    void rollback(int snap) {
        while (static_cast<int>(history.size()) > snap) {
            auto [b, pb] = history.back();
            history.pop_back();
            int a = p[b];
            p[a] -= pb;
            p[b] = pb;
            ++components;
        }
    }
};

int main() {
    RollbackDSU dsu(4);
    dsu.unite(0, 1);
    int snap = dsu.snapshot();
    dsu.unite(1, 2);
    dsu.unite(2, 3);
    assert(dsu.components == 1);
    dsu.rollback(snap);
    assert(dsu.components == 3);
    assert(dsu.find(0) == dsu.find(1) && dsu.find(0) != dsu.find(2));

    cout << "dsu_rollback tests passed\n";
    return 0;
}
