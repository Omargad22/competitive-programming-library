/*
    Algorithm: Monotonic Stack and Monotonic Queue

    Description:
    1. Monotonic Stack: Finds the Nearest Greater/Smaller Element to the left/right
       for every element in O(N) total time.
    2. Monotonic Queue (Deque): Computes the sliding window minimum/maximum over
       all windows of size K in O(N) total time.

    When to Use:
    - Largest rectangle in histogram, next greater element, all-subarray min/max sums.
    - Sliding window RMQ, DP optimization with fixed window transitions.

    Time Complexity: O(N) amortized (each element pushed & popped at most once).
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Store INDICES (not values) in the stack/deque so you can check window bounds
      `dq.front() <= i - k` and compute distances.

    Related: 07_dynamic_programming/monotonic_queue_dp.cpp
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

// Returns index of nearest strictly greater element to the right, or -1 if none
vector<int> next_greater(const vector<int>& a) {
    int n = static_cast<int>(a.size());
    vector<int> res(n, -1);
    vector<int> st;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && a[st.back()] < a[i]) {
            res[st.back()] = i;
            st.pop_back();
        }
        st.push_back(i);
    }
    return res;
}

// Returns minimum of each window of size k: [0..k-1], [1..k], ...
vector<int> sliding_window_min(const vector<int>& a, int k) {
    int n = static_cast<int>(a.size());
    if (k <= 0 || k > n) return {};
    vector<int> res;
    res.reserve(n - k + 1);
    deque<int> dq;
    for (int i = 0; i < n; ++i) {
        while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

int main() {
    assert((next_greater({2, 1, 5, 3, 6}) == vector<int>{2, 2, 4, 4, -1}));
    assert((sliding_window_min({1, 3, -1, -3, 5, 3, 6, 7}, 3) ==
            vector<int>{-1, -3, -3, -3, 3, 3}));

    cout << "monotonic_stack_and_queue tests passed\n";
    return 0;
}
