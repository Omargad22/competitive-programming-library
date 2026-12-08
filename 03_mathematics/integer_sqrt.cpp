/*
    Algorithm: Exact Integer Square Root & K-th Root

    Description:
    Computes floor(sqrt(n)) and floor(n^(1/k)) for 64-bit unsigned/signed integers
    without floating-point precision loss (std::sqrt(double) loses precision above 2^53).

    When to Use:
    - Checking if N <= 10^18 is a perfect square or k-th power.

    Time Complexity: O(1) for isqrt (float seed + Newton/adjustment), O(log N) for k-th root.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - `std::sqrt(1000000000000000000LL)` in double can be off by 1 due to 53-bit mantissa!
    - Always adjust with `while ((r + 1) * (r + 1) <= n) ++r; while (r * r > n) --r;`.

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

uint64_t isqrt64(uint64_t n) {
    if (n == 0) return 0;
    uint64_t r = static_cast<uint64_t>(sqrt(static_cast<ld>(n)));
    while (r > 0 && r > n / r) --r;
    while ((r + 1) <= n / (r + 1)) ++r;
    return r;
}

uint64_t ikth_root(uint64_t n, int k) {
    assert(k >= 1);
    if (n <= 1 || k == 1) return n;
    uint64_t lo = 1, hi = n, ans = 1;
    while (lo <= hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        __uint128_t p = 1;
        bool ok = true;
        for (int i = 0; i < k; ++i) {
            p *= mid;
            if (p > n) { ok = false; break; }
        }
        if (ok) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    return ans;
}

int main() {
    assert(isqrt64(0) == 0);
    assert(isqrt64(1) == 1);
    assert(isqrt64(999999999999999999ULL) == 999999999ULL);
    assert(isqrt64(1000000000000000000ULL) == 1000000000ULL);
    uint64_t sq = 3037000499ULL * 3037000499ULL;
    assert(isqrt64(sq) == 3037000499ULL);
    assert(isqrt64(sq - 1) == 3037000498ULL);

    assert(ikth_root(27, 3) == 3);
    assert(ikth_root(26, 3) == 2);

    cout << "integer_sqrt tests passed\n";
    return 0;
}
