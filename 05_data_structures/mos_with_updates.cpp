/*
    Algorithm: Mo's Algorithm with Point Updates (3D Mo's)

    Description:
    Extends Mo's algorithm to support point updates by adding a 3rd dimension `t`
    (number of updates applied before the query), using block size B = N^(2/3).

    When to Use:
    - Offline range queries with point updates where add/remove is O(1)
      and N, Q <= 10^5 (time O(N^(5/3))).

    Time Complexity: O(N^(5/3)) with B = (2 * N^2)^(1/3) ~ N^(2/3).
    Space Complexity: O(N + Q).

    Edge Cases & Notes:
    - When applying/undoing an update at index `pos`: if `pos` is currently inside
      `[cur_l, cur_r]`, remove the old value and add the new value, then swap `a[pos]`
      with `upd.val` (so undoing is identical to applying!).

    Related: 05_data_structures/mos_algorithm.cpp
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

struct Update {
    int pos, new_val;
};

struct Query3D {
    int l, r, t, id;
};

vector<int> mo_with_updates(vector<int> a,
                                 const vector<Update>& updates,
                                 const vector<Query3D>& raw_queries) {
    int n = static_cast<int>(a.size());
    int B = max(1, static_cast<int>(cbrt(2.0 * n * n)));

    vector<Query3D> qs = raw_queries;
    sort(all(qs), [&](const Query3D& x, const Query3D& y) {
        int bx = x.l / B, by = y.l / B;
        if (bx != by) return bx < by;
        int rx = x.r / B, ry = y.r / B;
        if (rx != ry) return (bx & 1) ? (rx > ry) : (rx < ry);
        return x.t < y.t;
    });

    int max_v = 0;
    for (int x : a) max_v = max(max_v, x);
    for (const auto& u : updates) max_v = max(max_v, u.new_val);

    vector<int> freq(max_v + 1, 0);
    int distinct = 0;
    auto add = [&](int val) { if (++freq[val] == 1) ++distinct; };
    auto rem = [&](int val) { if (--freq[val] == 0) --distinct; };

    int cur_l = 0, cur_r = -1, cur_t = 0;
    vector<Update> upds = updates;
    auto apply_upd = [&](int idx) {
        int pos = upds[idx].pos;
        if (cur_l <= pos && pos <= cur_r) {
            rem(a[pos]);
            add(upds[idx].new_val);
        }
        swap(a[pos], upds[idx].new_val);
    };

    vector<int> ans(qs.size());
    for (const auto& q : qs) {
        while (cur_t < q.t) apply_upd(cur_t++);
        while (cur_t > q.t) apply_upd(--cur_t);
        while (cur_l > q.l) add(a[--cur_l]);
        while (cur_r < q.r) add(a[++cur_r]);
        while (cur_l < q.l) rem(a[cur_l++]);
        while (cur_r > q.r) rem(a[cur_r--]);
        ans[q.id] = distinct;
    }
    return ans;
}

int main() {
    vector<int> a = {1, 2, 1, 3};
    vector<Update> upds = {{1, 1}, {2, 4}}; // after 1: [1,1,1,3], after 2: [1,1,4,3]
    vector<Query3D> qs = {
        {0, 3, 0, 0}, // distinct in [1,2,1,3] = 3
        {0, 2, 1, 1}, // distinct in [1,1,1] = 1
        {0, 3, 2, 2}  // distinct in [1,1,4,3] = 3
    };
    auto ans = mo_with_updates(a, upds, qs);
    assert((ans == vector<int>{3, 1, 3}));

    cout << "mos_with_updates tests passed\n";
    return 0;
}
