/*
    Algorithm: Li Chao Tree DP Optimization (Frog 3 / Quadratic Cost DP)

    Description:
    Demonstrates optimizing DP of the form:
      dp[i] = min_{j < i} (dp[j] + (h[i] - h[j])^2 + C)
    by rewriting `(h[i] - h[j])^2 = -2*h[j]*h[i] + (dp[j] + h[j]^2) + h[i]^2 + C`
    and maintaining lines `m = -2*h[j]`, `c = dp[j] + h[j]^2` in a Li Chao Tree.

    When to Use:
    - Quadratic / linear-cost DP transitions where Li Chao Tree is cleaner than CHT.

    Time Complexity: O(N log MAX_H)
    Space Complexity: O(N log MAX_H)

    Edge Cases & Notes:
    - Set [L, R] to cover `[min(h), max(h)]`.

    Related: 05_data_structures/li_chao_tree.cpp, 07_dynamic_programming/convex_hull_trick.cpp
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

struct LiChaoMin {
    struct Line {
        ll m, c;
        ll eval(ll x) const { return m * x + c; }
    };
    static constexpr ll INF = numeric_limits<ll>::max() / 4;
    struct Node {
        Line line{0, INF};
        int l = -1, r = -1;
    };
    ll L, R;
    vector<Node> nodes;
    LiChaoMin(ll l, ll r) : L(l), R(r) { nodes.push_back(Node{}); }

    void add(ll m, ll c) { add(0, L, R, {m, c}); }
    void add(int u, ll tl, ll tr, Line nw) {
        ll tm = tl + (tr - tl) / 2;
        bool left = nw.eval(tl) < nodes[u].line.eval(tl);
        bool mid = nw.eval(tm) < nodes[u].line.eval(tm);
        if (mid) swap(nodes[u].line, nw);
        if (tl == tr) return;
        if (left != mid) {
            if (nodes[u].l == -1) { nodes[u].l = static_cast<int>(nodes.size()); nodes.push_back(Node{}); }
            add(nodes[u].l, tl, tm, nw);
        } else {
            if (nodes[u].r == -1) { nodes[u].r = static_cast<int>(nodes.size()); nodes.push_back(Node{}); }
            add(nodes[u].r, tm + 1, tr, nw);
        }
    }

    ll query(ll x) const { return query(0, L, R, x); }
    ll query(int u, ll tl, ll tr, ll x) const {
        if (u == -1) return INF;
        ll res = nodes[u].line.eval(x);
        if (tl == tr) return res;
        ll tm = tl + (tr - tl) / 2;
        if (x <= tm) return min(res, query(nodes[u].l, tl, tm, x));
        return min(res, query(nodes[u].r, tm + 1, tr, x));
    }
};

ll frog3_min_cost(const vector<ll>& h, ll C) {
    int n = static_cast<int>(h.size());
    if (n <= 1) return 0;
    ll max_h = *max_element(all(h));
    LiChaoMin lct(0, max_h);
    vector<ll> dp(n, 0);
    lct.add(-2 * h[0], dp[0] + h[0] * h[0]);
    for (int i = 1; i < n; ++i) {
        dp[i] = lct.query(h[i]) + h[i] * h[i] + C;
        lct.add(-2 * h[i], dp[i] + h[i] * h[i]);
    }
    return dp[n - 1];
}

int main() {
    // AtCoder Frog 3 sample: h = {1, 3, 4, 5, 7}, C = 6 -> 30
    vector<ll> h = {1, 3, 4, 5, 7};
    ll C = 6;
    assert(frog3_min_cost(h, C) == 30);

    // Also verify against O(N^2) brute force on non-monotonic heights
    vector<ll> h2 = {1, 3, 4, 5, 2};
    vector<ll> dp_brute(h2.size(), 4e18);
    dp_brute[0] = 0;
    for (size_t i = 1; i < h2.size(); ++i) {
        for (size_t j = 0; j < i; ++j) {
            ll d = h2[i] - h2[j];
            dp_brute[i] = min(dp_brute[i], dp_brute[j] + d * d + C);
        }
    }
    assert(frog3_min_cost(h2, C) == dp_brute.back());

    cout << "li_chao_tree_dp tests passed\n";
    return 0;
}
