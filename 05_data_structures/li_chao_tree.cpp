/*
    Algorithm: Li Chao Tree (Dynamic Convex Hull Trick for Arbitrary X)

    Description:
    A Segment Tree over x-coordinates [L, R] that stores linear functions y = m*x + c,
    maintaining the minimum (or maximum) envelope at every integer x.
    Unlike monotonic CHT, lines can be inserted in ANY slope order and queried at ANY x!

    When to Use:
    - Convex Hull Trick DP when slopes are not monotonic.
    - Dynamic line insertion + min/max f(x) query.

    Time Complexity: O(log(R - L)) per add_line and query.
    Space Complexity: O(Q log(R - L)) (sparse) or O(R - L) (array-based).

    Edge Cases & Notes:
    - Uses sparse node allocation so [L, R] can be [-10^9, 10^9].
    - Careful with `m * x + c` overflow if `|m| * |x|` > 9e18 (use `__int128` if needed).

    Related: 07_dynamic_programming/convex_hull_trick.cpp, 07_dynamic_programming/li_chao_tree_dp.cpp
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

struct LiChaoTree {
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

    LiChaoTree(ll min_x, ll max_x) : L(min_x), R(max_x) {
        nodes.push_back(Node{});
    }

    void add_line(ll m, ll c) { add_line(0, L, R, {m, c}); }

    void add_line(int u, ll tl, ll tr, Line nw) {
        ll tm = tl + (tr - tl) / 2;
        bool left = nw.eval(tl) < nodes[u].line.eval(tl);
        bool mid = nw.eval(tm) < nodes[u].line.eval(tm);
        if (mid) swap(nodes[u].line, nw);
        if (tl == tr) return;
        if (left != mid) {
            if (nodes[u].l == -1) {
                nodes[u].l = static_cast<int>(nodes.size());
                nodes.push_back(Node{});
            }
            add_line(nodes[u].l, tl, tm, nw);
        } else {
            if (nodes[u].r == -1) {
                nodes[u].r = static_cast<int>(nodes.size());
                nodes.push_back(Node{});
            }
            add_line(nodes[u].r, tm + 1, tr, nw);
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

int main() {
    LiChaoTree lct(-1000000, 1000000);
    lct.add_line(2, 3);   // 2x + 3
    lct.add_line(-1, 10); // -x + 10
    lct.add_line(0, 6);   // 6

    // At x = 0: min(3, 10, 6) = 3
    assert(lct.query(0) == 3);
    // At x = 3: min(9, 7, 6) = 6
    assert(lct.query(3) == 6);
    // At x = 5: min(13, 5, 6) = 5
    assert(lct.query(5) == 5);

    cout << "li_chao_tree tests passed\n";
    return 0;
}
