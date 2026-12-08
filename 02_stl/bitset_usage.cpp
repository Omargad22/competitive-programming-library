/*
    Topic: std::bitset

    Description:
    Fixed-size bit array supporting O(N / 64) bitwise AND/OR/XOR/shift operations,
    popcount, and fast set-bit iteration.

    When to Use:
    - Subset sum DP speedup by factor of 64 (N * W / 64 <= 10^8).
    - Graph reachability / transitive closure / triangle counting in dense graphs.

    Time Complexity: O(N / 64) for bitwise ops, O(1) for bit access.
    Space Complexity: N / 8 bytes.

    Edge Cases & Notes:
    - Size `N` must be a compile-time constant! For dynamic sizes, either use
      several fixed sizes (e.g., template dispatch) or manual `vector<uint64_t>`.
    - GCC provides `_Find_first()` and `_Find_next(pos)` (returns size when done).

    Related: 07_dynamic_programming/knapsack_and_subset_sum.cpp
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

// Subset sum in O(N * MAX_SUM / 64) using bitset
bool can_reach_sum(const vector<int>& nums, int target) {
    constexpr int MAXS = 10005;
    if (target < 0 || target >= MAXS) return false;
    bitset<MAXS> dp;
    dp[0] = 1;
    for (int x : nums) {
        if (x >= 0 && x < MAXS) dp |= (dp << x);
    }
    return dp[target];
}

int main() {
    assert(can_reach_sum({3, 7, 1, 8}, 11));   // 3 + 8
    assert(!can_reach_sum({3, 7, 1, 8}, 13));  // impossible

    bitset<64> b;
    b.set(2);
    b.set(17);
    b.set(45);
    assert(b.count() == 3);

    vector<int> bits;
    for (size_t i = b._Find_first(); i < b.size(); i = b._Find_next(i)) {
        bits.push_back(static_cast<int>(i));
    }
    assert((bits == vector<int>{2, 17, 45}));

    cout << "bitset_usage tests passed\n";
    return 0;
}
