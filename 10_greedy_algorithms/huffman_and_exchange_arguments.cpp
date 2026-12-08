/*
    Algorithm: Huffman Coding & Exchange Argument Scheduling

    Description:
    1. Huffman Coding (Minimum Weighted External Path Length / Optimal File Merge):
       Repeatedly merge the two smallest weights using a min-heap.
    2. Exchange Argument: Scheduling jobs with `(duration, deadline)` or `(a_i, b_i)`
       by deriving the pairwise swap comparator.

    When to Use:
    - Optimal prefix-free codes, minimum merge cost, greedy ordering problems.

    Time Complexity: O(N log N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - If `n <= 1`, Huffman merge cost is 0.
    - Use `long long` for total merge cost.

    Related: 02_stl/priority_queue_usage.cpp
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

ll huffman_min_cost(const vector<ll>& freq) {
    if (freq.size() <= 1) return 0;
    priority_queue<ll, vector<ll>, greater<ll>> pq(
        all(freq));
    ll cost = 0;
    while (pq.size() > 1) {
        ll a = pq.top(); pq.pop();
        ll b = pq.top(); pq.pop();
        cost += a + b;
        pq.push(a + b);
    }
    return cost;
}

// Minimize sum of completion times: Smith's rule (shortest duration first)
// Or weighted completion times: sort by duration[i] / weight[i] ascending.
struct Job {
    ll dur, weight;
};

ll min_weighted_completion_time(vector<Job> jobs) {
    sort(all(jobs), [](const Job& x, const Job& y) {
        return x.dur * y.weight < y.dur * x.weight; // avoids floating point!
    });
    ll t = 0, total = 0;
    for (const auto& j : jobs) {
        t += j.dur;
        total += t * j.weight;
    }
    return total;
}

int main() {
    assert(huffman_min_cost({1, 2, 3, 4}) == 19); // (1+2)=3, (3+3)=6, (6+4)=10 -> 19
    assert(min_weighted_completion_time({{3, 1}, {1, 2}}) == 1 * 2 + 4 * 1);

    cout << "huffman_and_exchange_arguments tests passed\n";
    return 0;
}
