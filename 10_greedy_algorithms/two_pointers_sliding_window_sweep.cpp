/*
    Algorithm: Two Pointers, Sliding Window, and Sweep Line

    Description:
    1. Two Pointers: Longest subarray with sum <= S (for non-negative elements) in O(N).
    2. Sweep Line: Maximum number of overlapping intervals at any point in O(N log N).

    When to Use:
    - Monotonic subarray conditions -> Two Pointers.
    - Interval overlap / union length / skyline problems -> Sweep Line.

    Time Complexity: O(N) for Two Pointers, O(N log N) for Sweep Line.
    Space Complexity: O(1) for Two Pointers, O(N) for Sweep Line.

    Edge Cases & Notes:
    - In Sweep Line, decide tie-breaking at equal coordinates:
      - If `[l, r]` closed intervals overlap at `l == r`, process `+1` (start) BEFORE `-1` (end).
      - If half-open `[l, r)`, process `-1` BEFORE `+1`.

    Related: 10_greedy_algorithms/interval_greedy.cpp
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

int longest_subarray_sum_le(const vector<ll>& a, ll S) {
    int n = static_cast<int>(a.size());
    int l = 0, best = 0;
    ll sum = 0;
    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (l <= r && sum > S) sum -= a[l++];
        best = max(best, r - l + 1);
    }
    return best;
}

// Closed intervals [l, r]
int max_interval_overlap(const vector<pair<int, int>>& ivs) {
    vector<pair<int, int>> events;
    events.reserve(ivs.size() * 2);
    for (const auto& [l, r] : ivs) {
        events.emplace_back(l, -1); // -1 = start (comes before +1 = end on tie)
        events.emplace_back(r, 1);
    }
    sort(all(events));
    int cur = 0, best = 0;
    for (const auto& [x, type] : events) {
        (void)x;
        cur -= type; // +1 on start, -1 on end
        best = max(best, cur);
    }
    return best;
}

int main() {
    assert(longest_subarray_sum_le({1, 2, 1, 0, 1, 1, 0}, 4) == 5); // {1,0,1,1,0}
    assert(max_interval_overlap({{1, 4}, {2, 5}, {4, 6}, {7, 8}}) == 3); // at x = 4

    cout << "two_pointers_sliding_window_sweep tests passed\n";
    return 0;
}
