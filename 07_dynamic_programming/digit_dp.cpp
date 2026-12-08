/*
    Algorithm: Digit DP

    Description:
    Counts integers in [0, N] (or [L, R] via f(R) - f(L - 1)) satisfying a digit-based
    constraint using memoized recursion over `(pos, state, tight, started)`.

    When to Use:
    - Counting numbers in [L, R] (L, R <= 10^18) with given digit sum, no adjacent
      equal digits, or divisibility constraints.

    Time Complexity: O(D * S * 10) where D = number of digits (~19), S = state count.
    Space Complexity: O(D * S).

    Edge Cases & Notes:
    - Only memoize states where `!tight` (and if leading zeros affect state, track `started`),
      so the same DP table can even be reused across queries!
    - Handle `N < 0` returning 0.

    Related: 07_dynamic_programming/basic_and_fibonacci_dp.cpp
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

// Example: Count numbers in [0, n] with digit sum == target_sum
ll count_digit_sum_upto(ll n, int target_sum) {
    if (n < 0 || target_sum < 0) return 0;
    string s = to_string(n);
    int len = static_cast<int>(s.size());

    static ll memo[20][180];
    static bool seen[20][180];
    dpp(seen, 0);

    auto dfs = [&](auto&& self, int pos, int sum, bool tight) -> ll {
        if (sum > target_sum) return 0;
        if (pos == len) return sum == target_sum ? 1 : 0;
        if (!tight && seen[pos][sum]) return memo[pos][sum];

        int limit = tight ? (s[pos] - '0') : 9;
        ll res = 0;
        for (int d = 0; d <= limit; ++d) {
            res += self(self, pos + 1, sum + d, tight && (d == limit));
        }
        if (!tight) {
            seen[pos][sum] = true;
            memo[pos][sum] = res;
        }
        return res;
    };

    return dfs(dfs, 0, 0, true);
}

int main() {
    ll brute = 0;
    for (int x = 10; x <= 250; ++x) {
        int tmp = x, s = 0;
        while (tmp) { s += tmp % 10; tmp /= 10; }
        if (s == 7) ++brute;
    }
    ll ans = count_digit_sum_upto(250, 7) - count_digit_sum_upto(9, 7);
    assert(ans == brute);

    cout << "digit_dp tests passed\n";
    return 0;
}
