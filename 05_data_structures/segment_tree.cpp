/*
    Algorithm: Segment Tree (Generic Recursive Monoid)

    Description:
    Point-update, range-query Segment Tree parameterized by a monoid (Node, merge, identity).
    Supports 0-based half-open intervals [l, r) or inclusive [l, r] (here 0-based [l, r]).

    When to Use:
    - Any associative range query (sum, min, max, gcd, max subarray sum) with point updates.

    Time Complexity: O(N) build, O(log N) update/query.
    Space Complexity: O(4N).

    Edge Cases & Notes:
    - `query(l, r)` returns `id` when `l > r`.
    - Easily extensible to Segment Tree descent (`find_first` in O(log N)).

    Related: 05_data_structures/segment_tree_lazy.cpp, 05_data_structures/segment_tree_iterative.cpp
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

template <typename T, typename Merge>
struct SegmentTree {
    int n;
    T id;
    Merge merge;
    vector<T> tree;

    SegmentTree(const vector<T>& a, T identity, Merge m)
        : n(static_cast<int>(a.size())), id(identity), merge(m), tree(4 * max(1, n), identity) {
        if (n > 0) build(1, 0, n - 1, a);
    }

    void build(int node, int tl, int tr, const vector<T>& a) {
        if (tl == tr) {
            tree[node] = a[tl];
            return;
        }
        int tm = (tl + tr) / 2;
        build(node * 2, tl, tm, a);
        build(node * 2 + 1, tm + 1, tr, a);
        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    void update(int pos, T val) { update(1, 0, n - 1, pos, val); }

    void update(int node, int tl, int tr, int pos, T val) {
        if (tl == tr) {
            tree[node] = val;
            return;
        }
        int tm = (tl + tr) / 2;
        if (pos <= tm) update(node * 2, tl, tm, pos, val);
        else update(node * 2 + 1, tm + 1, tr, pos, val);
        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    T query(int l, int r) const {
        if (l > r || n == 0) return id;
        return query(1, 0, n - 1, l, r);
    }

    T query(int node, int tl, int tr, int l, int r) const {
        if (l <= tl && tr <= r) return tree[node];
        int tm = (tl + tr) / 2;
        T res = id;
        if (l <= tm) res = merge(res, query(node * 2, tl, tm, l, r));
        if (r > tm) res = merge(res, query(node * 2 + 1, tm + 1, tr, l, r));
        return res;
    }
};

int main() {
    vector<ll> a = {5, 2, 8, 1, 9, 3};
    auto min_merge = [](ll x, ll y) { return min(x, y); };
    SegmentTree<ll, decltype(min_merge)> st(
        a, numeric_limits<ll>::max(), min_merge);

    assert(st.query(0, 5) == 1);
    assert(st.query(0, 2) == 2);
    st.update(3, 10);
    assert(st.query(0, 5) == 2);

    cout << "segment_tree tests passed\n";
    return 0;
}
