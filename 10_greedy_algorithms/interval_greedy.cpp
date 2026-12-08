/*
    Algorithm: Interval Greedy (Activity Selection, Interval Covering)

    Description:
    1. Activity Selection (Max Disjoint Intervals): Sort by right endpoint `r` ascending,
       greedily pick the earliest-ending compatible interval.
    2. Interval Covering: Minimum number of intervals from a set needed to cover
       target `[L, R]`: sort by `l` ascending and greedily pick the one extending `r` farthest.

    When to Use:
    - Scheduling non-overlapping events, covering a segment with minimum sub-intervals.

    Time Complexity: O(N log N)
    Space Complexity: O(1) extra.

    Edge Cases & Notes:
    - Activity Selection: check `iv.l >= cur_end` (or `>` if strict non-overlap).
    - Interval Covering: return -1 if a gap is encountered (`max_reach == cur`).

    Related: 10_greedy_algorithms/two_pointers_sliding_window_sweep.cpp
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

int max_disjoint_intervals(vector<pair<int, int>> ivs) {
    sort(all(ivs), [](const auto& a, const auto& b) {
        return a.second < b.second;
    });
    int cnt = 0, last_end = numeric_limits<int>::min();
    for (const auto& [l, r] : ivs) {
        if (l >= last_end) {
            ++cnt;
            last_end = r;
        }
    }
    return cnt;
}

int min_intervals_to_cover(int L, int R, vector<pair<int, int>> ivs) {
    sort(all(ivs));
    int cnt = 0, cur = L;
    size_t i = 0;
    while (cur < R) {
        int best_r = cur;
        while (i < ivs.size() && ivs[i].first <= cur) {
            best_r = max(best_r, ivs[i].second);
            ++i;
        }
        if (best_r == cur) return -1;
        cur = best_r;
        ++cnt;
    }
    return cnt;
}

int main() {
    assert(max_disjoint_intervals({{1, 4}, {2, 3}, {3, 5}, {4, 6}}) == 2); // {2,3}, {3,5}
    assert(min_intervals_to_cover(0, 10, {{0, 3}, {2, 6}, {5, 10}, {1, 4}}) == 3);
    assert(min_intervals_to_cover(0, 10, {{0, 3}, {5, 10}}) == -1);

    cout << "interval_greedy tests passed\n";
    return 0;
}
