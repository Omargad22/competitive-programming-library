/*
    Algorithm: Merge Sort Tree

    Description:
    A Segment Tree where each node stores a sorted vector of all elements in its
    range. Answers "how many elements in [l, r] are <= k" in O(log^2 N) time.

    When to Use:
    - Static range count <= k / in [a, b] queries (very short and easy to code!).

    Time Complexity: O(N log N) build, O(log^2 N) per query.
    Space Complexity: O(N log N).

    Edge Cases & Notes:
    - Static only (for point updates, replace sorted vector with PBDS ordered_set).
    - Can also binary search on answer `k` in O(log^3 N) or use Persistent SegTree /
      Wavelet Tree for O(log N) k-th smallest.

    Related: 05_data_structures/persistent_segment_tree.cpp, 05_data_structures/wavelet_tree.cpp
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

struct MergeSortTree {
    int n;
    vector<vector<int>> tree;

    explicit MergeSortTree(const vector<int>& a)
        : n(static_cast<int>(a.size())), tree(4 * max(1, n)) {
        if (n > 0) build(1, 0, n - 1, a);
    }

    void build(int node, int tl, int tr, const vector<int>& a) {
        if (tl == tr) {
            tree[node] = {a[tl]};
            return;
        }
        int tm = (tl + tr) / 2;
        build(node * 2, tl, tm, a);
        build(node * 2 + 1, tm + 1, tr, a);
        tree[node].resize(tree[node * 2].size() + tree[node * 2 + 1].size());
        merge(tree[node * 2].begin(), tree[node * 2].end(),
                   tree[node * 2 + 1].begin(), tree[node * 2 + 1].end(),
                   tree[node].begin());
    }

    int count_le(int l, int r, int k) const {
        if (l > r || n == 0) return 0;
        return count_le(1, 0, n - 1, l, r, k);
    }

    int count_le(int node, int tl, int tr, int l, int r, int k) const {
        if (l <= tl && tr <= r) {
            return static_cast<int>(
                upper_bound(all(tree[node]), k) - tree[node].begin());
        }
        int tm = (tl + tr) / 2;
        int res = 0;
        if (l <= tm) res += count_le(node * 2, tl, tm, l, r, k);
        if (r > tm) res += count_le(node * 2 + 1, tm + 1, tr, l, r, k);
        return res;
    }
};

int main() {
    vector<int> a = {4, 1, 7, 3, 9, 2, 6};
    MergeSortTree mst(a);
    assert(mst.count_le(1, 5, 4) == 3); // {1, 3, 2} <= 4
    assert(mst.count_le(0, 6, 0) == 0);
    assert(mst.count_le(0, 6, 10) == 7);

    cout << "merge_sort_tree tests passed\n";
    return 0;
}
