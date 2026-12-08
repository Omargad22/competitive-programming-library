/*
    Algorithm: Iterative Segment Tree (Bottom-Up)

    Description:
    Non-recursive bottom-up Segment Tree using 2*N memory with a tiny constant factor.
    Supports non-commutative monoids via separate left (`res_l`) and right (`res_r`)
    accumulators.

    When to Use:
    - Tight time/memory limits (N up to 10^6) with point updates and range queries.

    Time Complexity: O(N) build, O(log N) update/query.
    Space Complexity: O(2N).

    Edge Cases & Notes:
    - Query interval is half-open `[l, r)` (0-based).
    - Keep `res_l = merge(res_l, tree[l++])` and `res_r = merge(tree[--r], res_r)`
      to preserve order for non-commutative operations (e.g., matrix multiplication, hashes).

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

template <typename T, typename Merge>
struct IterSegTree {
    int n;
    T id;
    Merge merge;
    vector<T> t;

    IterSegTree(const vector<T>& a, T identity, Merge m)
        : n(static_cast<int>(a.size())), id(identity), merge(m), t(2 * max(1, n), identity) {
        for (int i = 0; i < n; ++i) t[n + i] = a[i];
        for (int i = n - 1; i > 0; --i) t[i] = merge(t[i << 1], t[i << 1 | 1]);
    }

    void update(int p, T val) {
        for (t[p += n] = val; p > 1; p >>= 1) {
            if (p & 1) t[p >> 1] = merge(t[p ^ 1], t[p]);
            else t[p >> 1] = merge(t[p], t[p ^ 1]);
        }
    }

    // Half-open [l, r)
    T query(int l, int r) const {
        T res_l = id, res_r = id;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res_l = merge(res_l, t[l++]);
            if (r & 1) res_r = merge(t[--r], res_r);
        }
        return merge(res_l, res_r);
    }
};

int main() {
    vector<ll> a = {3, 1, 4, 1, 5, 9};
    auto add = [](ll x, ll y) { return x + y; };
    IterSegTree<ll, decltype(add)> st(a, 0LL, add);

    assert(st.query(1, 5) == 11); // 1 + 4 + 1 + 5
    st.update(2, 10);
    assert(st.query(0, 6) == 29);

    cout << "segment_tree_iterative tests passed\n";
    return 0;
}
