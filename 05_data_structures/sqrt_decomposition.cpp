/*
    Algorithm: Square Root Decomposition (Block Decomposition)

    Description:
    Partitions an array of size N into blocks of size B = ceil(sqrt(N)), maintaining
    per-block aggregates for O(1) point/block updates and O(sqrt(N)) range queries.

    When to Use:
    - Range queries/updates that are hard to merge in a Segment Tree (e.g., complex
      frequency counts, local brute force inside partial blocks).

    Time Complexity: O(N) build, O(1) point update, O(sqrt(N)) range query.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Handle same-block query `[l, r]` directly in one loop to avoid double-counting.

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

struct SqrtDecomp {
    int n, B;
    vector<ll> a, block_sum;

    explicit SqrtDecomp(const vector<ll>& init)
        : n(static_cast<int>(init.size())),
          B(max(1, static_cast<int>(sqrt(n)))),
          a(init),
          block_sum((n + B - 1) / B, 0) {
        for (int i = 0; i < n; ++i) block_sum[i / B] += a[i];
    }

    void update(int idx, ll val) {
        block_sum[idx / B] += val - a[idx];
        a[idx] = val;
    }

    ll query(int l, int r) const {
        if (l > r) return 0;
        ll sum = 0;
        int bl = l / B, br = r / B;
        if (bl == br) {
            for (int i = l; i <= r; ++i) sum += a[i];
        } else {
            int end_bl = (bl + 1) * B;
            for (int i = l; i < end_bl; ++i) sum += a[i];
            for (int b = bl + 1; b < br; ++b) sum += block_sum[b];
            for (int i = br * B; i <= r; ++i) sum += a[i];
        }
        return sum;
    }
};

int main() {
    SqrtDecomp sd({1, 2, 3, 4, 5, 6, 7, 8, 9});
    assert(sd.query(1, 7) == 35);
    sd.update(4, 50); // 5 -> 50
    assert(sd.query(0, 8) == 90);
    assert(sd.query(3, 5) == 60);

    cout << "sqrt_decomposition tests passed\n";
    return 0;
}
