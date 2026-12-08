/*
    Algorithm: Mo's Algorithm (with Hilbert Curve Order)

    Description:
    Answers Q offline range queries [L, R] on a static array by reordering queries
    along a Hilbert space-filling curve (or sqrt blocks) so the two-pointer window
    [cur_l, cur_r] moves O((N + Q) sqrt(N)) times total.

    When to Use:
    - Offline range queries where adding/removing an element at either end is O(1)
      (e.g., distinct elements count, frequency^2 sum, mode frequency).

    Time Complexity: O((N + Q) sqrt(N) * T_update)
    Space Complexity: O(N + Q)

    Edge Cases & Notes:
    - Hilbert order significantly outperforms standard block-sorting in practice
      and avoids bad constant factors when Q != N.
    - Initialize `cur_l = 0, cur_r = -1` (empty window).

    Related: 05_data_structures/mos_with_updates.cpp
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

inline uint64_t hilbert_order(int x, int y, int pow = 20, int rot = 0) {
    if (pow == 0) return 0;
    int hpow = 1 << (pow - 1);
    int seg = (x < hpow) ? ((y < hpow) ? 0 : 3) : ((y < hpow) ? 1 : 2);
    seg = (seg + rot) & 3;
    const int rotate_delta[4] = {3, 0, 0, 1};
    int nx = x & (x ^ hpow), ny = y & (y ^ hpow);
    int nrot = (rot + rotate_delta[seg]) & 3;
    uint64_t sub_square_size = 1ULL << (2 * pow - 2);
    uint64_t ans = static_cast<uint64_t>(seg) * sub_square_size;
    uint64_t add = hilbert_order(nx, ny, pow - 1, nrot);
    ans += (seg == 1 || seg == 2) ? add : (sub_square_size - add - 1);
    return ans;
}

struct MoQuery {
    int l, r, id;
    uint64_t ord;
};

// Example: Count distinct elements in [l, r]
vector<int> mo_distinct(const vector<int>& a,
                             const vector<pair<int, int>>& qs) {
    int max_val = 0;
    for (int x : a) max_val = max(max_val, x);

    vector<MoQuery> queries;
    queries.reserve(qs.size());
    for (int i = 0; i < static_cast<int>(qs.size()); ++i) {
        queries.push_back({qs[i].first, qs[i].second, i,
                           hilbert_order(qs[i].first, qs[i].second)});
    }
    sort(all(queries),
              [](const MoQuery& x, const MoQuery& y) { return x.ord < y.ord; });

    vector<int> freq(max_val + 1, 0);
    int distinct = 0;
    auto add = [&](int idx) {
        if (++freq[a[idx]] == 1) ++distinct;
    };
    auto remove = [&](int idx) {
        if (--freq[a[idx]] == 0) --distinct;
    };

    vector<int> ans(qs.size());
    int cur_l = 0, cur_r = -1;
    for (const auto& q : queries) {
        while (cur_l > q.l) add(--cur_l);
        while (cur_r < q.r) add(++cur_r);
        while (cur_l < q.l) remove(cur_l++);
        while (cur_r > q.r) remove(cur_r--);
        ans[q.id] = distinct;
    }
    return ans;
}

int main() {
    vector<int> a = {1, 2, 1, 3, 2, 1, 4};
    vector<pair<int, int>> qs = {{0, 2}, {1, 4}, {0, 6}, {3, 6}};
    auto ans = mo_distinct(a, qs);
    assert((ans == vector<int>{2, 3, 4, 4}));

    cout << "mos_algorithm tests passed\n";
    return 0;
}
