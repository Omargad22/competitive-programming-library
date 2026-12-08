/*
    Algorithm: Dynamic (Sparse) Segment Tree

    Description:
    Segment Tree over a huge coordinate range (e.g., [0, 10^9]) that allocates
    nodes lazily only along accessed paths, using O(Q log MAX_COORD) memory.

    When to Use:
    - Online point updates + range queries over coordinates up to 10^9 or 10^18
      when offline coordinate compression is not possible.

    Time Complexity: O(log MAX_COORD) per update/query.
    Space Complexity: O(Q log MAX_COORD).

    Edge Cases & Notes:
    - Use `tl + (tr - tl) / 2` to avoid overflow when `tl, tr` are large.
    - Querying unallocated subtrees immediately returns identity (0).

    Related: 05_data_structures/segment_tree.cpp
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

struct DynamicSegTree {
    struct Node {
        int l = -1, r = -1;
        ll sum = 0;
    };

    ll L, R;
    vector<Node> nodes;

    DynamicSegTree(ll min_x, ll max_x, int reserve_nodes = 100000)
        : L(min_x), R(max_x) {
        nodes.reserve(reserve_nodes);
        nodes.push_back(Node{}); // root = 0
    }

    void add(ll pos, ll delta) { add(0, L, R, pos, delta); }

    void add(int u, ll tl, ll tr, ll pos, ll delta) {
        nodes[u].sum += delta;
        if (tl == tr) return;
        ll tm = tl + (tr - tl) / 2;
        if (pos <= tm) {
            if (nodes[u].l == -1) {
                nodes[u].l = static_cast<int>(nodes.size());
                nodes.push_back(Node{});
            }
            add(nodes[u].l, tl, tm, pos, delta);
        } else {
            if (nodes[u].r == -1) {
                nodes[u].r = static_cast<int>(nodes.size());
                nodes.push_back(Node{});
            }
            add(nodes[u].r, tm + 1, tr, pos, delta);
        }
    }

    ll query(ll l, ll r) const {
        if (l > r) return 0;
        return query(0, L, R, l, r);
    }

    ll query(int u, ll tl, ll tr, ll l, ll r) const {
        if (u == -1 || r < tl || tr < l) return 0;
        if (l <= tl && tr <= r) return nodes[u].sum;
        ll tm = tl + (tr - tl) / 2;
        return query(nodes[u].l, tl, tm, l, r) + query(nodes[u].r, tm + 1, tr, l, r);
    }
};

int main() {
    DynamicSegTree st(0, 1000000000LL, 64);
    st.add(1000000000LL, 7);
    st.add(500000000LL, 3);
    st.add(10, 5);
    assert(st.query(0, 1000000000LL) == 15);
    assert(st.query(11, 500000000LL) == 3);
    assert(st.query(100, 200) == 0);

    cout << "dynamic_segment_tree tests passed\n";
    return 0;
}
