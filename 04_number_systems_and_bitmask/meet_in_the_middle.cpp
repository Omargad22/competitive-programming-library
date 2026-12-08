/*
    Algorithm: Meet in the Middle

    Description:
    Splits an N-element problem (N <= 40) into two halves of size N/2 (<= 20),
    enumerates all 2^(N/2) states for each half, and combines them using sorting +
    binary search / two pointers.

    When to Use:
    - Subset sum / knapsack / XOR / 4-sum where N <= 40 and values are too large (10^9) for DP.

    Time Complexity: O(N * 2^(N/2)) (or O(2^(N/2)) with merge-style generation)
    Space Complexity: O(2^(N/2))

    Edge Cases & Notes:
    - Handle N = 0 and N = 1 cleanly.
    - Use `long long` for sums.

    Related: 09_searching_and_sorting/binary_and_ternary_search.cpp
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

// Returns max subset sum <= limit
ll max_subset_sum_mitm(const vector<ll>& a, ll limit) {
    int n = static_cast<int>(a.size());
    int mid = n / 2;

    auto gen_sums = [&](int l, int r) {
        vector<ll> sums = {0};
        for (int i = l; i < r; ++i) {
            int sz = static_cast<int>(sums.size());
            for (int j = 0; j < sz; ++j) {
                if (sums[j] + a[i] <= limit) {
                    sums.push_back(sums[j] + a[i]);
                }
            }
        }
        return sums;
    };

    auto left = gen_sums(0, mid);
    auto right = gen_sums(mid, n);
    sort(all(right));

    ll best = 0;
    for (ll x : left) {
        auto it = upper_bound(all(right), limit - x);
        if (it != right.begin()) {
            best = max(best, x + *prev(it));
        }
    }
    return best;
}

int main() {
    vector<ll> a = {10, 20, 35, 50, 75, 100};
    assert(max_subset_sum_mitm(a, 90) == 85);  // 10 + 75 or 35 + 50
    assert(max_subset_sum_mitm(a, 185) == 185); // 10 + 75 + 100
    assert(max_subset_sum_mitm({}, 10) == 0);

    cout << "meet_in_the_middle tests passed\n";
    return 0;
}
