/*
    Algorithm: Persistent Segment Tree (k-th Smallest on Subarray)

    Description:
    Creates a new version of the Segment Tree on each point update in O(log N)
    time and space by path-copying, keeping all historical versions accessible.
    Demonstrated on classic static range k-th smallest element queries.

    When to Use:
    - Range k-th smallest / count <= x on [L, R] without offline Mo's.
    - Querying historical versions of an array or tree paths (HLD / Euler tour).

    Time Complexity: O((N + Q) log N)
    Space Complexity: O((N + Q) log N)

    Edge Cases & Notes:
    - Pre-reserve `nodes` vector (`(N + Q) * 20`) to avoid reallocations.
    - Coordinate compress values before building if values > N.

    Related: 05_data_structures/wavelet_tree.cpp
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

struct PersistentSegTree {
    struct Node {
        int l = 0, r = 0, cnt = 0;
    };

    int n;
    vector<Node> nodes;

    explicit PersistentSegTree(int n_, int expected_updates = 0) : n(n_) {
        nodes.reserve(static_cast<size_t>(expected_updates + 2) * 22 + 4);
        nodes.push_back({0, 0, 0}); // null node 0
    }

    int update(int prev_root, int tl, int tr, int pos, int delta) {
        int cur = static_cast<int>(nodes.size());
        nodes.push_back(nodes[prev_root]);
        nodes[cur].cnt += delta;
        if (tl == tr) return cur;
        int tm = (tl + tr) / 2;
        if (pos <= tm) {
            int nl = update(nodes[prev_root].l, tl, tm, pos, delta);
            nodes[cur].l = nl;
        } else {
            int nr = update(nodes[prev_root].r, tm + 1, tr, pos, delta);
            nodes[cur].r = nr;
        }
        return cur;
    }

    int update(int prev_root, int pos, int delta) {
        return update(prev_root, 0, n - 1, pos, delta);
    }

    // 1-indexed k-th smallest in version_r - version_l
    int kth(int root_l, int root_r, int tl, int tr, int k) const {
        if (tl == tr) return tl;
        int left_cnt = nodes[nodes[root_r].l].cnt - nodes[nodes[root_l].l].cnt;
        int tm = (tl + tr) / 2;
        if (k <= left_cnt) return kth(nodes[root_l].l, nodes[root_r].l, tl, tm, k);
        return kth(nodes[root_l].r, nodes[root_r].r, tm + 1, tr, k - left_cnt);
    }

    int kth(int root_l, int root_r, int k) const {
        return kth(root_l, root_r, 0, n - 1, k);
    }
};

int main() {
    vector<int> a = {5, 1, 9, 3, 7, 1};
    vector<int> vals = a;
    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());

    int m = static_cast<int>(vals.size());
    PersistentSegTree pst(m, static_cast<int>(a.size()));
    vector<int> roots(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) {
        int id = static_cast<int>(lower_bound(all(vals), a[i]) - vals.begin());
        roots[i + 1] = pst.update(roots[i], id, 1);
    }

    // Subarray [1..4] = {1, 9, 3, 7} -> sorted {1, 3, 7, 9}
    assert(vals[pst.kth(roots[1], roots[5], 1)] == 1);
    assert(vals[pst.kth(roots[1], roots[5], 2)] == 3);
    assert(vals[pst.kth(roots[1], roots[5], 3)] == 7);
    assert(vals[pst.kth(roots[1], roots[5], 4)] == 9);

    cout << "persistent_segment_tree tests passed\n";
    return 0;
}
